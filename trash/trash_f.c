token_list *lex(char *input) {
    token_list *tokens = init();
    int line = 1;
    for (char *t = strtok(input, "\n"); t; t = strtok(NULL, "\n"), ++line) {
        t = trim(t);
        int len = strlen(t);
        if (len == 0)
            continue;
        int dots = count_char_finish(t, '.');
        *(t + strlen(t) - dots) = 0;
        int excl = count_char_finish(t, '!');
        if (excl < 2)
            *(t + strlen(t) - excl) = 0;
        else
            fprintf(2, "Lexical error\n");
        if (dots > 0 && excl > 0 && count_char_finish(t, '.') > 0 && count_char_finish(t, '!'))
            fprintf(2, "Lexical error\n");
        token_value value;
        strcpy(value.lexeme, t);
        tokens = add_token(tokens, WORD, value, line, 1);
        if (dots > 0) {
            token_value value;
            value.power = dots;
            tokens = add_token(tokens, DOT, value, line, 1 + strlen(t));
        }
        if (excl > 0) {
            token_value value;
            strcpy(value.lexeme, "(show.val)");
            tokens = add_token(tokens, EXCLAMATION, value, line, 1 + strlen(t));
        }
        token_value value_new;
        strcpy(value_new.lexeme, "(newline)");
        tokens = add_token(tokens, NEWLINE, value_new, line, 1 + strlen(t) + dots + excl);
    }
    token_value value;
    strcpy(value.lexeme, "(end.of.file)");
    tokens = add_token(tokens, END, value, line, 1);
    return tokens;
}