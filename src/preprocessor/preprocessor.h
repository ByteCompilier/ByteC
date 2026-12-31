//Copyright (c) 2027 ByteCompilier
//SPDX-License-Identifier: MIT

#ifndef BYTEC_PREPROCESSOR_H
#define BYTEC_PREPROCESSOR_H
typedef struct {
    char *name;
    char *value;
}Macro;
int preprocess_file(char *input);

#endif