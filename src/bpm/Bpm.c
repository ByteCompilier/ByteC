// Copyright (c) 2026 ByteCompilier
// SPDX-License-Identifier: MIT


#include <stdbool.h>
#include <stdio.h>
#include <urlmon.h>
#include <string.h>
#include <stdlib.h>
#include <stddef.h>
#include <wininet.h>
#include <stdint.h>
#include "../../third_party/iniparser/iniparser.h"

static int ignore_iniparser_errors(const char *format, ...) {
    (void) format;
    return 0;
}


int main(int argc, char *argv[]) {
    iniparser_set_error_callback(ignore_iniparser_errors);
    if (argc >= 3 && strcmp(argv[1], "install") == 0) {
        for (int arg_i = 2; arg_i < argc; arg_i++) {
            printf("\n");
            printf("Downloading metafiles!\n");
            char url[1024] = "";
            int result_t = snprintf(url, sizeof(url), "%s", argv[arg_i]);
            if (result_t < 0 || (size_t) result_t >= sizeof(url)) {
                printf("Parse error from package %s!\n", url);
                continue;
            }
            for (int i = 0; url[i] != '\0'; i++) {
                if (url[i] == '&' || url[i] == '\"' || url[i] == '|' || url[i] == ';' || url[i] == '/' || url[i] == '\\'
                    ||
                    url[i] == '.' || url[i] == '%' || url[i] == '<' || url[i] == '>' || url[i] == '(' || url[i] == ')'
                    ||
                    url[i] == '^' || url[i] == '!') {
                    printf("Unknown symbol '%c'!\n", url[i]);
                    return 1;
                }
            }
            char repo[1024] = "https://raw.githubusercontent.com/bytecompilier/BPM-registry/main/";
            char final[1024] = "";
            int result_s = snprintf(final, sizeof(final), "%s%s", repo, url);
            if (result_s < 0 || (size_t) result_s >= sizeof(final)) {
                printf("Parse error from package %s!\n", url);
                continue;
            }
            DeleteUrlCacheEntryA(final);
            HRESULT result = URLDownloadToFileA(NULL, final, "url", 0, NULL);
            if (FAILED(result)) {
                printf("Code error: 0x%08lX in package %s\n", result, url);
                remove("url");
                continue;
            }
            dictionary *ini = iniparser_load("url");
            if (ini == NULL) {
                printf("Error opening file in package %s!\n", url);
                remove("url");
                continue;
            }
            const char *version = iniparser_getstring(ini, ":version", NULL);
            if (version == NULL) {
                printf("Error reading package %s!\n", url);
                iniparser_freedict(ini);
                remove("url");
                continue;
            }
            const char *author = iniparser_getstring(ini, ":author", NULL);
            if (author == NULL) {
                printf("Error reading package %s!\n", url);
                iniparser_freedict(ini);
                remove("url");
                continue;
            }
            printf("Downloading package %s (version %s by %s)!\n", url, version, author);
            char url2[1024] = "";
            const char *parsed_url = iniparser_getstring(ini, ":url", NULL);
            if (parsed_url == NULL) {
                printf("Error reading package %s!\n", url);
                iniparser_freedict(ini);
                remove("url");
                continue;
            }
            snprintf(url2, sizeof(url2), "%s", parsed_url);
            url2[strcspn(url2, "\r\n")] = 0;
            if (url2[0] == '\0') {
                printf("Empty URL in metafile in package %s!\n", url);
                remove("url");
                iniparser_freedict(ini);
                continue;
            }
            DeleteUrlCacheEntryA(url2);
            HRESULT result_a = URLDownloadToFileA(NULL, url2, "main.zip", 0, NULL);
            if (FAILED(result_a)) {
                printf("Code error: 0x%08lX in package %s\n", result_a, url);
                remove("url");
                iniparser_freedict(ini);
                continue;
            }
            char final_k_k[1024] = "";
            snprintf(final_k_k, sizeof(final_k_k), "mkdir \".//libs//%s\" 2>nul",url);
            int result_t_t_t_t = system(final_k_k);
            if (result_t_t_t_t == -1) {
                remove("url");
                remove("main.zip");
                iniparser_freedict(ini);
                printf("Cannot create installation folder!");
                continue;
            }
            printf("Unpacking package %s!\n", url);
            char array[1024] = "";
            char comm[1024] = "tar -xf main.zip --strip-components=1 -C \".\\libs\\";
            snprintf(array, sizeof(array), "%s%s\"", comm, url);
            int tar_res = system(array);
            if (tar_res != 0) {
                iniparser_freedict(ini);
                printf("Package %s unpacking failed!\n", url);
                remove("url");
                remove("main.zip");
                continue;
            }
            dictionary *d = iniparser_load(".\\libs\\.parsed_version");
            if (d == NULL) {
                d = dictionary_new(0);
            }
            char key[1024] = "";
            snprintf(key, sizeof(key), ":%s", url);
            iniparser_set(d, "", NULL);
            iniparser_set(d, key, version);
            FILE *out_fp = fopen(".\\libs\\.parsed_version", "w");
            if (out_fp == NULL) {;
                iniparser_freedict(d);
                iniparser_freedict(ini);
                printf("Cannot create configuration file!");
                remove("url");
                remove("main.zip");
                char final_k_k_k[1024] = "";
                snprintf(final_k_k_k, sizeof(final_k_k_k), "rmdir /s /q \".//libs//%s\"", url);
                system(final_k_k_k);
                return 1;
            }
            iniparser_dump_ini(d, out_fp);
            fclose(out_fp);
            iniparser_freedict(d);
            iniparser_freedict(ini);
            printf("Removing metafiles!\n");
            remove("url");
            remove("main.zip");
            printf("Package %s successfully downloaded!\n", url);
        }
        return 0;
    } else if (argc >= 3 && strcmp(argv[1], "remove") == 0) {
        if (argc == 3 && strcmp(argv[2], "-y") == 0) {
            printf("Invalid args!\n");
            return 1;
        }
        bool test = true;
        for (int i = 2; i < argc; i++) {
            if (strcmp(argv[i], "-y") == 0) {
                test = false;
                break;
            }
        }
        for (int i = 2; i < argc; i++) {
            if (strcmp(argv[i], "-y") == 0) {
                continue;
            }
            char name[1024] = "";
            int result = snprintf(name, sizeof(name), "%s", argv[i]);
            if (result < 0 || (size_t) result >= sizeof(name)) {
                printf("Parse error!\n");
                return 1;
            }
            for (int j = 0; name[j] != '\0'; j++) {
                if (name[j] == '&' || name[j] == '\"' || name[j] == '|' || name[j] == ';' || name[j] == '/' || name[j]
                    ==
                    '\\' || name[j] == '.' || name[j] == '%' || name[j] == '<' || name[j] == '>' || name[j] == '(' ||
                    name[
                        j] == ')' || name[j] == '^' || name[j] == '!') {
                    printf("Unknown symbol '%c'!\n", name[j]);
                    return 1;
                }
            }
            if (test) {
                char symbol = '\0';
                printf("Are you sure you want to remove package %s [y\\N]", name);
                scanf(" %c", &symbol);
                if (symbol != 'Y' && symbol != 'y') {
                    continue;
                }
            }
            char remove_pkg[1024] = "";
            char dir[1024] = "rmdir /s /q \"libs\\";
            char nul[1024] = "2>nul";
            int result_t = snprintf(remove_pkg, sizeof(remove_pkg), "%s%s\" %s", dir, name, nul);
            if (result_t < 0 || (size_t) result_t >= sizeof(remove_pkg)) {
                printf("Parse error in package %s!\n", name);
                continue;
            }
            int result_s = system(remove_pkg);
            if (result_s == -1) {
                printf("Cmd cannot be executed!\n");
                return 1;
            } else if (result_s != 0) {
                printf("Package %s remove failed!\n", name);
                continue;
            }
            dictionary *ini = iniparser_load(".\\libs\\.parsed_version");
            if (ini == NULL) {
                printf("Package %s successfully removed!\n", name);
                return 0;
            }
            FILE *fp = fopen(".\\libs\\.parsed_version", "w");
            if (fp == NULL) {
                iniparser_freedict(ini);
                printf("File open error!\n");
                return 1;
            }
            char final_c[1024] = "";
            snprintf(final_c, sizeof(final_c), ":%s", name);
            iniparser_unset(ini, final_c);
            iniparser_dump_ini(ini, fp);
            fclose(fp);
            iniparser_freedict(ini);
            printf("Package %s successfully removed!\n", name);
        }
        return 0;
    } else if (argc == 2 && strcmp(argv[1], "update") == 0) {
        dictionary *ini = iniparser_load(".\\libs\\.parsed_version");
        if (ini == NULL) {
            printf("Can't update no libraries found!\n");
            return 1;
        }
        int nkeys = iniparser_getsecnkeys(ini, "");
        if (nkeys <= 0) {
            printf("No installed libraries found!\n");
            iniparser_freedict(ini);
            return 0;
        }
        if (nkeys > 1024) {
            nkeys = 1024;
        }
        const char *packages[1024];
        iniparser_getseckeys(ini, "", packages);
        for (int i = 0; i < nkeys; i++) {
            const char *package = packages[i] + 1;
            const char *local_ver = iniparser_getstring(ini, packages[i], NULL);
            char url[1024] = "";
            char url2[1024] = "https://raw.githubusercontent.com/bytecompilier/BPM-registry/main/";
            snprintf(url, sizeof(url), "%s%s", url2, package);
            DeleteUrlCacheEntryA(url);
            HRESULT result_a = URLDownloadToFileA(NULL, url, "url", 0, NULL);
            if (FAILED(result_a)) {
                printf("Code error: 0x%08lX\n", result_a);
                remove("url");
                continue;
            }
            dictionary *inih = iniparser_load("url");
            if (inih == NULL) {
                printf("Can't load url!\n");
                remove("url");
                continue;
            }
            const char *server_version = iniparser_getstring(inih, ":version", NULL);
            if (local_ver == NULL || server_version == NULL) {
                printf("Invalid version metadata for package %s!\n", package);
                iniparser_freedict(inih);
                remove("url");
                continue;
            }
            if (strcmp(local_ver, server_version) != 0) {
                const char *parsed_url = iniparser_getstring(inih, ":url", NULL);
                if (parsed_url == NULL) {
                    printf("Invalid URL metadata for package %s!\n", package);
                    iniparser_freedict(inih);
                    remove("url");
                    continue;
                }
                DeleteUrlCacheEntryA(parsed_url);
                HRESULT dl_res = URLDownloadToFileA(NULL, parsed_url, "main.zip", 0, NULL);
                if (FAILED(dl_res)) {
                    printf("Failed to download update for %s (0x%08lX)\n", package, dl_res);
                    iniparser_freedict(inih);
                    remove("url");
                    continue;
                }
                char tar_cmd[1024] = "";
                snprintf(tar_cmd, sizeof(tar_cmd), "tar -xf main.zip --strip-components=1 -C \".\\libs\\%s\"", package);
                if (system(tar_cmd) != 0) {
                    printf("Failed to unpack update for %s!\n", package);
                    iniparser_freedict(inih);
                    remove("main.zip");
                    remove("url");
                    continue;
                }
                iniparser_set(ini, packages[i], server_version);
                printf("Package %s successfully updated to %s!\n", package, server_version);
                remove("main.zip");
            } else {
                printf("Package %s is already up to date (%s).\n", package, local_ver);
            }
            iniparser_freedict(inih);
            remove("url");
        }
        FILE *fp = fopen(".\\libs\\.parsed_version", "w");
        if (fp != NULL) {
            iniparser_dump_ini(ini, fp);
            fclose(fp);
        }
        iniparser_freedict(ini);
        return 0;
    } else if (argc == 2 && strcmp(argv[1], "help") == 0 ) {
        DWORD m = 0;
        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
        if (GetConsoleMode(h, &m)) SetConsoleMode(h, m | 0x0004);
        printf("\033[1;36mBPM\033[0m - ByteC Package Manager\n\n");

        printf("\033[1;33mUsage:\033[0m\n");
        printf("  bpm \033[1;32m<command>\033[0m \033[90m[arguments]\033[0m\n\n");

        printf("\033[1;33mCommands:\033[0m\n");
        printf(
            "  \033[1;32minstall\033[0m \033[90m<pkg1> [pkg2 ...]\033[0m     Install one or more packages from registry\n");
        printf(
            "  \033[1;32mremove\033[0m  \033[90m<pkg1> [pkg2 ...]\033[0m     Remove installed packages (use -y to skip prompt)\n");
        printf("  \033[1;32mupdate\033[0m                        Update all installed packages to latest versions\n");
        printf("  \033[1;32mlist\033[0m                          Show all installed packages and versions\n"
            "  \033[1;32minit\033[0m                          Initialize ByteC project\n"
            "  \033[1;32msearch\033[0m  \033[90m<pkg>                 \033[0mSearch ByteC package\n");
        printf("  \033[1;32mhelp\033[0m                          Show this help message\n\n");

        printf("\033[1;33mExamples:\033[0m\n");
        printf("  \033[90mbpm install add std\033[0m\n");
        printf("  \033[90mbpm remove add -y\033[0m\n");
        printf("  \033[90mbpm update\033[0m\n");
        printf("  \033[90mbpm list\033[0m\n"
            "  \033[90mbpm init\033[0m\n"
            "  \033[90mbpm search\033[0m\n");
    } else if ( argc == 2 && strcmp(argv[1], "list") == 0) {
        DWORD m = 0;
        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
        if (GetConsoleMode(h, &m)) SetConsoleMode(h, m | 0x0004);
        dictionary *ini = iniparser_load(".\\libs\\.parsed_version");
        if (ini == NULL) {
            printf("No packages installed!\n");
            return 0;
        }
        int nkeys = iniparser_getsecnkeys(ini, "");
        if (nkeys <= 0) {
            printf("No packages installed.\n");
            iniparser_freedict(ini);
            return 0;
        }

        if (nkeys > 1024) {
            nkeys = 1024;
        }
        const char *packages[1024];
        iniparser_getseckeys(ini, "", packages);
        printf("\033[1;33mInstalled packages (%d):\033[0m\n", nkeys);
        for (int i = 0; i < nkeys; i++) {
            const char *pkg_name = packages[i] + 1;
            const char *ver = iniparser_getstring(ini, packages[i], "unknown");
            printf("  \033[1;32m%-16s\033[0m \033[90mv%s\033[0m\n", pkg_name, ver);
        }

        iniparser_freedict(ini);
        return 0;
    } else if (argc == 2 && strcmp(argv[1], "init") == 0) {
        system("mkdir .\\libs 2>nul");
        system("type nul > .\\libs\\.parsed_version 2>nul");
        system("type nul > conf.ini 2>nul");
        dictionary *ini = iniparser_load("conf.ini");
        if (ini == NULL) {
            printf("Failed to load conf.ini\n");
            return 1;
        }
        iniparser_set(ini, "library", NULL);
        iniparser_set(ini, "preprocess", NULL);
        iniparser_set(ini, "run", NULL);
        FILE *pfile = fopen("conf.ini", "w");
        if (pfile == NULL) {
            iniparser_freedict(ini);
            printf("Failed to open conf.ini\n");
            return 1;
        }
        iniparser_dump_ini(ini, pfile);
        fclose(pfile);
        iniparser_freedict(ini);
        printf("Successfully initialised project!\n");
        return 0;
    } else if (argc == 3 && strcmp(argv[1], "search") == 0) {
        char url[1024] = "";
        if (strlen(argv[2]) > 1023) {
            printf("Big package name");
            return 1;
        }
        snprintf(url, sizeof(url), "%s", argv[2]);
        if (strcmp(url, "") == 0) {
            printf("Unknown package name");
            return 1;
        }
        for (int i = 0; url[i] != '\0'; i++) {
            if (url[i] == '&' || url[i] == '\"' || url[i] == '|' || url[i] == ';' || url[i] == '/' || url[i] == '\\'
                ||
                url[i] == '.' || url[i] == '%' || url[i] == '<' || url[i] == '>' || url[i] == '(' || url[i] == ')'
                ||
                url[i] == '^' || url[i] == '!') {
                printf("Unknown symbol '%c'!\n", url[i]);
                return 1;
            }
        }
        char repo[1024] = "https://raw.githubusercontent.com/ByteCompilier/BPM-registry/main/";
        char final[1024] = "";
        snprintf(final, sizeof(final), "%s%s", repo, url);
        DeleteUrlCacheEntryA(final);
        HRESULT result = URLDownloadToFileA(NULL, final, "search_lib", 0, NULL);
        if (FAILED(result)) {
            printf("Package not found or connection error e.t.c.!\n");
            return 1;
        }
        dictionary *ini = iniparser_load("search_lib");
        if (ini == NULL) {
            printf("Load failed!\n");
            remove("search_lib");
            return 1;
        }
        const char *version = iniparser_getstring(ini, ":version", NULL);
        if (version == NULL) {
            printf("No version found!\n");
            remove("search_lib");
            iniparser_freedict(ini);
            return 1;
        }
        const char *author = iniparser_getstring(ini, ":author", NULL);
        if (author == NULL) {
            printf("No author found!\n");
            remove("search_lib");
            iniparser_freedict(ini);
            return 1;
        }
        const char *description = iniparser_getstring(ini, ":description", NULL);
        if (description == NULL) {
            printf("No description found!\n");
            remove("search_lib");
            iniparser_freedict(ini);
            return 1;
        }
        printf("Found package %s version %s by %s! \nDescription: %s", url, version, author, description);
        remove("search_lib");
        iniparser_freedict(ini);
        return 0;
    } else {
        printf("Unknown command line arguments!\n");
        return 1;
    }
}
