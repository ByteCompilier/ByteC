#include <stdio.h>

void parser(char *array,char *command_name, char *arg1, char *arg2, char *arg3, char *arg4) {
    sscanf(array, "%49s %49s %49s %49s %49s", command_name, arg1, arg2, arg3, arg4);
}
