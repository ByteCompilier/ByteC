//Copyright (c) 2027 ByteCompilier
//SPDX-License-Identifier: MIT


#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../parser/parser.h"
#include "preprocessor.h"

#include <stdbool.h>

int preprocess_file(char *input) {
#ifdef _WIN32
    size_t size = strlen(input);
    for (size_t i = 0; i < size; i++) {
        input[i] = (char)tolower((unsigned char)input[i]);
    }
#endif
    if (strstr(input, "prep.bc") != NULL) {
        printf("Invalid preprocess filename!");
        return 1;
    }
    FILE *fp = fopen(input, "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }
    char file_prep[10000] = "";
    char buffer_k[10000] = "";
    char buffer[256] = "";
    char command[256] = "";
    char arg1[256] = "";
    char arg2[256] = "";
    char arg3[256] = "";
    char arg4[256] = "";
    char garbage[1000] = "";
    char error_message[2048] = "";
    FILE *fp_lib = fopen("prep.bc", "w+");
    if (fp_lib == NULL) {
        fclose(fp);
        printf("Error opening file\n");
        return 1;
    }
    char path[2040] = "";
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        parser(buffer, command, arg1, arg2, arg3, arg4, garbage);
        snprintf(path, sizeof(path), "%s %s %s %s %s", arg1, arg2, arg3,arg4, garbage);
        for (int i = 0; command[i] != '\0'; i++) {
            command[i] = (char)toupper((unsigned char)command[i]);
        }
        if (strcmp(command, "INCLUDE") == 0) {
            if (fp_lib == NULL) {
                printf("Error opening file\n");
                fclose(fp);
                return 1;
            }
            FILE *fp2 = fopen(path, "r");
            if (fp2 == NULL) {
                printf("Error opening file\n");
                fclose(fp);
                fclose(fp_lib);
                return 1;
            }
            while (fgets(buffer_k, sizeof(buffer_k), fp2) != NULL) {
                fputs(buffer_k, fp_lib);
            }
            fclose(fp2);
        }
        else if (strcmp(command, "ERROR") == 0) {
            snprintf(error_message, sizeof(error_message), "%s %s %s %s %s", arg1, arg2, arg3, arg4, garbage);
            printf("Error: %s\n", error_message);
            exit(EXIT_FAILURE);
        }
        else if (strcmp(command, "WARNING") == 0) {
            snprintf(error_message, sizeof(error_message), "%s %s %s %s %s", arg1, arg2, arg3, arg4, garbage);
            printf("Warning: %s\n", error_message);
        }
        arg1[0] = '\0';
        arg2[0] = '\0';
        arg3[0] = '\0';
        command[0] = '\0';
        buffer[0] = '\0';
        buffer_k[0] = '\0';
        arg4[0] = '\0';
        garbage[0] = '\0';
        error_message[0] = '\0';
        path[0] = '\0';
    }
    rewind(fp);
    while (fgets(file_prep, sizeof(file_prep), fp) != NULL) {
        fputs(file_prep, fp_lib);
        file_prep[0] = '\0';
    }
    fputc('\n', fp_lib);
    fclose(fp_lib);
    fclose(fp);
    return 0;
}
