//
// Created by mihajlo-stojanovic on 20.11.25..
//

#ifndef TEALANG_INTERPRETER_H
#define TEALANG_INTERPRETER_H

#include "parser.h"

typedef struct {
    int tea;
    int water;
    int flavor;
    int heat;
} state;

typedef struct {
    char lexeme[100];
    void (*command)(int);
} func;

state interpret(syntax_tree *root);

#endif //TEALANG_INTERPRETER_H
