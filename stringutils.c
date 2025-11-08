//
// Created by mihajlo-stojanovic on 6.11.25..
//

#include "stringutils.h"

#include <string.h>
#include <ctype.h>

char *trim(char* s) {
    while (*s++ == ' ');
    --s;
    char* end = s + strlen(s) - 1;
    while (*end == ' ')
        *end-- = 0;
    return s;
}

int count_white_start(char *s) {
    int whitespaces = 0;
    int space, tab;
    do {
        space = count_char_start(s + whitespaces, ' ');
        tab = count_char_start(s + whitespaces, '\t');
        whitespaces += space + tab;
    } while (space + tab > 0);
    return whitespaces;
}

int count_white_finish(char *s) {
    /*int whitespaces = 0;
    int space, tab;
    do {
        space = count_char_finish(s, ' ');
        tab = count_char_finish(s, '\t');
        whitespaces += space + tab;
        if (space)
            *strchr(s, ' ') = 0;
        else
            *strchr(s, '\t') = 0;
    } while (space + tab > 0);
    return whitespaces;*/
    int len = strlen(s);
    int res = 0;
    while (len > 0 && isspace((unsigned char) s[len - 1])) {
        s[len--] = 0;
        ++res;
    }
    return res;
}

int count_char_start(char *s, char c) {
    int res = 0;
    while (*s++ == c)
        ++res;
    return res;
}

int count_char_finish(char *s, char c) {
    char* end = s + strlen(s) - 1;
    int res = 0;
    while (*end-- == c)
        ++res;
    return res;
}
