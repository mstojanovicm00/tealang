//
// Created by mihajlo-stojanovic on 7.11.25..
//

#include "parser.h"

#include <stdio.h>
#include <stdlib.h>

#include "messaging.h"

static syntax_tree *init() {
    syntax_tree *root = (syntax_tree*) malloc(sizeof(syntax_tree));
    root->value.atype = PROGRAM;
    root->numchildren = 0;
    root->children = NULL;
    return root;
}

static syntax_tree *add(syntax_tree *root, token tok) {
    if (root->children == NULL) {
        ++root->numchildren;
        root->children = (syntax_tree**) calloc(1, sizeof(syntax_tree*));
        root->children[0] = (syntax_tree*) malloc(sizeof(syntax_tree));
        root->children[0]->value.tok = tok;
        root->children[0]->numchildren = 0;
        root->children[0]->children = NULL;
        return root;
    }
    int idx = root->numchildren++;
    root->children = (syntax_tree**) realloc(root->children, root->numchildren * sizeof(syntax_tree));
    root->children[idx] = (syntax_tree*) malloc(sizeof(syntax_tree));
    root->children[idx]->value.tok = tok;
    root->children[idx]->numchildren = 0;
    root->children[idx]->children = NULL;
    return root;
}

static syntax_tree *get_last_added(syntax_tree *root) {
    return root->children[root->numchildren - 1];
}

syntax_tree *parse(token_list *lexemes) {
    syntax_tree *root = init();
    syntax_tree *token = NULL;
    for (token_stream *i = lexemes->first; i; i = i->next) {
        switch (i->tok.type) {
            case WORD:
                if (token)
                    print(error(SYNTAX,
                                "Two words within a line",
                                i->tok.line, i->tok.pos));
                root = add(root, i->tok);
                token = get_last_added(root);
                break;
            case DOT:
            case EXCLAMATION:
                if (token->value.atype == PROGRAM)
                    print(error(SYNTAX,
                                "Beginning of a line with a signal",
                                i->tok.line, i->tok.pos));
                if (token->numchildren > 0)
                    print(error(SYNTAX,
                                "Line with more than one signal",
                                i->tok.line, i->tok.pos));
                token = add(token, i->tok);
                break;
            case NEWLINE:
                token = NULL;
                break;
        }
    }
    exit_if_needed(clear_tree, root);
    return root;
}

void print_tree(syntax_tree *tree) {
    static int tabs = 0;
    if (tree) {
        for (int i = 0; i < tabs; ++i)
            putchar('\t');
        if (tree->value.atype == PROGRAM)
            printf("PROGRAM\n");
        else {
            switch (tree->value.tok.type) {
                case WORD:
                    printf("WORD %s\n", tree->value.tok.value.lexeme);
                    break;
                case DOT:
                    printf("DOT %d\n", tree->value.tok.value.power);
                    break;
                case EXCLAMATION:
                    printf("EXCLAMATION\n");
            }
        }
        ++tabs;
        for (int i = 0; i < tree->numchildren; ++i)
            print_tree(tree->children[i]);
        --tabs;
    }
}

syntax_tree *clear_tree(syntax_tree *tree) {
    if (tree) {
        for (int i = 0; i < tree->numchildren; ++i)
            clear_tree(tree->children[i]);
        free(tree->children);
        free(tree);
    }
    return NULL;
}