//Copyright (c) 2027 ByteCompilier
//SPDX-License-Identifier: MIT

#include <stdio.h>

int parser(char *array,char *command_name, char *arg1, char *arg2, char *arg3, char *arg4, char *garbage) {
    garbage[0] = '\0';
    int result = sscanf(array, "%49s %49s %49s %49s %49s %999[^\n]", command_name, arg1, arg2, arg3, arg4, garbage);
    return result;
}
