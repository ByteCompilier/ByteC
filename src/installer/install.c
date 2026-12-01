// Copyright (c) 2026 ByteCompilier
// SPDX-License-Identifier: MIT

#include <windows.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

static bool extract_resource(const char *res_name, const char *output_path) {
    HRSRC hRes = FindResourceA(NULL, res_name, RT_RCDATA);
    if (!hRes) {
        printf("Error: resource '%s' not found!\n", res_name);
        return false;
    }

    DWORD size = SizeofResource(NULL, hRes);
    if (size == 0) {
        printf("Error: resource '%s' is empty!\n", res_name);
        return false;
    }

    HGLOBAL hLoaded = LoadResource(NULL, hRes);
    if (!hLoaded) {
        printf("Error: failed to load resource '%s'!\n", res_name);
        return false;
    }

    const void *ptr = LockResource(hLoaded);
    if (!ptr) {
        printf("Error: failed to access resource '%s'!\n", res_name);
        return false;
    }

    FILE *f = fopen(output_path, "wb");
    if (!f) {
        printf("Error: cannot create '%s' (try running as Administrator)!\n", output_path);
        return false;
    }

    size_t written = fwrite(ptr, 1, size, f);
    int close_result = fclose(f);
    if (written != size || close_result != 0) {
        printf("Error: failed to write '%s'!\n", output_path);
        return false;
    }

    return true;
}

typedef struct {
    unsigned int extracted;
    bool success;
} std_extract_context;

static BOOL CALLBACK extract_std_resource(HMODULE module, LPCSTR type, LPSTR name, LONG_PTR parameter) {
    (void)module;
    (void)type;

    std_extract_context *context = (std_extract_context *)parameter;

    if (IS_INTRESOURCE(name) || strncmp(name, "STD_", 4) != 0) {
        return TRUE;
    }

    const char *filename = name + 4;
    if (filename[0] == '\0' || strchr(filename, '\\') != NULL || strchr(filename, '/') != NULL) {
        printf("Error: invalid standard-library resource name!\n");
        context->success = false;
        return FALSE;
    }

    char output_path[MAX_PATH];
    int result = snprintf(output_path, sizeof(output_path),
                          "C:\\Program Files\\ByteC\\std\\%s", filename);
    if (result < 0 || (size_t)result >= sizeof(output_path)) {
        printf("Error: standard-library filename is too long!\n");
        context->success = false;
        return FALSE;
    }

    if (!extract_resource(name, output_path)) {
        context->success = false;
        return FALSE;
    }

    context->extracted++;
    return TRUE;
}

static bool extract_std_resources(void) {
    std_extract_context context = {0, true};

    if (!EnumResourceNamesA(NULL, RT_RCDATA, extract_std_resource, (LONG_PTR)&context)) {
        if (context.success) {
            printf("Error: failed to enumerate standard-library resources!\n");
        }
        return false;
    }

    if (!context.success || context.extracted == 0) {
        printf("Error: no standard-library files were installed!\n");
        return false;
    }

    return true;
}

int main(void) {
    printf("Installing ByteC...\n");

    if (!CreateDirectoryA("C:\\Program Files\\ByteC", NULL) &&
        GetLastError() != ERROR_ALREADY_EXISTS) {
        printf("Error: cannot create installation directory (run as Administrator)!\n");
        return 1;
    }

    if (!CreateDirectoryA("C:\\Program Files\\ByteC\\std", NULL) &&
        GetLastError() != ERROR_ALREADY_EXISTS) {
        printf("Error: cannot create std directory!\n");
        return 1;
    }

    if (!extract_resource("BYTEC_EXE", "C:\\Program Files\\ByteC\\bytec.exe")) return 1;
    if (!extract_resource("BPM_EXE", "C:\\Program Files\\ByteC\\bpm.exe")) return 1;
    if (!extract_std_resources()) return 1;

    printf("ByteC, BPM and STD installation completed successfully!\n");
    return 0;
}
