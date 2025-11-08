//
// Created by mihajlo-stojanovic on 6.11.25..
//

#ifndef TEALANG_LEXER_H
#define TEALANG_LEXER_H

typedef enum {
    WORD,
    DOT,
    EXCLAMATION,
    NEWLINE,
    END
} token_type;

typedef union {
    char lexeme[100];
    int power;
} token_value;

typedef struct {
    token_type type;
    token_value value;
    int line;
    int pos;
} token;

typedef struct token_stream {
    token tok;
    struct token_stream *next;
} token_stream;

typedef struct {
    token_stream *first;
    token_stream *last;
} token_list;

token_list *lex(char *input);
token_list *clear_lexing(token_list *tokens);
void print_lexemes(token_list *tokens);

#endif //TEALANG_LEXER_H
