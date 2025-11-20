#include <stdio.h>

#include "lexer.h"
#include "parser.h"
#include "library.h"
#include "interpreter.h"

int main() {
    char input[] = "pour.water...\n"
                   "add.tea..\n"
                   "stir.......\n"
                   "wait.\n"
                   "serve!";

    /// Lexing
    token_list *tokens = lex(input);
    print_lexemes(tokens);

    printf("\n");

    /// Parsing
    syntax_tree *tree = parse(tokens);
    print_tree(tree);

    printf("\n");

    /// Semantics
    message m = analyse(tree);
    if (m.loc[0] >= 0) {
        print(m);
        return 0;
    }

    printf("\n");

    /// Interpreting
    interpret(tree);

    /// Clearing memory
    clear_lexing(tokens);
    clear_tree(tree);
    return 0;
}
