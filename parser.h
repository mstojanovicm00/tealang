//
// Created by mihajlo-stojanovic on 7.11.25..
//

#ifndef TEALANG_PARSER_H
#define TEALANG_PARSER_H

#include "lexer.h"

typedef enum {
    PROGRAM = 0xFFFFFFFF
} abstract_type;

typedef struct syntax_tree {
    union {
        token tok;
        abstract_type atype;
    } value;
    int numchildren;
    struct syntax_tree **children;
} syntax_tree;

syntax_tree *parse(token_list *lexemes);
void print_tree(syntax_tree *tree);
syntax_tree *clear_tree(syntax_tree *tree);

#endif //TEALANG_PARSER_H
