cmake_minimum_required(VERSION 3.23)
project(tealang C)

set(CMAKE_C_STANDARD 99)

add_executable(tealang main.c lexer.c lexer.h stringutils.c stringutils.h parser.c parser.h messaging.c messaging.h library.c library.h interpreter.c interpreter.h)
