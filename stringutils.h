//
// Created by mihajlo-stojanovic on 6.11.25..
//

#ifndef TEALANG_STRINGUTILS_H
#define TEALANG_STRINGUTILS_H

char *trim(char* s);

int count_white_start(char *s);
int count_white_finish(char *s);

int count_char_start(char *s, char c);
int count_char_finish(char *s, char c);

#endif //TEALANG_STRINGUTILS_H
