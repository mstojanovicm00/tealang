//
// Created by mihajlo-stojanovic on 20.11.25..
//

#include "library.h"

#include <string.h>

char *functions[] = {
        "pour.water",
        "add.tea",
        "stir",
        "wait",
        "serve"
};

char signals[] = {'.', '.', '.', '.', '!'};

static int contain_function(char *function) {
    for (int i = 0; i < 5; ++i) {
        if (strcmp(functions[i], function) == 0)
            return i;
    }
    return -1;
}

char signal_for_type(token_type type) {
    if (type == DOT)
        return '.';
    if (type == EXCLAMATION)
        return '!';
    return 0;
}

message analyse(syntax_tree *root) {
    if (root->value.atype != PROGRAM) {
        token tok = root->value.tok;
        if (tok.type == WORD) {
            int index = contain_function(tok.value.lexeme);
            if (index == -1)
                return error(SEMANTIC, "The function is not supported",
                             tok.line, tok.pos);
            else
                printf("The function %s is clearly supported\n", tok.value.lexeme);
            if (root->numchildren > 0) {
                char signal = signals[index];
                token t = root->children[0]->value.tok;
                token_type type = t.type;
                if (signal != signal_for_type(type))
                    return error(SEMANTIC, "The function is not of the given type",
                                 t.line, t.pos);
                else
                    printf("The type of the function %s is %c\n",
                           tok.value.lexeme, signal);
            } else
                printf("There are no children of a token %s at line %d pos %d\n",
                       tok.value.lexeme, tok.line, tok.pos);
        }
    }
    for (int i = 0; i < root->numchildren; ++i) {
        message m = analyse(root->children[i]);
        if (m.loc[0] >= 0)
            return m;
    }
    return information(SEMANTIC, "Everything's alright", -1, -1);
}
