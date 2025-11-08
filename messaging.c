//
// Created by mihajlo-stojanovic on 7.11.25..
//

#include "messaging.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_RESET   "\x1b[0m"

int running = 1;

static message generate(phase comp_phase, char content[], int line, int pos, strictness strict,
                        FILE *f, char color[]) {
    message m;
    m.comp_phase = comp_phase;
    strcpy(m.content, content);
    m.loc[0] = line;
    m.loc[1] = pos;
    m.strict = strict;
    m.f = f;
    strcpy(m.color, color);
    return m;
}

message error(phase comp_phase, char content[], int line, int pos) {
    message m = generate(comp_phase, content, line, pos, ERROR, stderr, ANSI_COLOR_RED);
    running = 0;
    return m;
}

message warning(phase comp_phase, char content[], int line, int pos) {
    return generate(comp_phase, content, line, pos, WARNING, stderr, ANSI_COLOR_YELLOW);
}

message information(phase comp_phase, char content[], int line, int pos) {
    return generate(comp_phase, content, line, pos, INFORMATION, stdout, ANSI_COLOR_BLUE);
}

void print(message m) {
    printf("%s%s at line %d column %d" ANSI_COLOR_RESET "\n", m.color, m.content, m.loc[0], m.loc[1]);
}

void exit_if_needed(void *clear(void*), void* param) {
    if (running == 0) {
        clear(param);
        exit(1);
    }
}