//
// Created by mihajlo-stojanovic on 7.11.25..
//

#ifndef TEALANG_MESSAGING_H
#define TEALANG_MESSAGING_H

#include <stdio.h>

typedef enum {
    LEXICAL = 1,
    SYNTAX = 2,
    SEMANTIC = 3
} phase;

typedef enum {
    ERROR,
    WARNING,
    INFORMATION
} strictness;

typedef struct {
    phase comp_phase;
    char content[100];
    int loc[2];
    strictness strict;
    FILE *f;
    char color[10];
} message;

message error(phase comp_phase, char content[], int line, int pos);
message warning(phase comp_phase, char content[], int line, int pos);
message information(phase comp_phase, char content[], int line, int pos);

void print(message m);

void exit_if_needed(void *clear(void*), void* param);

#endif //TEALANG_MESSAGING_H
