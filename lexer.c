//
// Created by mihajlo-stojanovic on 6.11.25..
//

#include "lexer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "stringutils.h"
#include "messaging.h"

static token_list *first(token_list *list, token tok) {
    token_stream *stream = (token_stream*) malloc(sizeof(token_stream));
    stream->tok = tok;
    stream->next = NULL;
    list->first = list->last = stream;
}

static token_list *init() {
    token_list *list = (token_list*) malloc(sizeof(token_list));
    list->first = NULL;
    list->last = NULL;
    return list;
}

static token_list *add_token(token_list *list, token_type type, token_value value, int line, int pos) {
    token tok;
    tok.type = type;
    tok.value = value;
    tok.line = line;
    tok.pos = pos;
    if (list->first == NULL && list->last == NULL)
        list = first(list, tok);
    else {
        list->last->next = (token_stream*) malloc(sizeof(token_stream));
        list->last = list->last->next;
        list->last->tok = tok;
        list->last->next = NULL;
    }
    return list;
}

static void clear_stream_from(token_stream *stream) {
    if (stream) {
        clear_stream_from(stream->next);
        free(stream);
    }
}

static void check_lexeme(char *lexeme, int line, int pos) {
    if (!isalpha(lexeme[0]))
        print(error(LEXICAL,
                    "Lexeme must begin with a letter",
                    line, pos));
    for (int i = 1; i < strlen(lexeme); ++i) {
        if (!isalpha(lexeme[i]) && lexeme[i] != '.')
            print(error(LEXICAL,
                        "Lexeme may contain only letters and dots",
                        line, pos + i));
    }
}

token_list *lex(char *input) {
    strcat(input, "\n#####");
    token_list *tokens = init();
    int line = 1;
    char* line_start = input;
    char* line_finish = strchr(input, '\n');
    while (*line_start) {
        if (strncmp(line_start, "#####", 5) == 0)
            break;
        if (line_start == line_finish) {
            ++line_start;
            line_finish = strchr(line_start, '\n');
            ++line;
            continue;
        }
        int whitestart = count_white_start(line_start);
        line_start += whitestart;
        *line_finish = 0;
        int whiteend = count_white_finish(line_start);
        char* nowhite = line_finish - whiteend;
        *nowhite = 0;
        int dots = count_char_finish(line_start, '.');
        *(line_start + strlen(line_start) - dots) = 0;
        int excl = count_char_finish(line_start, '!');
        if (excl < 2)
            *(line_start + strlen(line_start) - excl) = 0;
        else
            print(error(LEXICAL,
                        "No more than 2 signs ! at once!",
                        line, whitestart + strlen(line_start) - excl + 2));
        if (count_char_finish(line_start, '.'))
            ++dots;
        token_value value;
        check_lexeme(line_start, line, whitestart + 1);
        strcpy(value.lexeme, line_start);
        tokens = add_token(tokens, WORD, value, line, 1 + whitestart);
        if (dots > 0) {
            token_value value;
            value.power = dots;
            tokens = add_token(tokens, DOT, value, line,
                               1 + strlen(line_start) + whitestart);
        }
        if (excl > 0) {
            token_value value;
            strcpy(value.lexeme, "(show.val)");
            tokens = add_token(tokens, EXCLAMATION, value, line,
                               1 + strlen(line_start) + whitestart);
        }
        token_value value_new;
        strcpy(value_new.lexeme, "(newline)");
        tokens = add_token(tokens, NEWLINE, value_new, line,
                           1 + strlen(line_start) + whitestart + dots + excl);
        line_start = line_finish + 1;
        line_finish = strchr(line_start, '\n');
        ++line;
    }
    token_value value;
    strcpy(value.lexeme, "(end.of.file)");
    tokens = add_token(tokens, END, value, line, 1);
    exit_if_needed(clear_lexing, tokens);
    return tokens;
}

token_list *clear_lexing(token_list *tokens) {
    clear_stream_from(tokens->first);
    free(tokens);
    return NULL;
}

void print_lexemes(token_list *tokens) {
    for (token_stream* ts = tokens->first; ts; ts = ts->next) {
        token t = ts->tok;
        switch (t.type) {
            case WORD:
                printf("WORD \t%s \t[%d:%d]\n", t.value.lexeme, t.line, t.pos);
                break;
            case DOT:
                printf("DOTS \t%d \t\t[%d:%d]\n", t.value.power, t.line, t.pos);
                break;
            case EXCLAMATION:
                printf("EXCL \t%s \t[%d:%d]\n", t.value.lexeme, t.line, t.pos);
                break;
            case NEWLINE:
                printf("NEWL \t%s \t[%d:%d]\n", t.value.lexeme, t.line + 1, 0);
                break;
            case END:
                printf("EOF \t%s \t[%d:%d]\n", t.value.lexeme, t.line + 1, -1);
                break;
        }
    }
}