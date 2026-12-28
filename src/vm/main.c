//Copyright (c) 2026 ByteCompilier
//SPDX-License-Identifier: MIT


// // TODO: Check error texts
// // TODO: ADD, SUB, MUL owerflow fix for RC 3

// STDC include libraries required C11 C standart
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <ctype.h>
#include <math.h>
#include <limits.h>
#include <stddef.h>
#include <errno.h>
#include <inttypes.h>
// Operating system libraries optional but if you delete FFI doesn't works
#ifdef _WIN32
#include <libloaderapi.h>
#endif
// External dependencies (INIPARSER and RAYLIB)
#include "../../third_party/iniparser/iniparser.h"
#ifndef _NO_AUDIO
#include "../../third_party/raylib/raylib.h"
#endif
// Required libraries!
#include "../preprocessor/preprocessor.h"
#include "../parser/parser.h"
// Arrays sizes
#define COMMAND_SIZE 256 // our one command size
#define COMMAND_NAME 50//our command name
#define ARG1 50//our command first argument
#define ARG2 50//our command second argument
#define ARG3 50
#define STACK_SIZE 10000
#define ARG_SIZE 50
#define REG_STACK_SIZE 1000
// Macroses for versions
#define NAME_VERSION "Release"
#define MAJOR_VERSION 1
#define MINOR_VERSION 5
#define PATCH_VERSION 0
#define GROUP_VERSION "Release 1.5.0"

// For windows FFI!
#ifdef _WIN32
// DLL structure
typedef struct {
    bool is_free;
    HMODULE hModule;
} Dll;
// Function structure
typedef struct {
    FARPROC address;
    int arg_count;
    bool returns_void;
} FFI_Function;
// for future
/*
typedef struct {
    bool is_pointer;
    bool is_free;
    char typeof_pointer;
} Reg;
*/
// for future!
/*
typedef struct {
    char *value;
    char *name;
}Macro;
*/
// FFI functions pointers types
typedef int64_t (*FFI_0)(void);

typedef int64_t (*FFI_1)(int64_t);

typedef int64_t (*FFI_2)(int64_t, int64_t);

typedef void (*FFI_VOID_0)(void);

typedef void (*FFI_VOID_1)(int64_t);

typedef void (*FFI_VOID_2)(int64_t, int64_t);
#endif
//Function for iniparser errors ignore
static int ignore_iniparser_errors(const char *format, ...) {
    (void) format;
    return 0;
}
// variable structure!
typedef struct {
    char type[10];
    void *address;
    char name[256];
} __attribute__((packed)) Variable;
// variable parameters
size_t variables_count = 0;
size_t variables_capacity = 0;

int main(int argc, char *argv[]) { // main function when program parse and handle commands
    iniparser_set_error_callback(ignore_iniparser_errors); // for errors! comment: ByteC have it's errors
    //main function
    bool preprocess = true; // for configuration preprocess
    Variable *variables = NULL; // Variable array
    int stroke_count = 0;// For error stroke printing
    long return_stack[STACK_SIZE] = {0}; // positions returns for functions stack
    int stack_pointer = -1; // Pointer
    const char *array_s;
    bool custom_build = false;
    bool config = false;
    bool no_preprocess = false;
    char filename_for[1000] = "";
    if (argc >= 3 && strcmp(argv[1], "--conf") == 0) { // Configurations
        config = true;
        char conf_file[1000] = "";
        if (strlen(argv[2]) > sizeof(conf_file) - 1) {
            printf("Configuration error!\n");
            return 1;
        }
        strcpy(conf_file, argv[2]);
        dictionary *ini = iniparser_load(conf_file);
        if (ini == NULL) {
            printf("Configuration read failed!\n");
            return 1;
        }

        int result = iniparser_getboolean(ini, "preprocess:preprocess_file", -1);
        if (result == -1) {
        } else if (result == 1) {
            preprocess = true;
        } else if (result == 0) {
            preprocess = false;
        }
        const char *array = iniparser_getstring(ini, "preprocess:preprocess_filename", NULL);
        if (array == NULL && preprocess) {
            no_preprocess = true;
            goto no_pi;
        }
        int result_s = 0;
        if (preprocess) { result_s = preprocess_file(array); }
        if (result_s == 1) {
            printf("Preprocess error!\n");
            return 1;
        }
    no_pi:;
        const char *array_s_s = iniparser_getstring(ini, "run:file", NULL);
        if (array_s_s == NULL) {
            printf("Configuration error!\n");
            return 1;
        }
        if (no_preprocess) {
            int result_y_y = preprocess_file(array_s_s);
            if (result_y_y == 1) {
                printf("Preprocess error!\n");
                return 1;
            }
        }
        int n = snprintf(filename_for, sizeof(filename_for), "%s", array_s_s);
        if (n < 0 || (size_t) n >= sizeof(filename_for)) {
            iniparser_freedict(ini);
            printf("Configuration error!\n");
            return 1;
        }
        custom_build = true;
        array_s = iniparser_getstring(ini, "library:libraries", NULL);
        if (array_s == NULL) {
            iniparser_freedict(ini);
            goto no_lib;
        }
        char *dup = strdup(array_s);
        char *buffer = strtok((char *) dup, ",");
        if (buffer == NULL) {
            free(dup);
            iniparser_freedict(ini);
            goto no_lib;
        }
        char final[1040] = "";
        char buff[1024] = "";
        snprintf(buff, sizeof(buff), "%s", buffer);
        snprintf(final, sizeof(final), "bpm install \"%s\"", buff);
        int result_t_t_t = system(final);
        if (result_t_t_t != 0) {
            free(dup);
            iniparser_freedict(ini);
            return 1;
        }
        while (true) {
            buffer = strtok(NULL, ",");
            if (buffer == NULL) {
                break;
            }
            char final_s[1040] = "";
            char buff_s[1024] = "";
            snprintf(buff_s, sizeof(buff_s), "%s", buffer);
            snprintf(final_s, sizeof(final_s), "bpm install \"%s\"", buff_s);
            int result_t_t = system(final_s);
            if (result_t_t != 0) {
                free(dup);
                iniparser_freedict(ini);
                return 1;
            }
        }
        free(dup);
        iniparser_freedict(ini);
    }
    if (argc == 2 && strcmp(argv[1], "--version") == 0) { // ByteC version output
        printf("Version Release 1.5.0!\n");
        return 0;
    }
    /*
    bool optimize = false;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--gen-opt") == 0) {
            optimize = true;
        }
    }*/
    if (argc < 2) { // Invalid args
        printf("Command line args error!\n");
        return 1;
    }
no_lib:
    if (!config) {
        if (preprocess_file(argv[1]) != 0) { // preprocessing
            printf("Preprocessor error!\n");
            return 1;
        }
    }
    // for local and global registers
    int64_t register_stack[STACK_SIZE][5] = {0};
    // for functions arguments
    int64_t arguments[STACK_SIZE][2] = {0};
    // Stack
    int64_t stack[REG_STACK_SIZE] = {0};
    // stack pointer
    int16_t stack_top = -1;
    // Instruction and parsed arguments
    char command[COMMAND_SIZE] = ""; // our command buffer
    char command_name[COMMAND_SIZE] = ""; //our command name var
    char arg1[ARG1] = "";
    char arg2[ARG2] = "";
    char arg3[ARG3] = "";
    char arg4[ARG3] = "";
    // Unnecessary arguments
    char garbage[1000] = "";
#ifndef _NO_AUDIO
    // Raylib audio
    Wave wave[1000] = {0};
    Sound sound[1000] = {0};
    int sound_counter = 0;
    int counter = 0;
    bool audio_mod = false;
#endif
    // FFi module
    bool ffi_mod = false;
    int8_t code_if = 0;
    // for future
    /*
    Music music[1000];
    int music_counter = 0;
    */
#ifndef _NO_AUDIO
    // Raylib audio
    Sound sound_alias[1000] = {0};
    int sound_alias_counter = 0;
#endif
    char filename[1000] = "prep.bc";
#ifdef _WIN32
    // FFI declaration
    Dll dll;
    dll.hModule = NULL;
    dll.is_free = true;
    FFI_Function ffi;
    ffi.returns_void = false;
    ffi.address = NULL;
    ffi.arg_count = 0;
#endif
    // for future
    /*
    Reg reg[5];
    for (int i = 0; i < 5; i++) {
        reg[i].is_free = true;
        reg[i].is_pointer = false;
        reg[i].typeof_pointer = 'n';
    }
    */
    if (custom_build) {
        filename[0] = '\0';
        snprintf(filename, sizeof(filename), "%s", filename_for);
    }
    // Registers(their is a typo but fix it may be hard
    int64_t registres[5] = {0};
    FILE *pfile = fopen(filename, "r"); //opens file in read mode
    if (pfile == NULL) {
        //if file dont opened we return 1
        printf("Error opening file!\n"); //printing error
        return 1;
    }
    //if file opened successfully
    while (fgets(command, COMMAND_SIZE, pfile) != NULL) {
        // input one command for testing
        int result_t = parser(command, command_name, arg1, arg2, arg3, arg4, garbage);// parsing arguments
        /*             Ignore commands            */
        stroke_count++;
        for (int i = 0; command_name[i] != '\0'; i++) { // command letters to upper
            command_name[i] = (char) toupper((unsigned char) command_name[i]);
        }
        if (strcmp(command_name, "\n") == 0 || strcmp(command_name, " ") == 0 || strcmp(command_name, "") == 0 || // ingnoring commands
            strcmp(command_name, ":") == 0 || strcmp(command_name, ";") == 0 || strcmp(command_name, "INCLUDE") ==
            0 || strcmp(command_name, "ERROR") == 0 || strcmp(command_name, "WARNING") == 0) {
            command_name[0] = '\0';
            command[0] = '\0';
            arg1[0] = '\0';
            arg2[0] = '\0';
            arg3[0] = '\0';
            arg4[0] = '\0';
            garbage[0] = '\0';
            continue;
        }
        if (result_t == EOF) { // Parse error
            fclose(pfile);
            printf("In line %d Parse error!", stroke_count);
            return 1;
        }
        if (strcmp(garbage, "") != 0) { // Extra arguments
            fclose(pfile);
            printf("In line %d Invalid extra arguments!", stroke_count);
            return 1;
        }

        /*                       module (memory)                          */ // this module is for memory registers control

        if (strcmp(command_name, "MOV") == 0) { // Moves number or register to another register
            if (strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (strcmp(arg1, "a") == 0) {
                /*
                if (reg[0].is_pointer) {
                    reg[0].is_pointer = false;
                    reg[0].typeof_pointer = 'n';
                }*/
                char *endptr;
                int64_t put = strtoll(arg2, &endptr, 10);
                if (strcmp(arg2, "a") == 0) {
                    /*
                    if (reg[0].is_pointer) {
                        if (reg[0].typeof_pointer == 'r') {
                            registres[0] = (int64_t)*registres[0];
                        }
                    }*/
                    registres[0] = registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    registres[0] = registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    registres[0] = registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    registres[0] = registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    registres[0] = registres[4];
                } else {
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    registres[0] = put;
                }
            } else if (strcmp(arg1, "b") == 0) {
                /*
                if (reg[1].is_pointer) {
                    reg[1].is_pointer = false;
                    reg[1].typeof_pointer = 'n';
                }*/
                char *endptr;
                int64_t put = strtoll(arg2, &endptr, 10);
                if (strcmp(arg2, "a") == 0) {
                    registres[1] = registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    registres[1] = registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    registres[1] = registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    registres[1] = registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    registres[1] = registres[4];
                } else {
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    registres[1] = put;
                }
            } else if (strcmp(arg1, "c") == 0) {
                /*
                if (reg[2].is_pointer) {
                    reg[2].is_pointer = false;
                    reg[2].typeof_pointer = 'n';
                }*/
                char *endptr;
                int64_t put = strtoll(arg2, &endptr, 10);
                if (strcmp(arg2, "a") == 0) {
                    registres[2] = registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    registres[2] = registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    registres[2] = registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    registres[2] = registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    registres[2] = registres[4];
                } else {
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    registres[2] = put;
                }
            } else if (strcmp(arg1, "d") == 0) {
                /*
                if (reg[3].is_pointer) {
                    reg[3].is_pointer = false;
                    reg[3].typeof_pointer = 'n';
                }*/
                char *endptr;
                int64_t put = strtoll(arg2, &endptr, 10);
                if (strcmp(arg2, "a") == 0) {
                    registres[3] = registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    registres[3] = registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    registres[3] = registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    registres[3] = registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    registres[3] = registres[4];
                } else {
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    registres[3] = put;
                }
            } else if (strcmp(arg1, "e") == 0) {
                /*
                if (reg[4].is_pointer) {
                    reg[4].is_pointer = false;
                    reg[4].typeof_pointer = 'n';
                }*/
                char *endptr;
                int64_t put = strtoll(arg2, &endptr, 10);
                if (strcmp(arg2, "a") == 0) {
                    registres[4] = registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    registres[4] = registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    registres[4] = registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    registres[4] = registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    registres[4] = registres[4];
                } else {
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    registres[4] = put;
                }
            } else {
                fclose(pfile);
                printf("In line %d Unknown register!\n",
                       stroke_count);
                return 1;
            }
        }
        /*                   Module (pointers and dynamic memory)
        else if (strcmp(command_name, "ADDR") == 0) { // This module is for future pointers and dynamic memory
            if (strcmp(arg1, "reg") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        reg[0].is_pointer = true;
                        reg[0].typeof_pointer = 'r';
                        registres[0] = (int64_t)(uintptr_t)&registres[0];
                    }
                    else if (strcmp(arg3, "b") == 0) {
                        reg[1].is_pointer = true;
                        reg[1].typeof_pointer = 'r';
                        registres[0] = (int64_t)(uintptr_t)&registres[1];
                    }
                    else if (strcmp(arg3, "c") == 0) {
                        reg[2].is_pointer = true;
                        reg[2].typeof_pointer = 'r';
                        registres[0] = (int64_t)(uintptr_t)&registres[2];
                    }
                    else if (strcmp(arg3, "d") == 0) {
                        reg[3].is_pointer = true;
                        reg[3].typeof_pointer = 'r';
                        registres[0] = (int64_t)(uintptr_t)&registres[3];
                    }
                    else if (strcmp(arg3, "e") == 0) {
                        reg[4].is_pointer = true;
                        reg[4].typeof_pointer = 'r';
                        registres[0] = (int64_t)(uintptr_t)&registres[4];
                    }
                    else {
                        fclose(pfile);
                        printf("In line %d Unknown register!", stroke_count);
                        return 1;
                    }
                }else if (strcmp(arg2, "b") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        reg[0].is_pointer = true;
                        reg[0].typeof_pointer = 'r';
                        registres[1] = (int64_t)(uintptr_t)&registres[0];
                    }
                    else if (strcmp(arg3, "b") == 0) {
                        reg[1].is_pointer = true;
                        reg[1].typeof_pointer = 'r';
                        registres[1] = (int64_t)(uintptr_t)&registres[1];
                    }
                    else if (strcmp(arg3, "c") == 0) {
                        reg[2].is_pointer = true;
                        reg[2].typeof_pointer = 'r';
                        registres[1] = (int64_t)(uintptr_t)&registres[2];
                    }
                    else if (strcmp(arg3, "d") == 0) {
                        reg[3].is_pointer = true;
                        reg[3].typeof_pointer = 'r';
                        registres[1] = (int64_t)(uintptr_t)&registres[3];
                    }
                    else if (strcmp(arg3, "e") == 0) {
                        reg[4].is_pointer = true;
                        reg[4].typeof_pointer = 'r';
                        registres[1] = (int64_t)(uintptr_t)&registres[4];
                    }
                    else {
                        fclose(pfile);
                        printf("In line %d Unknown register!", stroke_count);
                        return 1;
                    }
                }
                else if (strcmp(arg2, "c") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        reg[0].is_pointer = true;
                        reg[0].typeof_pointer = 'r';
                        registres[2] = (int64_t)(uintptr_t)&registres[0];
                    }
                    else if (strcmp(arg3, "b") == 0) {
                        reg[1].is_pointer = true;
                        reg[1].typeof_pointer = 'r';
                        registres[2] = (int64_t)(uintptr_t)&registres[1];
                    }
                    else if (strcmp(arg3, "c") == 0) {
                        reg[2].is_pointer = true;
                        reg[2].typeof_pointer = 'r';
                        registres[2] = (int64_t)(uintptr_t)&registres[2];
                    }
                    else if (strcmp(arg3, "d") == 0) {
                        reg[3].is_pointer = true;
                        reg[3].typeof_pointer = 'r';
                        registres[2] = (int64_t)(uintptr_t)&registres[3];
                    }
                    else if (strcmp(arg3, "e") == 0) {
                        reg[4].is_pointer = true;
                        reg[4].typeof_pointer = 'r';
                        registres[2] = (int64_t)(uintptr_t)&registres[4];
                    }
                    else {
                        fclose(pfile);
                        printf("In line %d Unknown register!", stroke_count);
                        return 1;
                    }
                }
                else if (strcmp(arg2, "d") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        reg[0].is_pointer = true;
                        reg[0].typeof_pointer = 'r';
                        registres[3] = (int64_t)(uintptr_t)&registres[0];
                    }
                    else if (strcmp(arg3, "b") == 0) {
                        reg[1].is_pointer = true;
                        reg[1].typeof_pointer = 'r';
                        registres[3] = (int64_t)(uintptr_t)&registres[1];
                    }
                    else if (strcmp(arg3, "c") == 0) {
                        reg[2].is_pointer = true;
                        reg[2].typeof_pointer = 'r';
                        registres[3] = (int64_t)(uintptr_t)&registres[2];
                    }
                    else if (strcmp(arg3, "d") == 0) {
                        reg[3].is_pointer = true;
                        reg[3].typeof_pointer = 'r';
                        registres[3] = (int64_t)(uintptr_t)&registres[3];
                    }
                    else if (strcmp(arg3, "e") == 0) {
                        reg[4].is_pointer = true;
                        reg[4].typeof_pointer = 'r';
                        registres[3] = (int64_t)(uintptr_t)&registres[4];
                    }
                    else {
                        fclose(pfile);
                        printf("In line %d Unknown register!", stroke_count);
                        return 1;
                    }
                }
                else if (strcmp(arg2, "e") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        reg[0].is_pointer = true;
                        reg[0].typeof_pointer = 'r';
                        registres[4] = (int64_t)(uintptr_t)&registres[0];
                    }
                    else if (strcmp(arg3, "b") == 0) {
                        reg[1].is_pointer = true;
                        reg[1].typeof_pointer = 'r';
                        registres[4] = (int64_t)(uintptr_t)&registres[1];
                    }
                    else if (strcmp(arg3, "c") == 0) {
                        reg[2].is_pointer = true;
                        reg[2].typeof_pointer = 'r';
                        registres[4] = (int64_t)(uintptr_t)&registres[2];
                    }
                    else if (strcmp(arg3, "d") == 0) {
                        reg[3].is_pointer = true;
                        reg[3].typeof_pointer = 'r';
                        registres[4] = (int64_t)(uintptr_t)&registres[3];
                    }
                    else if (strcmp(arg3, "e") == 0) {
                        reg[4].is_pointer = true;
                        reg[4].typeof_pointer = 'r';
                        registres[4] = (int64_t)(uintptr_t)&registres[4];
                    }
                    else {
                        fclose(pfile);
                        printf("In line %d Unknown register!", stroke_count);
                        return 1;
                    }
                }
                else {
                    fclose(pfile);
                    printf("In line %d Unknown register!", stroke_count);
                    return 1;
                }
            }
            else if (strcmp(arg1, "stack") == 0) {
                char *endptr;
                int64_t stack_adress = strtoll(arg3, &endptr, 10);
                if (endptr == arg3 || *endptr != '\0' || errno == ERANGE) {
                    fclose(pfile);
                    printf("In line %d Conversation failed!", stroke_count);
                    return 1;
                }
                if (stack_adress > 1000 || stack_adress < 1) {
                    fclose(pfile);
                    printf("In line %d Unknown index!", stroke_count);
                    return 1;
                }
                if (strcmp(arg2, "a") == 0) {
                    reg[0].is_pointer = true;
                    reg[0].typeof_pointer = 's';
                    registres[0] = (int64_t)(uintptr_t)&stack[stack_adress -1];
                }
                else if (strcmp(arg2, "b") == 0) {
                    reg[1].is_pointer = true;
                    reg[1].typeof_pointer = 's';
                    registres[1] = (int64_t)(uintptr_t)&stack[stack_adress -1];
                }
                else if (strcmp(arg2, "c") == 0) {
                    reg[2].is_pointer = true;
                    reg[2].typeof_pointer = 's';
                    registres[2] = (int64_t)(uintptr_t)&stack[stack_adress -1];
                }
                else if (strcmp(arg2, "d") == 0) {
                    reg[3].is_pointer = true;
                    reg[3].typeof_pointer = 's';
                    registres[3] = (int64_t)(uintptr_t)&stack[stack_adress -1];
                }
                else if (strcmp(arg2, "e") == 0) {
                    reg[4].is_pointer = true;
                    reg[4].typeof_pointer = 's';
                    registres[4] = (int64_t)(uintptr_t)&stack[stack_adress -1];
                }
                else {
                    fclose(pfile);
                    printf("In line %d Unknown register", stroke_count);
                    return 1;
                }
            }
            else {
                fclose(pfile);
                printf("In line %d Unknown memory type!", stroke_count);
                return 1;
            }
        }*/
        /*                   Module (variables)                  */ // Variables control module
        else if (strcmp(command_name, "INT") == 0) { // Variable declaration
            if (strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (strcmp(arg1, "") == 0) {
                fclose(pfile);
                printf("In line %d Unname variable!", stroke_count);
                return 1;
            }
            if (strcmp(arg2, "") == 0) {
                fclose(pfile);
                printf("In line %d Not initialized variable!", stroke_count);
                return 1;
            }
            if (variables_count != 0) {
                for (unsigned int i = 0; i < variables_count; i++) {
                    if (strcmp(variables[i].name, arg1) == 0) {
                        fclose(pfile);
                        printf("In line %d Variable is exists!", stroke_count);
                        return 1;
                    }
                }
            }
            if (variables_count == 0) {
                variables = calloc(1, sizeof(Variable));
                if (variables == NULL) {
                    fclose(pfile);
                    printf("In line %d Cannot allocate memory!", stroke_count);
                    return 1;
                }
                variables_count++;
                variables_capacity += sizeof(Variable);
            } else {
                Variable *temp = realloc(variables, (variables_count + 1) * sizeof(Variable));
                if (temp == NULL) {
                    fclose(pfile);
                    printf("In line %d Cannot allocate memory!", stroke_count);
                    return 1;
                }
                variables = temp;
                variables_count++;
                variables_capacity += sizeof(Variable);
            }
            strcpy(variables[variables_count - 1].name, arg1);
            strcpy(variables[variables_count - 1].type, "number");
            variables[variables_count - 1].address = calloc(1, sizeof(int64_t));
            if (variables[variables_count - 1].address == NULL) {
                fclose(pfile);
                variables_count--;
                printf("In line %d Cannot allocate memory!", stroke_count);
                return 1;
            }
            if (strcmp(arg2, "a") == 0) {
                *(int64_t *) variables[variables_count - 1].address = registres[0];
            } else if (strcmp(arg2, "b") == 0) {
                *(int64_t *) variables[variables_count - 1].address = registres[1];
            } else if (strcmp(arg2, "c") == 0) {
                *(int64_t *) variables[variables_count - 1].address = registres[2];
            } else if (strcmp(arg2, "d") == 0) {
                *(int64_t *) variables[variables_count - 1].address = registres[3];
            } else if (strcmp(arg2, "e") == 0) {
                *(int64_t *) variables[variables_count - 1].address = registres[4];
            } else {
                char *endptr;
                int64_t test_value = strtoll(arg2, &endptr, 10);
                if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                    fclose(pfile);
                    variables_count--;
                    printf("In line %d Conversation failed!", stroke_count);
                    return 1;
                }
                *(int64_t *) variables[variables_count - 1].address = test_value;
            }
        }
        else if (strcmp(command_name, "VAR_GET") == 0) { // Moves variable's value to register
            if (strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (strcmp(arg1, "") == 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (strcmp(arg2, "") == 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (variables_count == 0) {
                fclose(pfile);
                printf("In line %d No variables!", stroke_count);
                return 1;
            }
            size_t id = 0;
            if (variables == NULL) {
                fclose(pfile);
                printf("In line %d Memory error!", stroke_count);
                return 1;
            }
            bool is_exists = false;
            for (size_t i= 0; i < variables_count; i++) {
                if (strcmp(variables[i].name, arg1) == 0) {
                    id = i;
                    is_exists = true;
                    break;
                }
            }
            if (!is_exists) {
                fclose(pfile);
                printf("In line %d Variable not found!", stroke_count);
                return 1;
            }
            if (variables[id].address == NULL) {
                fclose(pfile);
                printf("In line %d Invalid variable address!", stroke_count);
                return 1;
            }
            if (strcmp(variables[id].type, "number") != 0) {
                fclose(pfile);
                printf("In line %d Type error!", stroke_count);
                return 1;
            }
            if (strcmp(arg2, "a") == 0) {
                registres[0] = *(int64_t*)variables[id].address;
            }
            else if (strcmp(arg2, "b") == 0) {
                registres[1] = *(int64_t*)variables[id].address;
            }
            else if (strcmp(arg2, "c") == 0) {
                registres[2] = *(int64_t*)variables[id].address;
            }
            else if (strcmp(arg2, "d") == 0) {
                registres[3] = *(int64_t*)variables[id].address;
            }
            else if (strcmp(arg2, "e") == 0) {
                registres[4] = *(int64_t*)variables[id].address;
            }
            else {
                fclose(pfile);
                printf("In line %d Unknown register!", stroke_count);
                return 1;
            }
        }
        else if (strcmp(command_name, "VAR_PUT") == 0) { // Moves register or value to variable
            if (strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (strcmp(arg1, "") == 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (strcmp(arg2, "") == 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (variables_count == 0) {
                fclose(pfile);
                printf("In line %d No variables!", stroke_count);
                return 1;
            }
            size_t id = 0;
            if (variables == NULL) {
                fclose(pfile);
                printf("In line %d Memory error!", stroke_count);
                return 1;
            }
            bool is_exists = false;
            for (size_t i= 0; i < variables_count; i++) {
                if (strcmp(variables[i].name, arg1) == 0) {
                    id = i;
                    is_exists = true;
                    break;
                }
            }
            if (!is_exists) {
                fclose(pfile);
                printf("In line %d Variable not found!", stroke_count);
                return 1;
            }
            if (variables[id].address == NULL) {
                fclose(pfile);
                printf("In line %d Invalid variable address!", stroke_count);
                return 1;
            }
            if (strcmp(variables[id].type, "number") != 0) {
                fclose(pfile);
                printf("In line %d Type error!", stroke_count);
                return 1;
            }
            if (strcmp(arg2, "a") == 0) {
               *(int64_t*)variables[id].address = registres[0];
            }
            else if (strcmp(arg2, "b") == 0) {
                *(int64_t*)variables[id].address = registres[1];
            }
            else if (strcmp(arg2, "c") == 0) {
                *(int64_t*)variables[id].address = registres[2];
            }
            else if (strcmp(arg2, "d") == 0) {
                *(int64_t*)variables[id].address = registres[3];
            }
            else if (strcmp(arg2, "e") == 0) {
                *(int64_t*)variables[id].address = registres[4];
            }
            else {
                char *endptr;
                int64_t number = strtoll(arg2, &endptr, 10);
                if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                    fclose(pfile);
                    printf("In line %d Converation failed!", stroke_count);
                    return 1;
                }
                *(int64_t*)variables[id].address = number;
            }
        }
        /*                   Module (stack)                      */ // This module is for stack
        else if (strcmp(command_name, "PUSH") == 0) { // Push register or value to stack
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (stack_top > 998) {
                fclose(pfile);
                printf("In line %d Stack overflow!", stroke_count);
                return 1;
            }
            stack_top++;
            if (strcmp(arg1, "a") == 0) {
                stack[stack_top] = registres[0];
            } else if (strcmp(arg1, "b") == 0) {
                stack[stack_top] = registres[1];
            } else if (strcmp(arg1, "c") == 0) {
                stack[stack_top] = registres[2];
            } else if (strcmp(arg1, "d") == 0) {
                stack[stack_top] = registres[3];
            } else if (strcmp(arg1, "e") == 0) {
                stack[stack_top] = registres[4];
            } else {
                char *endptr;
                int64_t put = strtoll(arg1, &endptr, 10);
                if (endptr == arg1 || *endptr != '\0' || errno == ERANGE) {
                    fclose(pfile);
                    printf("In line %d Conversation failed!", stroke_count);
                    return 1;
                }
                stack[stack_top] = put;
            }
        } else if (strcmp(command_name, "POP") == 0) { // Pops stack value and put to register
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (stack_top < 0) {
                fclose(pfile);
                printf("In line %d Stack underflow!", stroke_count);
                return 1;
            }
            if (strcmp(arg1, "a") == 0) {
                registres[0] = stack[stack_top];
            } else if (strcmp(arg1, "b") == 0) {
                registres[1] = stack[stack_top];
            } else if (strcmp(arg1, "c") == 0) {
                registres[2] = stack[stack_top];
            } else if (strcmp(arg1, "d") == 0) {
                registres[3] = stack[stack_top];
            } else if (strcmp(arg1, "e") == 0) {
                registres[4] = stack[stack_top];
            } else {
                fclose(pfile);
                printf("In line %d Invalid register!", stroke_count);
                return 1;
            }
            stack_top--;
        } else if (strcmp(command_name, "STACK_SIZE") == 0) { // Returns stack size
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (strcmp(arg1, "a") == 0) {
                registres[0] = stack_top + 1;
            } else if (strcmp(arg1, "b") == 0) {
                registres[1] = stack_top + 1;
            } else if (strcmp(arg1, "c") == 0) {
                registres[2] = stack_top + 1;
            } else if (strcmp(arg1, "d") == 0) {
                registres[3] = stack_top + 1;
            } else if (strcmp(arg1, "e") == 0) {
                registres[4] = stack_top + 1;
            } else {
                fclose(pfile);
                printf("In line %d Unknown register!", stroke_count);
                return 1;
            }
        }
        /*                   Module (random)                     */ // Random numbers generation module

        else if (strcmp(command_name, "__SYSCALL__->SETRANDOM") == 0) { // Sets seed
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (strcmp(arg1, "default") == 0) {
                srand((unsigned int) time(NULL));
            } else {
                char *endptr;
                unsigned int put = (unsigned int) strtoul(arg1, &endptr, 10);
                if (errno == ERANGE || endptr == arg1 || *endptr != '\0') {
                    fclose(pfile);
                    printf("In line %d Conversation failed!", stroke_count);
                    return 1;
                }
                srand((unsigned int) put);
            }
        } else if (strcmp(command_name, "__SYSCALL__->RANDOM") == 0) { // Generates random number from seed
            if (strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            int64_t put_t = 0;
            int64_t put = 0;
            if (strcmp(arg1, "a") == 0) {
                put = registres[0];
                if (strcmp(arg2, "a") == 0) {
                    put_t = registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    put_t = registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    put_t = registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    put_t = registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    put_t = registres[4];
                } else {
                    char *endptr;
                    int64_t put123456789 = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }

                    put_t = put123456789;
                }
            } else if (strcmp(arg1, "b") == 0) {
                put = registres[1];
                if (strcmp(arg2, "a") == 0) {
                    put_t = registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    put_t = registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    put_t = registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    put_t = registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    put_t = registres[4];
                } else {
                    char *endptr;
                    int64_t put123456788 = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    put_t = put123456788;
                }
            } else if (strcmp(arg1, "c") == 0) {
                put = registres[2];
                if (strcmp(arg2, "a") == 0) {
                    put_t = registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    put_t = registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    put_t = registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    put_t = registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    put_t = registres[4];
                } else {
                    char *endptr;
                    int64_t put123456789 = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    put_t = put123456789;
                }
            } else if (strcmp(arg1, "d") == 0) {
                put = registres[3];
                if (strcmp(arg2, "a") == 0) {
                    put_t = registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    put_t = registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    put_t = registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    put_t = registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    put_t = registres[4];
                } else {
                    char *endptr;
                    int64_t put123456789 = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    put_t = put123456789;
                }
            } else if (strcmp(arg1, "e") == 0) {
                put = registres[4];
                if (strcmp(arg2, "a") == 0) {
                    put_t = registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    put_t = registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    put_t = registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    put_t = registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    put_t = registres[4];
                } else {
                    char *endptr;
                    int64_t put123456789 = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    put_t = put123456789;
                }
            } else {
                char *endptr;
                int64_t put123456789 = strtoll(arg1, &endptr, 10);
                if (endptr == arg1 || *endptr != '\0' || errno == ERANGE) {
                    fclose(pfile);
                    printf("In line %d Conversation failed!", stroke_count);
                    return 1;
                }
                put = put123456789;
                if (strcmp(arg2, "a") == 0) {
                    put_t = registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    put_t = registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    put_t = registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    put_t = registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    put_t = registres[4];
                } else {
                    char *en;
                    put123456789 = strtoll(arg2, &en, 10);
                    if (errno == ERANGE || en == arg2 || *en != '\0') {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    put_t = put123456789;
                }
            }

            if (put <= 0) {
                fclose(pfile);
                printf("In line %d ERROR: First argument must be natural number!\n", stroke_count);
                return 1;
            }
            if (put_t > put) {
                fclose(pfile);
                printf("In line %d ERROR: Invalid random range!\n", stroke_count);
                return 1;
            }
            int64_t res = rand() % (put - put_t + 1) + put_t;
            registres[0] = res;
        }

        /*               Module (compare)                  */ // Compare function if is true ZS = 1 else ZS = 0

        else if (strcmp(command_name, "CMP") == 0) {
            if (strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (strcmp(arg2, "==") == 0) {
                if (strcmp(arg1, "a") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[0] == registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[0] == registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[0] == registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[0] == registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[0] == registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr;
                        int64_t put = (long long) strtoll(arg3, &endptr, 10);
                        if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[0] == put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "b") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[1] == registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[1] == registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[1] == registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[1] == registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[1] == registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr;
                        int64_t put = (long long) strtoll(arg3, &endptr, 10);
                        if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[1] == put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "c") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[2] == registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[2] == registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[2] == registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[2] == registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[2] == registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr;
                        int64_t put = (long long) strtoll(arg3, &endptr, 10);
                        if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[2] == put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "d") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[3] == registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[3] == registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[3] == registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[3] == registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[3] == registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr;
                        int64_t put = (long long) strtoll(arg3, &endptr, 10);
                        if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[3] == put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "e") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[4] == registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[4] == registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[4] == registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[4] == registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[4] == registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr;
                        int64_t put = (long long) strtoll(arg3, &endptr, 10);
                        if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[4] == put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else {
                    char *endptr;
                    int64_t put = (long long) strtoll(arg1, &endptr, 10);
                    if (errno == ERANGE || endptr == arg1 || *endptr != '\0') {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    if (strcmp(arg3, "a") == 0) {
                        if (put == registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (put == registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (put == registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (put == registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (put == registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr_t;
                        int64_t put_r = (long long) strtoll(arg3, &endptr_t, 10);
                        if (errno == ERANGE || endptr_t == arg3 || *endptr_t != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (put == put_r) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                }
            } else if (strcmp(arg2, "<") == 0) {
                if (strcmp(arg1, "a") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[0] < registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[0] < registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[0] < registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[0] < registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[0] < registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr_t;
                        int64_t put = (long long) strtoll(arg3, &endptr_t, 10);
                        if (errno == ERANGE || endptr_t == arg3 || *endptr_t != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[0] < put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "b") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[1] < registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[1] < registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[1] < registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[1] < registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[1] < registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr_t;
                        int64_t put = (long long) strtoll(arg3, &endptr_t, 10);
                        if (errno == ERANGE || endptr_t == arg3 || *endptr_t != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[1] < put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "c") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[2] < registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[2] < registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[2] < registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[2] < registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[2] < registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr_t;
                        int64_t put = (long long) strtoll(arg3, &endptr_t, 10);
                        if (errno == ERANGE || endptr_t == arg3 || *endptr_t != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[2] < put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "d") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[3] < registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[3] < registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[3] < registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[3] < registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[3] < registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr_t;
                        int64_t put = (long long) strtoll(arg3, &endptr_t, 10);
                        if (errno == ERANGE || endptr_t == arg3 || *endptr_t != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[3] < put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "e") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[4] < registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[4] < registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[4] < registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[4] < registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[4] < registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr_t;
                        int64_t put = (long long) strtoll(arg3, &endptr_t, 10);
                        if (errno == ERANGE || endptr_t == arg3 || *endptr_t != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[4] < put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else {
                    char *endptr_t;
                    int64_t put = (long long) strtoll(arg1, &endptr_t, 10);
                    if (errno == ERANGE || endptr_t == arg1 || *endptr_t != '\0') {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    if (strcmp(arg3, "a") == 0) {
                        if (put < registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (put < registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (put < registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (put < registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (put < registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr;
                        int64_t put_r = (long long) strtoll(arg3, &endptr, 10);
                        if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (put < put_r) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                }
            } else if (strcmp(arg2, ">") == 0) {
                if (strcmp(arg1, "a") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[0] > registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[0] > registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[0] > registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[0] > registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[0] > registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr_t;
                        int64_t put = (long long) strtoll(arg3, &endptr_t, 10);
                        if (errno == ERANGE || endptr_t == arg3 || *endptr_t != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[0] > put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "b") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[1] > registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[1] > registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[1] > registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[1] > registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[1] > registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr_t;
                        int64_t put = (long long) strtoll(arg3, &endptr_t, 10);
                        if (errno == ERANGE || endptr_t == arg3 || *endptr_t != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[1] > put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "c") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[2] > registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[2] > registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[2] > registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[2] > registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[2] > registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr;
                        int64_t put = (long long) strtoll(arg3, &endptr, 10);
                        if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[2] > put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "d") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[3] > registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[3] > registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[3] > registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[3] > registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[3] > registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr_t;
                        int64_t put = (long long) strtoll(arg3, &endptr_t, 10);
                        if (errno == ERANGE || endptr_t == arg3 || *endptr_t != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[3] > put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "e") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[4] > registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[4] > registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[4] > registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[4] > registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[4] > registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr_t;
                        int64_t put = (long long) strtoll(arg3, &endptr_t, 10);
                        if (errno == ERANGE || endptr_t == arg3 || *endptr_t != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[4] > put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else {
                    char *endptr_t;
                    int64_t put = (long long) strtoll(arg1, &endptr_t, 10);
                    if (errno == ERANGE || endptr_t == arg1 || *endptr_t != '\0') {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    if (strcmp(arg3, "a") == 0) {
                        if (put > registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (put > registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (put > registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (put > registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (put > registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr;
                        int64_t put_r = (long long) strtoll(arg3, &endptr, 10);
                        if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (put > put_r) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                }
            } else if (strcmp(arg2, ">=") == 0) {
                if (strcmp(arg1, "a") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[0] >= registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[0] >= registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[0] >= registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[0] >= registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[0] >= registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr;
                        int64_t put = (long long) strtoll(arg3, &endptr, 10);
                        if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[0] >= put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "b") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[1] >= registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[1] >= registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[1] >= registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[1] >= registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[1] >= registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr;
                        int64_t put = (long long) strtoll(arg3, &endptr, 10);
                        if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[1] >= put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "c") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[2] >= registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[2] >= registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[2] >= registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[2] >= registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[2] >= registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr;
                        int64_t put = (long long) strtoll(arg3, &endptr, 10);
                        if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[2] >= put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "d") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[3] >= registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[3] >= registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[3] >= registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[3] >= registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[3] >= registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr;
                        int64_t put = (long long) strtoll(arg3, &endptr, 10);
                        if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[3] >= put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "e") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[4] >= registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[4] >= registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[4] >= registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[4] >= registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[4] >= registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr;
                        int64_t put = (long long) strtoll(arg3, &endptr, 10);
                        if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[4] >= put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else {
                    char *endptr;
                    int64_t put = (long long) strtoll(arg1, &endptr, 10);
                    if (errno == ERANGE || endptr == arg1 || *endptr != '\0') {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    if (strcmp(arg3, "a") == 0) {
                        if (put >= registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (put >= registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (put >= registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (put >= registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (put >= registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr_t;
                        int64_t put_r = (long long) strtoll(arg3, &endptr_t, 10);
                        if (errno == ERANGE || endptr_t == arg3 || *endptr_t != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (put >= put_r) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                }
            } else if (strcmp(arg2, "<=") == 0) {
                if (strcmp(arg1, "a") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[0] <= registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[0] <= registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[0] <= registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[0] <= registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[0] <= registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr;
                        int64_t put = (long long) strtoll(arg3, &endptr, 10);
                        if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[0] <= put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "b") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[1] <= registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[1] <= registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[1] <= registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[1] <= registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[1] <= registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr;
                        int64_t put = (long long) strtoll(arg3, &endptr, 10);
                        if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[1] <= put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "c") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[2] <= registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[2] <= registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[2] <= registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[2] <= registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[2] <= registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr;
                        int64_t put = (long long) strtoll(arg3, &endptr, 10);
                        if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[2] <= put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "d") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[3] <= registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[3] <= registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[3] <= registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[3] <= registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[3] <= registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr;
                        int64_t put = (long long) strtoll(arg3, &endptr, 10);
                        if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[3] <= put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "e") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[4] <= registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[4] <= registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[4] <= registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[4] <= registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[4] <= registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr;
                        int64_t put = (long long) strtoll(arg3, &endptr, 10);
                        if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[4] <= put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else {
                    char *endptr;
                    int64_t put = (long long) strtoll(arg1, &endptr, 10);
                    if (errno == ERANGE || endptr == arg1 || *endptr != '\0') {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    if (strcmp(arg3, "a") == 0) {
                        if (put <= registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (put <= registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (put <= registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (put <= registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (put <= registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr_t;
                        int64_t put_r = (long long) strtoll(arg3, &endptr_t, 10);
                        if (errno == ERANGE || endptr_t == arg3 || *endptr_t != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (put <= put_r) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                }
            } else if (strcmp(arg2, "!=") == 0) {
                if (strcmp(arg1, "a") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[0] != registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[0] != registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[0] != registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[0] != registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[0] != registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr;
                        int64_t put = (long long) strtoll(arg3, &endptr, 10);
                        if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[0] != put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "b") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[1] != registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[1] != registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[1] != registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[1] != registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[1] != registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr;
                        int64_t put = (long long) strtoll(arg3, &endptr, 10);
                        if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[1] != put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "c") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[2] != registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[2] != registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[2] != registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[2] != registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[2] != registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr;
                        int64_t put = (long long) strtoll(arg3, &endptr, 10);
                        if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[2] != put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "d") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[3] != registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[3] != registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[3] != registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[3] != registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[3] != registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr;
                        int64_t put = (long long) strtoll(arg3, &endptr, 10);
                        if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[3] != put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else if (strcmp(arg1, "e") == 0) {
                    if (strcmp(arg3, "a") == 0) {
                        if (registres[4] != registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (registres[4] != registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (registres[4] != registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (registres[4] != registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (registres[4] != registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr;
                        int64_t put = (long long) strtoll(arg3, &endptr, 10);
                        if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (registres[4] != put) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                } else {
                    char *endptr;
                    int64_t put = (long long) strtoll(arg1, &endptr, 10);
                    if (errno == ERANGE || endptr == arg1 || *endptr != '\0') {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    if (strcmp(arg3, "a") == 0) {
                        if (put != registres[0]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "b") == 0) {
                        if (put != registres[1]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "c") == 0) {
                        if (put != registres[2]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "d") == 0) {
                        if (put != registres[3]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else if (strcmp(arg3, "e") == 0) {
                        if (put != registres[4]) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    } else {
                        char *endptr_t;
                        int64_t put_r = (long long) strtoll(arg3, &endptr_t, 10);
                        if (errno == ERANGE || endptr_t == arg3 || *endptr_t != '\0') {
                            fclose(pfile);
                            printf("In line %d Conversation failed!", stroke_count);
                            return 1;
                        }
                        if (put != put_r) {
                            code_if = 1;
                        } else {
                            code_if = 0;
                        }
                    }
                }
            } else {
                fclose(pfile);
                printf("In line %d Unknown operator!", stroke_count);
                return 1;
            }
        } else if (strcmp(command_name, "JIF") == 0) { // Jumps if ZS is 0 or jump if false
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (code_if == 0) {
                rewind(pfile);
                while (1) {
                    int x = '\0';
                    while (x != ':') {
                        x = fgetc(pfile);
                        if (x == EOF) {
                            fclose(pfile);
                            printf("In line %d Label not found!\n", stroke_count);
                            return 1;
                        }
                    }
                    int result = fseek(pfile, 1, SEEK_CUR);
                    if (result != 0) {
                        fclose(pfile);
                        printf("In line %d Fseek error!\n", stroke_count);
                        return 1;
                    }
                    for (int i = 0; 1 == 1; i++) {
                        char proverka[100];
                        char *status = 0;
                        status = fgets(proverka, sizeof(proverka), pfile);
                        if (status == NULL) {
                            fclose(pfile);
                            printf("In line %d Undefined Behavior!\n", stroke_count);
                            return 1;
                        }
                        proverka[strcspn(proverka, "\r\n")] = '\0';
                        if (strcmp(proverka, arg1) == 0) {
                            goto exitg;
                        } else {
                            break;
                        }
                    }
                }
            exitg:;
            }
        } else if (strcmp(command_name, "JIT") == 0) { // Jumps if ZS is 1 or jump if true
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (code_if == 1) {
                rewind(pfile);
                while (1) {
                    int x = '\0';
                    while (x != ':') {
                        x = fgetc(pfile);
                        if (x == EOF) {
                            fclose(pfile);
                            printf("In line %d Label not found!", stroke_count);
                            return 1;
                        }
                    }
                    int result = fseek(pfile, 1, SEEK_CUR);
                    if (result != 0) {
                        fclose(pfile);
                        printf("In line %d Fseek error!\n", stroke_count);
                        return 1;
                    }
                    for (int i = 0; 1 == 1; i++) {
                        char proverka[100];
                        char *status = 0;
                        status = fgets(proverka, sizeof(proverka), pfile);
                        if (status == NULL) {
                            fclose(pfile);
                            printf("In line %d Undefined Behavior!", stroke_count);
                            return 1;
                        }
                        proverka[strcspn(proverka, "\r\n")] = '\0';
                        if (strcmp(proverka, arg1) == 0) {
                            goto hug;
                        } else {
                            break;
                        }
                    }
                }
            hug:;
            }
        }

        /*                Module (labels and jumps)         */

        else if (strcmp(command_name, "JMP") == 0) { // Jumps to label label syntax- : space name
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            rewind(pfile);
            while (1) {
                int x = '\0';
                while (x != ':') {
                    x = fgetc(pfile);
                    if (x == EOF) {
                        fclose(pfile);
                        printf("In line %d Label not found!", stroke_count);
                        return 1;
                    }
                }
                int result = fseek(pfile, 1, SEEK_CUR);
                if (result != 0) {
                    fclose(pfile);
                    printf("In line %d Fseek error!", stroke_count);
                    return 1;
                }
                for (int i = 0; 1 == 1; i++) {
                    char proverka[100];
                    char *status = 0;
                    status = fgets(proverka, sizeof(proverka), pfile);
                    if (status == NULL) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    proverka[strcspn(proverka, "\r\n")] = '\0';
                    if (strcmp(proverka, arg1) == 0) {
                        goto labelh;
                    } else {
                        break;
                    }
                }
            }
        labelh:;
        }

        /*            Module (functions)       */ // This module is function module

        else if (strcmp(command_name, "CALL") == 0) { // Calling functions
            if (strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown argument!", stroke_count);
                return 1;
            }
            stack_pointer++;
            if (stack_pointer >= 10000 || stack_pointer < 0) {
                fclose(pfile);
                printf("In line %d Function limit!\n", stroke_count);
                return 1;
            }
            return_stack[stack_pointer] = ftell(pfile);
            if (return_stack[stack_pointer] == -1) {
                fclose(pfile);
                printf("In line %d Ftell error!", stroke_count);
                return 1;
            }
            if (strcmp(arg2, "") == 0) {
                arguments[stack_pointer][0] = 0;
                arguments[stack_pointer][1] = 0;
                goto no_arg;
            }
            if (strcmp(arg3, "") == 0) {
                strcpy(arg3, "0");
            }
            if (strcmp(arg2, "a") == 0) {
                if (strcmp(arg3, "a") == 0) {
                    arguments[stack_pointer][0] = registres[0];
                    arguments[stack_pointer][1] = registres[0];
                } else if (strcmp(arg3, "b") == 0) {
                    arguments[stack_pointer][0] = registres[0];
                    arguments[stack_pointer][1] = registres[1];
                } else if (strcmp(arg3, "c") == 0) {
                    arguments[stack_pointer][0] = registres[0];
                    arguments[stack_pointer][1] = registres[2];
                } else if (strcmp(arg3, "d") == 0) {
                    arguments[stack_pointer][0] = registres[0];
                    arguments[stack_pointer][1] = registres[3];
                } else if (strcmp(arg3, "e") == 0) {
                    arguments[stack_pointer][0] = registres[0];
                    arguments[stack_pointer][1] = registres[4];
                } else {
                    char *endptr2;
                    int64_t put_r = strtoll(arg3, &endptr2, 10);
                    if (errno == ERANGE || endptr2 == arg3 || *endptr2 != '\0') {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    arguments[stack_pointer][0] = registres[0];
                    arguments[stack_pointer][1] = put_r;
                }
            } else if (strcmp(arg2, "b") == 0) {
                if (strcmp(arg3, "a") == 0) {
                    arguments[stack_pointer][0] = registres[1];
                    arguments[stack_pointer][1] = registres[0];
                } else if (strcmp(arg3, "b") == 0) {
                    arguments[stack_pointer][0] = registres[1];
                    arguments[stack_pointer][1] = registres[1];
                } else if (strcmp(arg3, "c") == 0) {
                    arguments[stack_pointer][0] = registres[1];
                    arguments[stack_pointer][1] = registres[2];
                } else if (strcmp(arg3, "d") == 0) {
                    arguments[stack_pointer][0] = registres[1];
                    arguments[stack_pointer][1] = registres[3];
                } else if (strcmp(arg3, "e") == 0) {
                    arguments[stack_pointer][0] = registres[1];
                    arguments[stack_pointer][1] = registres[4];
                } else {
                    char *endptr2;
                    int64_t put_r = strtoll(arg3, &endptr2, 10);
                    if (errno == ERANGE || endptr2 == arg3 || *endptr2 != '\0') {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    arguments[stack_pointer][0] = registres[1];
                    arguments[stack_pointer][1] = put_r;
                }
            } else if (strcmp(arg2, "c") == 0) {
                if (strcmp(arg3, "a") == 0) {
                    arguments[stack_pointer][0] = registres[2];
                    arguments[stack_pointer][1] = registres[0];
                } else if (strcmp(arg3, "b") == 0) {
                    arguments[stack_pointer][0] = registres[2];
                    arguments[stack_pointer][1] = registres[1];
                } else if (strcmp(arg3, "c") == 0) {
                    arguments[stack_pointer][0] = registres[2];
                    arguments[stack_pointer][1] = registres[2];
                } else if (strcmp(arg3, "d") == 0) {
                    arguments[stack_pointer][0] = registres[2];
                    arguments[stack_pointer][1] = registres[3];
                } else if (strcmp(arg3, "e") == 0) {
                    arguments[stack_pointer][0] = registres[2];
                    arguments[stack_pointer][1] = registres[4];
                } else {
                    char *endptr2;
                    int64_t put_r = strtoll(arg3, &endptr2, 10);
                    if (errno == ERANGE || endptr2 == arg3 || *endptr2 != '\0') {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    arguments[stack_pointer][0] = registres[2];
                    arguments[stack_pointer][1] = put_r;
                }
            } else if (strcmp(arg2, "d") == 0) {
                if (strcmp(arg3, "a") == 0) {
                    arguments[stack_pointer][0] = registres[3];
                    arguments[stack_pointer][1] = registres[0];
                } else if (strcmp(arg3, "b") == 0) {
                    arguments[stack_pointer][0] = registres[3];
                    arguments[stack_pointer][1] = registres[1];
                } else if (strcmp(arg3, "c") == 0) {
                    arguments[stack_pointer][0] = registres[3];
                    arguments[stack_pointer][1] = registres[2];
                } else if (strcmp(arg3, "d") == 0) {
                    arguments[stack_pointer][0] = registres[3];
                    arguments[stack_pointer][1] = registres[3];
                } else if (strcmp(arg3, "e") == 0) {
                    arguments[stack_pointer][0] = registres[3];
                    arguments[stack_pointer][1] = registres[4];
                } else {
                    char *endptr2;
                    int64_t put_r = strtoll(arg3, &endptr2, 10);
                    if (errno == ERANGE || endptr2 == arg3 || *endptr2 != '\0') {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    arguments[stack_pointer][0] = registres[3];
                    arguments[stack_pointer][1] = put_r;
                }
            } else if (strcmp(arg2, "e") == 0) {
                if (strcmp(arg3, "a") == 0) {
                    arguments[stack_pointer][0] = registres[4];
                    arguments[stack_pointer][1] = registres[0];
                } else if (strcmp(arg3, "b") == 0) {
                    arguments[stack_pointer][0] = registres[4];
                    arguments[stack_pointer][1] = registres[1];
                } else if (strcmp(arg3, "c") == 0) {
                    arguments[stack_pointer][0] = registres[4];
                    arguments[stack_pointer][1] = registres[2];
                } else if (strcmp(arg3, "d") == 0) {
                    arguments[stack_pointer][0] = registres[4];
                    arguments[stack_pointer][1] = registres[3];
                } else if (strcmp(arg3, "e") == 0) {
                    arguments[stack_pointer][0] = registres[4];
                    arguments[stack_pointer][1] = registres[4];
                } else {
                    char *endptr2;
                    int64_t put_r = strtoll(arg3, &endptr2, 10);
                    if (errno == ERANGE || endptr2 == arg3 || *endptr2 != '\0') {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    arguments[stack_pointer][0] = registres[4];
                    arguments[stack_pointer][1] = put_r;
                }
            } else {
                if (strcmp(arg3, "a") == 0) {
                    arguments[stack_pointer][1] = registres[0];
                } else if (strcmp(arg3, "b") == 0) {
                    arguments[stack_pointer][1] = registres[1];
                } else if (strcmp(arg3, "c") == 0) {
                    arguments[stack_pointer][1] = registres[2];
                } else if (strcmp(arg3, "d") == 0) {
                    arguments[stack_pointer][1] = registres[3];
                } else if (strcmp(arg3, "e") == 0) {
                    arguments[stack_pointer][1] = registres[4];
                } else {
                    char *endptr;
                    int64_t put_tr = strtoll(arg3, &endptr, 10);
                    if (errno == ERANGE || endptr == arg3 || *endptr != '\0') {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    arguments[stack_pointer][1] = put_tr;
                }
                char *endptr_t;
                int64_t put = strtoll(arg2, &endptr_t, 10);
                if (errno == ERANGE || endptr_t == arg2 || *endptr_t != '\0') {
                    fclose(pfile);
                    printf("In line %d Conversation failed!", stroke_count);
                    return 1;
                }
                arguments[stack_pointer][0] = put;
            }
        no_arg:
            for (int i = 0; i < 5; i++) {
                register_stack[stack_pointer][i] = registres[i];
            }
            for (int i = 0; i < 5; i++) {
                registres[i] = 0;
            }
            rewind(pfile);
            while (1) {
                int x = '\0';
                while (x != ':') {
                    x = fgetc(pfile);
                    if (x == EOF) {
                        fclose(pfile);
                        printf("In line %d Label not found!", stroke_count);
                        return 1;
                    }
                }
                int result = fseek(pfile, 1, SEEK_CUR);
                if (result != 0) {
                    fclose(pfile);
                    printf("in line %d Fseek error!", stroke_count);
                    return 1;
                }
                for (int i = 0; 1 == 1; i++) {
                    char proverka[100];
                    char *status = 0;
                    status = fgets(proverka, sizeof(proverka), pfile);

                    if (status == NULL) {
                        fclose(pfile);
                        printf("In line %d Undefined behavior!\n", stroke_count);
                        return 1;
                    }

                    proverka[strcspn(proverka, "\r\n")] = '\0';
                    if (strcmp(proverka, arg1) == 0) {
                        goto labelg;
                    } else {
                        break;
                    }
                }
            }
        labelg:;
        } else if (strcmp(command_name, "ARG") == 0) { //  Move arguments to register
            if (strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (stack_pointer < 0 || stack_pointer >= 10000) {
                fclose(pfile);
                printf("In line %d Invalid stack pointer!\n", stroke_count);
                return 1;
            }
            if (strcmp(arg1, "a") == 0) {
                if (strcmp(arg2, "1") == 0) {
                    registres[0] = arguments[stack_pointer][0];
                } else if (strcmp(arg2, "2") == 0) {
                    registres[0] = arguments[stack_pointer][1];
                } else {
                    fclose(pfile);
                    printf("In line %d ERROR please write 1 or 2!\n", stack_pointer);
                    return 1;
                }
            } else if (strcmp(arg1, "b") == 0) {
                if (strcmp(arg2, "1") == 0) {
                    registres[1] = arguments[stack_pointer][0];
                } else if (strcmp(arg2, "2") == 0) {
                    registres[1] = arguments[stack_pointer][1];
                } else {
                    fclose(pfile);
                    printf("In line %d ERROR please write 1 or 2!\n", stack_pointer);
                    return 1;
                }
            } else if (strcmp(arg1, "c") == 0) {
                if (strcmp(arg2, "1") == 0) {
                    registres[2] = arguments[stack_pointer][0];
                } else if (strcmp(arg2, "2") == 0) {
                    registres[2] = arguments[stack_pointer][1];
                } else {
                    fclose(pfile);
                    printf("In line %d ERROR please write 1 or 2!\n", stack_pointer);
                    return 1;
                }
            } else if (strcmp(arg1, "d") == 0) {
                if (strcmp(arg2, "1") == 0) {
                    registres[3] = arguments[stack_pointer][0];
                } else if (strcmp(arg2, "2") == 0) {
                    registres[3] = arguments[stack_pointer][1];
                } else {
                    fclose(pfile);
                    printf("In line %d ERROR please write 1 or 2!\n", stack_pointer);
                    return 1;
                }
            } else if (strcmp(arg1, "e") == 0) {
                if (strcmp(arg2, "1") == 0) {
                    registres[4] = arguments[stack_pointer][0];
                } else if (strcmp(arg2, "2") == 0) {
                    registres[4] = arguments[stack_pointer][1];
                } else {
                    fclose(pfile);
                    printf("In line %d ERROR please write 1 or 2!\n", stack_pointer);
                    return 1;
                }
            } else {
                fclose(pfile);
                printf("In line %d register not found!\n", stack_pointer);
                return 1;
            }
        } else if (strcmp(command_name, "RET") == 0) { // Return value
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (stack_pointer < 0 || stack_pointer >= 10000) {
                fclose(pfile);
                printf("VM error: invalid stack_pointer: %d\n", stack_pointer);
                return 1;
            }
            int return_register = -1;

            if (strcmp(arg1, "a") == 0) return_register = 0;
            else if (strcmp(arg1, "b") == 0) return_register = 1;
            else if (strcmp(arg1, "c") == 0) return_register = 2;
            else if (strcmp(arg1, "d") == 0) return_register = 3;
            else if (strcmp(arg1, "e") == 0) return_register = 4;
            else {
                fclose(pfile);
                printf("In line %d register not found!\n", stroke_count);
                return 1;
            }
            long long value = registres[return_register];
            for (int i = 0; i < 5; i++) {
                registres[i] = register_stack[stack_pointer][i];
            }
            registres[return_register] = value;
            int result = fseek(pfile, return_stack[stack_pointer], SEEK_SET);
            if (result != 0) {
                fclose(pfile);
                printf("In line %d fseek error", stroke_count);
                return 1;
            }
            return_stack[stack_pointer] = 0;
            for (int i = 0; i < 5; i++) {
                register_stack[stack_pointer][i] = 0;
            }
            for (int i = 0; i < 2; i++) {
                arguments[stack_pointer][i] = 0;
            }
            stack_pointer--;
        }

        /*           Module (audio)                  */ // Audio module uses Raylib audio :)
#ifndef _NO_AUDIO
        else if (strcmp(command_name, "AUDIO_INIT") == 0 && audio_mod) {
            if (strcmp(arg1, "") != 0 || strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            SetTraceLogLevel(LOG_NONE);
            InitAudioDevice();
            SetMasterVolume(1.0f);
            if (!IsAudioDeviceReady()) {
                fclose(pfile);
                printf("In line %d Audio initialization failed!\n", stroke_count);
                return 1;
            }
        } else if (strcmp(command_name, "AUDIO_CLOSE") == 0 && audio_mod) {
            if (strcmp(arg1, "") != 0 || strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            CloseAudioDevice();

            if (IsAudioDeviceReady()) {
                fclose(pfile);
                printf("In line %d Audio device was not closed!\n", stroke_count);
                return 1;
            }
        } else if (strcmp(command_name, "AUDIO_VOLUME") == 0 && audio_mod) {
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            char *endptr;
            float volume = 0.0f;
            if (strcmp(arg1, "a") == 0) {
                volume = (float) registres[0] / 10;
            } else if (strcmp(arg1, "b") == 0) {
                volume = (float) registres[1] / 10;
            } else if (strcmp(arg1, "c") == 0) {
                volume = (float) registres[2] / 10;
            } else if (strcmp(arg1, "d") == 0) {
                volume = (float) registres[3] / 10;
            } else if (strcmp(arg1, "e") == 0) {
                volume = (float) registres[4] / 10;
            } else {
                volume = (float) (strtof(arg1, &endptr)) / 10;
                if (errno == ERANGE || endptr == arg1 || *endptr != '\0' || !isfinite(volume)) {
                    printf("In line %d Argument error: %s\n", stroke_count, arg1);
                    return 1;
                }
            }
            if (volume < 0.0f || volume > 1.0f) {
                fclose(pfile);
                printf("In line %d Invalid volume!", stroke_count);
                return 1;
            }
            SetMasterVolume(volume);
        } else if (strcmp(command_name, "AUDIO_READY") == 0 && audio_mod) {
            if (strcmp(arg1, "") != 0 || strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            registres[0] = IsAudioDeviceReady() ? 1 : 0;
        } else if (strcmp(command_name, "AUDIO_GET_VOLUME") == 0 && audio_mod) {
            if (strcmp(arg1, "") != 0 || strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            registres[0] = (int64_t) (GetMasterVolume() * 10.0f);
        } else if (strcmp(command_name, "AUDIO_LOAD_WAVE") == 0 && audio_mod) {
            if (strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            char final[1000] = "";
            snprintf(final, sizeof(final), "%s%s%s", arg1, arg2, arg3);
            if (counter > 999) {
                fclose(pfile);
                printf("In line %d Wave overflow!", stroke_count);
                return 1;
            }
            wave[counter] = LoadWave(final);
            if (!IsWaveValid(wave[counter])) {
                fclose(pfile);
                printf("In line %d Wave load failed!", stroke_count);
                return 1;
            }
            counter++;
        } else if (strcmp(command_name, "AUDIO_LOAD_SOUND") == 0 && audio_mod) {
            if (strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            char final[1000] = "";
            snprintf(final, sizeof(final), "%s%s%s", arg1, arg2, arg3);
            if (sound_counter > 999) {
                fclose(pfile);
                printf("In line %d Sound overflow!", stroke_count);
                return 1;
            }
            sound[sound_counter] = LoadSound(final);
            if (!IsSoundValid(sound[sound_counter])) {
                fclose(pfile);
                printf("In line %d Sound load failed!", stroke_count);
                return 1;
            }
            sound_counter++;
        } else if (strcmp(command_name, "AUDIO_LOAD_SOUND_FROM_WAVE") == 0 && audio_mod) {
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            char *endptr;
            int index = strtol(arg1, &endptr, 10);
            if (errno == ERANGE || endptr == arg1 || *endptr != '\0' || index < 0 || index > 999 || index >= counter) {
                printf("In line %d Invalid index!", stroke_count);
                fclose(pfile);
                return 1;
            }
            if (sound_counter > 999) {
                fclose(pfile);
                printf("In line %d Sound overflow!", stroke_count);
                return 1;
            }
            sound[sound_counter] = LoadSoundFromWave(wave[index]);
            if (!IsSoundValid(sound[sound_counter])) {
                fclose(pfile);
                printf("In line %d Sound load failed!", stroke_count);
                return 1;
            }
            sound_counter++;
        } else if (strcmp(command_name, "AUDIO_UNLOAD_SOUND") == 0 && audio_mod) {
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            char *endptr;
            int index = strtol(arg1, &endptr, 10);
            if (errno == ERANGE || endptr == arg1 || *endptr != '\0' || index < 0 || index > 999) {
                fclose(pfile);
                printf("In line %d Invalid index!", stroke_count);
                return 1;
            }
            if (index >= sound_counter) {
                fclose(pfile);
                printf("In line %d Invalid index!", stroke_count);
                return 1;
            }
            UnloadSound(sound[index]);
            sound[index] = (Sound){0};
            for (int i = index; i < sound_counter - 1; i++) {
                sound[i] = sound[i + 1];
            }
            sound_counter--;
            sound[sound_counter] = (Sound){0};
        } else if (strcmp(command_name, "AUDIO_PLAY_SOUND") == 0 && audio_mod) {
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            char *endptr;
            int index = strtol(arg1, &endptr, 10);
            if (errno == ERANGE || endptr == arg1 || *endptr != '\0' ||
                index < 0 || index >= sound_counter) {
                fclose(pfile);
                printf("In line %d Invalid sound index!", stroke_count);
                return 1;
            }
            PlaySound(sound[index]);
            while (IsSoundPlaying(sound[index])) {
            }
        } else if (strcmp(command_name, "AUDIO_UNLOAD_WAVE") == 0 && audio_mod) {
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            char *endptr;
            int index = strtol(arg1, &endptr, 10);
            if (errno == ERANGE || endptr == arg1 || *endptr != '\0' || index < 0 || index > 999) {
                fclose(pfile);
                printf("In line %d Invalid index!", stroke_count);
                return 1;
            }
            if (index >= counter) {
                fclose(pfile);
                printf("In line %d Invalid index!", stroke_count);
                return 1;
            }
            UnloadWave(wave[index]);
            wave[index] = (Wave){0};
            for (int i = index; i < counter - 1; i++) {
                wave[i] = wave[i + 1];
            }
            counter--;
            wave[counter] = (Wave){0};
        } else if (strcmp(command_name, "AUDIO_LOAD_SOUND_ALIAS") == 0 && audio_mod) {
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            char *endptr;
            int index = strtol(arg1, &endptr, 10);
            if (errno == ERANGE || endptr == arg1 || *endptr != '\0' || index < 0 || index > 999) {
                fclose(pfile);
                printf("In line %d Invalid index!", stroke_count);
                return 1;
            }
            if (index >= sound_counter) {
                fclose(pfile);
                printf("In line %d Invalid index!", stroke_count);
                return 1;
            }
            if (sound_alias_counter >= 1000) {
                fclose(pfile);
                printf("In line %d Sound alias limit reached!\n", stroke_count);
                return 1;
            }
            sound_alias[sound_alias_counter] = LoadSoundAlias(sound[index]);
            sound_alias_counter++;
        } else if (strcmp(command_name, "AUDIO_UNLOAD_SOUND_ALIAS") == 0 && audio_mod) {
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            char *endptr;
            int index = strtol(arg1, &endptr, 10);
            if (errno == ERANGE || endptr == arg1 || *endptr != '\0' || index < 0 || index > 999) {
                fclose(pfile);
                printf("In line %d Invalid index!", stroke_count);
                return 1;
            }
            if (index >= sound_alias_counter) {
                fclose(pfile);
                printf("In line %d Invalid index!", stroke_count);
                return 1;
            }
            UnloadSoundAlias(sound_alias[index]);
            sound_alias[index] = (Sound){0};
            for (int i = index; i < sound_alias_counter - 1; i++) {
                sound_alias[i] = sound_alias[i + 1];
            }
            sound_alias_counter--;
            sound_alias[sound_alias_counter] = (Sound){0};
        } else if (strcmp(command_name, "AUDIO_EXPORT_WAVE") == 0 && audio_mod) {
            if (strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            char *endptr;
            int index = strtol(arg1, &endptr, 10);
            if (errno == ERANGE || endptr == arg1 || *endptr != '\0' || index < 0 || index > 999) {
                fclose(pfile);
                printf("In line %d Invalid index!", stroke_count);
                return 1;
            }
            if (index >= counter) {
                fclose(pfile);
                printf("In line %d Invalid index!", stroke_count);
                return 1;
            }
            char final[10000] = "";
            snprintf(final, sizeof(final), "%s%s", arg2, arg3);
            bool status = ExportWave(wave[index], final);
            if (!status) {
                fclose(pfile);
                printf("In line %d Error cannot export your wave to file!", stroke_count);
                return 1;
            }
        } else if (strcmp(command_name, "AUDIO_EXPORT_WAVE_AS_CODE") == 0 && audio_mod) {
            if (strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            char *endptr;
            int index = strtol(arg1, &endptr, 10);
            if (errno == ERANGE || endptr == arg1 || *endptr != '\0' || index < 0 || index > 999) {
                fclose(pfile);
                printf("In line %d Invalid index!", stroke_count);
                return 1;
            }
            if (index >= counter) {
                fclose(pfile);
                printf("In line %d Invalid index!", stroke_count);
                return 1;
            }
            char final[10000] = "";
            snprintf(final, sizeof(final), "%s%s", arg2, arg3);
            bool status = ExportWaveAsCode(wave[index], final);
            if (!status) {
                fclose(pfile);
                printf("In line %d Error cannot export your wave to file!", stroke_count);
                return 1;
            }
        } else if (strcmp(command_name, "AUDIO_STOP_SOUND") == 0 && audio_mod) {
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            char *endptr;
            int index = strtol(arg1, &endptr, 10);
            if (errno == ERANGE || endptr == arg1 || *endptr != '\0' ||
                index < 0 || index >= sound_counter) {
                fclose(pfile);
                printf("In line %d Invalid sound index!", stroke_count);
                return 1;
            }
            StopSound(sound[index]);
        } else if (strcmp(command_name, "AUDIO_PAUSE_SOUND") == 0 && audio_mod) {
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            char *endptr;
            int index = strtol(arg1, &endptr, 10);
            if (errno == ERANGE || endptr == arg1 || *endptr != '\0' ||
                index < 0 || index >= sound_counter) {
                fclose(pfile);
                printf("In line %d Invalid sound index!", stroke_count);
                return 1;
            }
            PauseSound(sound[index]);
        } else if (strcmp(command_name, "AUDIO_RESUME_SOUND") == 0 && audio_mod) {
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            char *endptr;
            int index = strtol(arg1, &endptr, 10);
            if (errno == ERANGE || endptr == arg1 || *endptr != '\0' ||
                index < 0 || index >= sound_counter) {
                fclose(pfile);
                printf("In line %d Invalid sound index!", stroke_count);
                return 1;
            }
            ResumeSound(sound[index]);
        } else if (strcmp(command_name, "AUDIO_IS_SOUND_PLAYING") == 0 && audio_mod) {
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            char *endptr;
            int index = strtol(arg1, &endptr, 10);
            if (errno == ERANGE || endptr == arg1 || *endptr != '\0' ||
                index < 0 || index >= sound_counter) {
                fclose(pfile);
                printf("In line %d Invalid sound index!", stroke_count);
                return 1;
            }
            bool result = IsSoundPlaying(sound[index]);
            if (result) {
                registres[0] = 1;
            } else {
                registres[0] = 0;
            }
        } else if (strcmp(command_name, "AUDIO_IS_SOUND_VALID") == 0 && audio_mod) {
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            char *endptr;
            int index = strtol(arg1, &endptr, 10);
            if (errno == ERANGE || endptr == arg1 || *endptr != '\0' ||
                index < 0 || index >= sound_counter) {
                fclose(pfile);
                printf("In line %d Invalid sound index!", stroke_count);
                return 1;
            }
            bool result = IsSoundValid(sound[index]);
            if (result) {
                registres[0] = 1;
            } else {
                registres[0] = 0;
            }
        } else if (strcmp(command_name, "AUDIO_IS_WAVE_VALID") == 0 && audio_mod) {
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            char *endptr;
            int index = strtol(arg1, &endptr, 10);
            if (errno == ERANGE || endptr == arg1 || *endptr != '\0' ||
                index < 0 || index >= counter) {
                fclose(pfile);
                printf("In line %d Invalid sound index!", stroke_count);
                return 1;
            }
            bool result = IsWaveValid(wave[index]);
            if (result) {
                registres[0] = 1;
            } else {
                registres[0] = 0;
            }
        } else if (strcmp(command_name, "AUDIO_SET_SOUND_VOLUME") == 0 && audio_mod) {
            if (strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            char *endptr;
            int index = strtol(arg1, &endptr, 10);
            if (errno == ERANGE || endptr == arg1 || *endptr != '\0' ||
                index < 0 || index >= sound_counter) {
                fclose(pfile);
                printf("In line %d Invalid sound index!", stroke_count);
                return 1;
            }
            char *endptr_t;
            float ind = strtof(arg2, &endptr_t);
            if (errno == ERANGE || endptr_t == arg2 || *endptr_t != '\0' || ind < 0.0f || ind > 1.0f || !
                isfinite(ind)) {
                fclose(pfile);
                printf("In line %d Invalid sound volume!", stroke_count);
                return 1;
            }
            SetSoundVolume(sound[index], ind);
        } else if (strcmp(command_name, "AUDIO_SET_SOUND_PITCH") == 0 && audio_mod) {
            if (strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            char *endptr;
            int index = strtol(arg1, &endptr, 10);
            if (errno == ERANGE || endptr == arg1 || *endptr != '\0' ||
                index < 0 || index >= sound_counter) {
                fclose(pfile);
                printf("In line %d Invalid sound index!", stroke_count);
                return 1;
            }
            char *endptr_t;
            float ind = strtof(arg2, &endptr_t);
            if (errno == ERANGE || endptr_t == arg2 || *endptr_t != '\0' ||
                ind < 0.0f || !isfinite(ind)) {
                fclose(pfile);
                printf("In line %d Invalid sound pitch!", stroke_count);
                return 1;
            }
            SetSoundPitch(sound[index], ind);
        } else if (strcmp(command_name, "AUDIO_SET_SOUND_PAN") == 0 && audio_mod) {
            if (strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            char *endptr;
            int index = strtol(arg1, &endptr, 10);
            if (errno == ERANGE || endptr == arg1 || *endptr != '\0' ||
                index < 0 || index >= sound_counter) {
                fclose(pfile);
                printf("In line %d Invalid sound index!", stroke_count);
                return 1;
            }
            char *endptr_t;
            float ind = strtof(arg2, &endptr_t);
            if (errno == ERANGE || endptr_t == arg2 || *endptr_t != '\0' ||
                ind < -1.0f || ind > 1.0f || !isfinite(ind)) {
                fclose(pfile);
                printf("In line %d Invalid sound pan!", stroke_count);
                return 1;
            }
            SetSoundPan(sound[index], ind);
        } else if (strcmp(command_name, "AUDIO_WAVE_CROP") == 0 && audio_mod) {
            if (strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            char *endptr;
            int index = strtol(arg1, &endptr, 10);
            if (errno == ERANGE || endptr == arg1 || *endptr != '\0' ||
                index < 0 || index >= counter) {
                fclose(pfile);
                printf("In line %d Invalid index!", stroke_count);
                return 1;
            }
            char *endptr_t;
            int ind = strtol(arg2, &endptr_t, 10);
            if (errno == ERANGE || endptr_t == arg2 || *endptr_t != '\0' || ind < 0 || ind > INT_MAX) {
                fclose(pfile);
                printf("In line %d Invalid index!", stroke_count);
                return 1;
            }
            char *ptr;
            int ind_t = strtol(arg3, &ptr, 10);
            if (errno == ERANGE || ptr == arg3 || *ptr != '\0' || ind_t <= ind || ind_t > INT_MAX) {
                fclose(pfile);
                printf("In line %d Invalid index!", stroke_count);
                return 1;
            }
            WaveCrop(&wave[index], ind, ind_t);
        } else if (strcmp(command_name, "AUDIO_WAVE_FORMAT") == 0 && audio_mod) {
            char *endptr;
            int index = strtol(arg1, &endptr, 10);
            if (errno == ERANGE || endptr == arg1 || *endptr != '\0' ||
                index < 0 || index >= counter) {
                fclose(pfile);
                printf("In line %d Invalid index!", stroke_count);
                return 1;
            }
            char *endptr_t;
            int ind = strtol(arg2, &endptr_t, 10);
            if (errno == ERANGE || endptr_t == arg2 || *endptr_t != '\0' || ind <= 0) {
                fclose(pfile);
                printf("In line %d Invalid index!", stroke_count);
                return 1;
            }
            char *ptr;
            int ind_t = strtol(arg3, &ptr, 10);
            if (errno == ERANGE || ptr == arg3 || *ptr != '\0' || ind_t <= 0) {
                fclose(pfile);
                printf("In line %d Invalid index!", stroke_count);
                return 1;
            }
            if (ind_t != 8 && ind_t != 16 && ind_t != 32) {
                fclose(pfile);
                printf("In line %d Invalid sample size!", stroke_count);
                return 1;
            }
            char *ptrt;
            int ind_t_t = strtol(arg4, &ptrt, 10);
            if (errno == ERANGE || ptrt == arg4 || *ptrt != '\0' || ind_t_t <= 0) {
                fclose(pfile);
                printf("In line %d Invalid index!", stroke_count);
                return 1;
            }
            WaveFormat(&wave[index], ind, ind_t, ind_t_t);
        }
#endif
        /*                      Module (ffi)                                           */ // FFI module uses Win API
#ifdef _WIN32
        else if (strcmp(command_name, "LOAD_FFI") == 0 && ffi_mod) { // Load dll
            if (!dll.is_free) {
                fclose(pfile);
                printf("In line %d Cant load dll!", stroke_count);
                return 1;
            }
            char final[1024] = "";
            snprintf(final, sizeof(final), "%s %s %s %s", arg1, arg2, arg3, arg4);
            dll.hModule = LoadLibraryA(final);
            if (dll.hModule == NULL) {
                fclose(pfile);
                printf("In line %d Cant load library!", stroke_count);
                return 1;
            }
            dll.is_free = false;
        } else if (strcmp(command_name, "CALL_FFI") == 0 && ffi_mod) { // Call function
            if (dll.is_free || dll.hModule == NULL) {
                fclose(pfile);
                printf("In line %d Library not found!", stroke_count);
                return 1;
            }
            ffi.address = GetProcAddress(dll.hModule, arg1);
            if (ffi.address == NULL) {
                fclose(pfile);
                printf("In line %d Function not found!", stroke_count);
                return 1;
            }
            if (strcmp(arg3, "") == 0) {
                ffi.arg_count = 0;
            } else if (strcmp(arg4, "") == 0 && strcmp(arg3, "") != 0) {
                ffi.arg_count = 1;
            } else if (strcmp(arg3, "") != 0 && strcmp(arg4, "") != 0) {
                ffi.arg_count = 2;
            }
            if (strcmp(arg2, "void") == 0) {
                ffi.returns_void = true;
            } else if (strcmp(arg2, "i64") == 0) {
                ffi.returns_void = false;
            } else {
                fclose(pfile);
                printf("In line %d Unknown data type!", stroke_count);
                return 1;
            }
            if (ffi.arg_count == 0 && ffi.returns_void) {
                FFI_VOID_0 function = (FFI_VOID_0) ffi.address;
                function();
            } else if (ffi.arg_count == 1 && ffi.returns_void) {
                FFI_VOID_1 function = (FFI_VOID_1) ffi.address;
                char *endptr;
                int64_t name = strtoll(arg3, &endptr, 10);
                if (endptr == arg3 || *endptr != '\0' || errno == ERANGE) {
                    fclose(pfile);
                    printf("In line %d Conversation failed!", stroke_count);
                    return 1;
                }
                function(name);
            } else if (ffi.arg_count == 2 && ffi.returns_void) {
                FFI_VOID_2 function = (FFI_VOID_2) ffi.address;
                char *endptr;
                int64_t name = strtoll(arg3, &endptr, 10);
                if (endptr == arg3 || *endptr != '\0' || errno == ERANGE) {
                    fclose(pfile);
                    printf("In line %d Conversation failed!", stroke_count);
                    return 1;
                }
                char *endptr_t;
                int64_t name_t = strtoll(arg4, &endptr_t, 10);
                if (endptr_t == arg4 || *endptr_t != '\0' || errno == ERANGE) {
                    fclose(pfile);
                    printf("In line %d Conversation failed!", stroke_count);
                    return 1;
                }
                function(name, name_t);
            } else if (ffi.arg_count == 0 && !ffi.returns_void) {
                FFI_0 function = (FFI_0) ffi.address;
                int64_t result = function();
                registres[0] = result;
            } else if (ffi.arg_count == 1 && !ffi.returns_void) {
                FFI_1 function = (FFI_1) ffi.address;
                char *endptr;
                int64_t name = strtoll(arg3, &endptr, 10);
                if (endptr == arg3 || *endptr != '\0' || errno == ERANGE) {
                    fclose(pfile);
                    printf("In line %d Conversation failed!", stroke_count);
                    return 1;
                }
                int64_t result = function(name);
                registres[0] = result;
            } else if (ffi.arg_count == 2 && !ffi.returns_void) {
                FFI_2 function = (FFI_2) ffi.address;
                char *endptr;
                int64_t name = strtoll(arg3, &endptr, 10);
                if (endptr == arg3 || *endptr != '\0' || errno == ERANGE) {
                    fclose(pfile);
                    printf("In line %d Conversation failed!", stroke_count);
                    return 1;
                }
                char *endptr_t;
                int64_t name_t = strtoll(arg4, &endptr_t, 10);
                if (endptr_t == arg4 || *endptr_t != '\0' || errno == ERANGE) {
                    fclose(pfile);
                    printf("In line %d Conversation failed!", stroke_count);
                    return 1;
                }
                int64_t result = function(name, name_t);
                registres[0] = result;
            }
        } else if (strcmp(command_name, "FREE_FFI") == 0 && ffi_mod) { // Free dll
            if (dll.is_free || dll.hModule == NULL) {
                fclose(pfile);
                printf("In line %d Library not found!", stroke_count);
                return 1;
            }
            FreeLibrary(dll.hModule);
            dll.hModule = NULL;
            dll.is_free = true;
        }
#endif
        /*                      Module (arithmetics operations)                        */ // Registers arithmetics operators

        else if (strcmp(command_name, "ADD") == 0) { // adding instuction
            if (strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (strcmp(arg1, "a") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    registres[0] += registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    registres[0] += registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    registres[0] += registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    registres[0] += registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    registres[0] += registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    registres[0] += put;
                }
            } else if (strcmp(arg1, "b") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    registres[1] += registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    registres[1] += registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    registres[1] += registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    registres[1] += registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    registres[1] += registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    registres[1] += put;
                }
            } else if (strcmp(arg1, "c") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    registres[2] += registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    registres[2] += registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    registres[2] += registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    registres[2] += registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    registres[2] += registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    registres[2] += put;
                }
            } else if (strcmp(arg1, "d") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    registres[3] += registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    registres[3] += registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    registres[3] += registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    registres[3] += registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    registres[3] += registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    registres[3] += put;
                }
            } else if (strcmp(arg1, "e") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    registres[4] += registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    registres[4] += registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    registres[4] += registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    registres[4] += registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    registres[4] += registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    registres[4] += put;
                }
            } else {
                fclose(pfile);
                printf("In line %d Register not found!", stroke_count);
                return 1;
            }
        } else if (strcmp(command_name, "MUL") == 0) { // Multiply instruction
            if (strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (strcmp(arg1, "a") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    registres[0] *= registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    registres[0] *= registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    registres[0] *= registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    registres[0] *= registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    registres[0] *= registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    registres[0] *= put;
                }
            } else if (strcmp(arg1, "b") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    registres[1] *= registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    registres[1] *= registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    registres[1] *= registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    registres[1] *= registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    registres[1] *= registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    registres[1] *= put;
                }
            } else if (strcmp(arg1, "c") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    registres[2] *= registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    registres[2] *= registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    registres[2] *= registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    registres[2] *= registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    registres[2] *= registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    registres[2] *= put;
                }
            } else if (strcmp(arg1, "d") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    registres[3] *= registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    registres[3] *= registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    registres[3] *= registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    registres[3] *= registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    registres[3] *= registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    registres[3] *= put;
                }
            } else if (strcmp(arg1, "e") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    registres[4] *= registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    registres[4] *= registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    registres[4] *= registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    registres[4] *= registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    registres[4] *= registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    registres[4] *= put;
                }
            } else {
                fclose(pfile);
                printf("In line %d Register not found!", stroke_count);
                return 1;
            }
        } else if (strcmp(command_name, "SUB") == 0) { // Sub instuction
            if (strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (strcmp(arg1, "a") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    registres[0] -= registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    registres[0] -= registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    registres[0] -= registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    registres[0] -= registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    registres[0] -= registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    registres[0] -= put;
                }
            } else if (strcmp(arg1, "b") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    registres[1] -= registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    registres[1] -= registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    registres[1] -= registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    registres[1] -= registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    registres[1] -= registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    registres[1] -= put;
                }
            } else if (strcmp(arg1, "c") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    registres[2] -= registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    registres[2] -= registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    registres[2] -= registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    registres[2] -= registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    registres[2] -= registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    registres[2] -= put;
                }
            } else if (strcmp(arg1, "d") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    registres[3] -= registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    registres[3] -= registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    registres[3] -= registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    registres[3] -= registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    registres[3] -= registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    registres[3] -= put;
                }
            } else if (strcmp(arg1, "e") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    registres[4] -= registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    registres[4] -= registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    registres[4] -= registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    registres[4] -= registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    registres[4] -= registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    registres[4] -= put;
                }
            } else {
                fclose(pfile);
                printf("In line %d Register not found!", stroke_count);
                return 1;
            }
        } else if (strcmp(command_name, "DIV") == 0) { // Division instruction
            if (strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (strcmp(arg1, "a") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    if (registres[0] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    registres[0] /= registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    if (registres[1] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[0] == INT64_MIN && registres[1] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[0] /= registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    if (registres[2] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[0] == INT64_MIN && registres[2] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[0] /= registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    if (registres[3] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[0] == INT64_MIN && registres[3] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[0] /= registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    if (registres[4] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[0] == INT64_MIN && registres[4] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[0] /= registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    if (put == 0) {
                        fclose(pfile);
                        printf("In line %d Division by zero!", stroke_count);
                        return 1;
                    }
                    if (registres[0] == INT64_MIN && put == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[0] /= put;
                }
            } else if (strcmp(arg1, "b") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    if (registres[0] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[1] == INT64_MIN && registres[0] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[1] /= registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    if (registres[1] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    registres[1] /= registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    if (registres[2] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[1] == INT64_MIN && registres[2] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[1] /= registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    if (registres[3] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[1] == INT64_MIN && registres[3] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[1] /= registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    if (registres[4] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[1] == INT64_MIN && registres[4] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[1] /= registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!\n", stroke_count);
                        return 1;
                    }
                    if (put == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[1] == INT64_MIN && put == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[1] /= put;
                }
            } else if (strcmp(arg1, "c") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    if (registres[0] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[2] == INT64_MIN && registres[0] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[2] /= registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    if (registres[1] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[2] == INT64_MIN && registres[1] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[2] /= registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    if (registres[2] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    registres[2] /= registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    if (registres[3] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[2] == INT64_MIN && registres[3] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[2] /= registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    if (registres[4] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[2] == INT64_MIN && registres[4] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[2] /= registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed", stroke_count);
                        return 1;
                    }
                    if (put == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[2] == INT64_MIN && put == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[2] /= put;
                }
            } else if (strcmp(arg1, "d") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    if (registres[0] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[3] == INT64_MIN && registres[0] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[3] /= registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    if (registres[1] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[3] == INT64_MIN && registres[1] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[3] /= registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    if (registres[2] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[3] == INT64_MIN && registres[2] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[3] /= registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    if (registres[3] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    registres[3] /= registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    if (registres[4] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[3] == INT64_MIN && registres[4] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[3] /= registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d conversation failed!", stroke_count);
                        return 1;
                    }
                    if (put == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[3] == INT64_MIN && put == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[3] /= put;
                }
            } else if (strcmp(arg1, "e") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    if (registres[0] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[4] == INT64_MIN && registres[0] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[4] /= registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    if (registres[1] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[4] == INT64_MIN && registres[1] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[4] /= registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    if (registres[2] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[4] == INT64_MIN && registres[2] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[4] /= registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    if (registres[3] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[4] == INT64_MIN && registres[3] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[4] /= registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    if (registres[4] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    registres[4] /= registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d conversation failed!", stroke_count);
                        return 1;
                    }
                    if (put == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[4] == INT64_MIN && put == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[4] /= put;
                }
            } else {
                fclose(pfile);
                printf("In line %d Register not found!", stroke_count);
                return 1;
            }
        } else if (strcmp(command_name, "MOD") == 0) { // Mod instuction
            if (strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (strcmp(arg1, "a") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    if (registres[0] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    registres[0] %= registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    if (registres[1] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[0] == INT64_MIN && registres[1] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[0] %= registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    if (registres[2] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[0] == INT64_MIN && registres[2] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[0] %= registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    if (registres[3] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[0] == INT64_MIN && registres[3] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[0] %= registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    if (registres[4] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[0] == INT64_MIN && registres[4] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[0] %= registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!", stroke_count);
                        return 1;
                    }
                    if (put == 0) {
                        fclose(pfile);
                        printf("In line %d Division by zero!", stroke_count);
                        return 1;
                    }
                    if (registres[0] == INT64_MIN && put == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[0] %= put;
                }
            } else if (strcmp(arg1, "b") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    if (registres[0] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[1] == INT64_MIN && registres[0] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[1] %= registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    if (registres[1] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    registres[1] %= registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    if (registres[2] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[1] == INT64_MIN && registres[2] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[1] %= registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    if (registres[3] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[1] == INT64_MIN && registres[3] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[1] %= registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    if (registres[4] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[1] == INT64_MIN && registres[4] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[1] %= registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed!\n", stroke_count);
                        return 1;
                    }
                    if (put == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[1] == INT64_MIN && put == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[1] %= put;
                }
            } else if (strcmp(arg1, "c") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    if (registres[0] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[2] == INT64_MIN && registres[0] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[2] %= registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    if (registres[1] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[2] == INT64_MIN && registres[1] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[2] %= registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    if (registres[2] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    registres[2] %= registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    if (registres[3] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[2] == INT64_MIN && registres[3] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[2] %= registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    if (registres[4] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[2] == INT64_MIN && registres[4] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[2] %= registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d Conversation failed", stroke_count);
                        return 1;
                    }
                    if (put == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[2] == INT64_MIN && put == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[2] %= put;
                }
            } else if (strcmp(arg1, "d") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    if (registres[0] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[3] == INT64_MIN && registres[0] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[3] %= registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    if (registres[1] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[3] == INT64_MIN && registres[1] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[3] %= registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    if (registres[2] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[3] == INT64_MIN && registres[2] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[3] %= registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    if (registres[3] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    registres[3] %= registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    if (registres[4] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[3] == INT64_MIN && registres[4] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[3] %= registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d conversation failed!", stroke_count);
                        return 1;
                    }
                    if (put == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[3] == INT64_MIN && put == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[3] %= put;
                }
            } else if (strcmp(arg1, "e") == 0) {
                if (strcmp(arg2, "a") == 0) {
                    if (registres[0] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[4] == INT64_MIN && registres[0] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[4] %= registres[0];
                } else if (strcmp(arg2, "b") == 0) {
                    if (registres[1] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[4] == INT64_MIN && registres[1] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[4] %= registres[1];
                } else if (strcmp(arg2, "c") == 0) {
                    if (registres[2] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[4] == INT64_MIN && registres[2] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[4] %= registres[2];
                } else if (strcmp(arg2, "d") == 0) {
                    if (registres[3] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[4] == INT64_MIN && registres[3] == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[4] %= registres[3];
                } else if (strcmp(arg2, "e") == 0) {
                    if (registres[4] == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    registres[4] %= registres[4];
                } else {
                    char *endptr;
                    int64_t put = strtoll(arg2, &endptr, 10);
                    if (endptr == arg2 || *endptr != '\0' || errno == ERANGE) {
                        fclose(pfile);
                        printf("In line %d conversation failed!", stroke_count);
                        return 1;
                    }
                    if (put == 0) {
                        fclose(pfile);
                        printf("In line %d division by zero!\n", stroke_count);
                        return 1;
                    }
                    if (registres[4] == INT64_MIN && put == -1) {
                        fclose(pfile);
                        printf("In line %d Undefined Behavior!", stroke_count);
                        return 1;
                    }
                    registres[4] %= put;
                }
            } else {
                fclose(pfile);
                printf("In line %d Register not found!", stroke_count);
                return 1;
            }
        } else if (strcmp(command_name, "NEG") == 0) { // Negative instruction
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (strcmp(arg1, "a") == 0) {
                registres[0] = -registres[0];
            } else if (strcmp(arg1, "b") == 0) {
                registres[1] = -registres[1];
            } else if (strcmp(arg1, "c") == 0) {
                registres[2] = -registres[2];
            } else if (strcmp(arg1, "d") == 0) {
                registres[3] = -registres[3];
            } else if (strcmp(arg1, "e") == 0) {
                registres[4] = -registres[4];
            } else {
                fclose(pfile);
                printf("In line %d Register not found\n", stroke_count);
                return 1;
            }
        } else if (strcmp(command_name, "INC") == 0) { // Increment instuction
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (strcmp(arg1, "a") == 0) {
                if (registres[0] == INT64_MAX) {
                    fclose(pfile);
                    printf("In line %d Undefined behavior!", stroke_count);
                    return 1;
                }
                registres[0] += 1;
            } else if (strcmp(arg1, "b") == 0) {
                if (registres[1] == INT64_MAX) {
                    fclose(pfile);
                    printf("In line %d Undefined behavior!", stroke_count);
                    return 1;
                }
                registres[1] += 1;
            } else if (strcmp(arg1, "c") == 0) {
                if (registres[2] == INT64_MAX) {
                    fclose(pfile);
                    printf("In line %d Undefined behavior!", stroke_count);
                    return 1;
                }
                registres[2] += 1;
            } else if (strcmp(arg1, "d") == 0) {
                if (registres[3] == INT64_MAX) {
                    fclose(pfile);
                    printf("In line %d Undefined behavior!", stroke_count);
                    return 1;
                }
                registres[3] += 1;
            } else if (strcmp(arg1, "e") == 0) {
                if (registres[4] == INT64_MAX) {
                    fclose(pfile);
                    printf("In line %d Undefined behavior!", stroke_count);
                    return 1;
                }
                registres[4] += 1;
            } else {
                fclose(pfile);
                printf("In line %d Register not found\n", stroke_count);
                return 1;
            }
        } else if (strcmp(command_name, "DEC") == 0) { // Decrement instruction
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (strcmp(arg1, "a") == 0) {
                if (registres[0] == INT64_MIN) {
                    fclose(pfile);
                    printf("In line %d Undefined behavior!", stroke_count);
                    return 1;
                }
                registres[0] -= 1;
            } else if (strcmp(arg1, "b") == 0) {
                if (registres[1] == INT64_MIN) {
                    fclose(pfile);
                    printf("In line %d Undefined behavior!", stroke_count);
                    return 1;
                }
                registres[1] -= 1;
            } else if (strcmp(arg1, "c") == 0) {
                if (registres[2] == INT64_MIN) {
                    fclose(pfile);
                    printf("In line %d Undefined behavior!", stroke_count);
                    return 1;
                }
                registres[2] -= 1;
            } else if (strcmp(arg1, "d") == 0) {
                if (registres[3] == INT64_MIN) {
                    fclose(pfile);
                    printf("In line %d Undefined behavior!", stroke_count);
                    return 1;
                }
                registres[3] -= 1;
            } else if (strcmp(arg1, "e") == 0) {
                if (registres[4] == INT64_MIN) {
                    fclose(pfile);
                    printf("In line %d Undefined behavior!", stroke_count);
                    return 1;
                }
                registres[4] -= 1;
            } else {
                fclose(pfile);
                printf("In line %d Register not found\n", stroke_count);
                return 1;
            }
        }

        /*           Module (I/O)           */ // Module Input and Output

        else if (strcmp(command_name, "IN") == 0) { // Input number function
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            int64_t number = 0;
            int result = scanf("%" SCNd64, &number);
            if (result == EOF || result == 0) {
                fclose(pfile);
                printf("In line %d scanf failure!", stroke_count);
                return 1;
            }
            if (strcmp(arg1, "a") == 0) {
                registres[0] = number;
            } else if (strcmp(arg1, "b") == 0) {
                registres[1] = number;
            } else if (strcmp(arg1, "c") == 0) {
                registres[2] = number;
            } else if (strcmp(arg1, "d") == 0) {
                registres[3] = number;
            } else if (strcmp(arg1, "e") == 0) {
                registres[4] = number;
            } else {
                fclose(pfile);
                printf("In line %d Register not found\n", stroke_count);
                return 1;
            }
        } else if (strcmp(command_name, "PR") == 0) { // Print number
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (strcmp(arg1, "a") == 0) {
                int64_t put = (long long) registres[0];
                printf("%" PRId64 "\n", put);
            } else if (strcmp(arg1, "b") == 0) {
                int64_t put = (long long) registres[1];
                printf("%" PRId64 "\n", put);
            } else if (strcmp(arg1, "c") == 0) {
                int64_t put = (long long) registres[2];
                printf("%" PRId64 "\n", put);
            } else if (strcmp(arg1, "d") == 0) {
                int64_t put = (long long) registres[3];
                printf("%" PRId64 "\n", put);
            } else if (strcmp(arg1, "e") == 0) {
                int64_t put = (long long) registres[4];
                printf("%" PRId64 "\n", put);
            } else if (strcmp(arg1, "ZS") == 0) {
                int8_t put = (int8_t) code_if;
                printf("%d\n", (int8_t) put);
            } else {
                char *endptr;
                int64_t put = (long long) strtoll(arg1, &endptr, 10);
                if (errno == ERANGE || endptr == arg1 || *endptr != '\0' || put > INT64_MAX || put < INT64_MIN) {
                    fclose(pfile);
                    printf("In line %d Unknown number!", stroke_count);
                    return 1;
                }
                printf("%" PRId64 "\n", put);
            }
        } else if (strcmp(command_name, "PRINTSTR") == 0) { // Print string
            char final[10000];
            snprintf(final, sizeof(final), "%s %s %s %s", arg1, arg2, arg3, arg4);
            printf("%s", final);
        }

        /*         Module (Modules)         */ // module modules

        else if (strcmp(command_name, "MODULE") == 0) { // Enables module
            if (strcmp(arg2, "") != 0 || strcmp(arg3, "") != 0 || strcmp(arg4, "") != 0) {
                fclose(pfile);
                printf("In line %d Unknown arguments!", stroke_count);
                return 1;
            }
            if (strcmp(arg1, "audio") == 0) {
#ifndef _NO_AUDIO
                audio_mod = true;
#else
                fclose(pfile);
                printf("In line %d Audio module is not available in this build!\\n", stroke_count);
                return 1;
#endif
            } else if (!ffi_mod && strcmp(arg1, "ffi") == 0) {
                ffi_mod = true;
            } else {
                fclose(pfile);
                printf("In line %d Unknown module!\n", stroke_count);
                return 1;
            }
        }

        /*             Unknown instructions       */

        else {
            fclose(pfile);
            printf("In line %d Unknown instruction %s!", stroke_count, command_name);
            return 1;
        }

        /*                Clearing buffers          */

        arg1[0] = '\0';
        arg2[0] = '\0';
        arg3[0] = '\0';
        command_name[0] = '\0';
        command[0] = '\0';
        arg4[0] = '\0';
        garbage[0] = '\0';
    }
#ifdef _WIN32 // Free library if it ins't free
    if (!dll.is_free && dll.hModule != NULL) {
        FreeLibrary(dll.hModule);
        dll.hModule = NULL;
        dll.is_free = true;
    }
#endif
    fclose(pfile);
    pfile = NULL;
    return 0;
}
