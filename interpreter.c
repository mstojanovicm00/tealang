//
// Created by mihajlo-stojanovic on 20.11.25..
//

#include "interpreter.h"

#include <stdio.h>
#include <string.h>

func funcs[5];
state s;

static void pour_water(int power) {
    s.water += power;
}

static void add_tea(int power) {
    s.tea += power;
}

static void stir(int power) {
    s.flavor += power;
}

static void wait(int power) {
    s.heat += power;
}

static void serve(int power) {
    printf("Tea: %d\nWater: %d\nHeat: %d\nFlavor: %d\n\n", s.tea, s.water, s.heat, s.flavor);
}

static void init_all() {
    s.water = s.tea = s.flavor = s.heat = 0;

    strcpy(funcs[0].lexeme, "pour.water");
    strcpy(funcs[1].lexeme, "add.tea");
    strcpy(funcs[2].lexeme, "stir");
    strcpy(funcs[3].lexeme, "wait");
    strcpy(funcs[4].lexeme, "serve");

    funcs[0].command = pour_water;
    funcs[1].command = add_tea;
    funcs[2].command = stir;
    funcs[3].command = wait;
    funcs[4].command = serve;
}

static func getfunc(char *lexeme) {
    for (int i = 0; i < 5; ++i) {
        if (strcmp(funcs[i].lexeme, lexeme) == 0)
            return funcs[i];
    }
    printf("Could not find %s\n", lexeme);
}

state interpret(syntax_tree *root) {
    init_all();

    for (int i = 0; i < root->numchildren; ++i) {
        func f = getfunc(root->children[i]->value.tok.value.lexeme);
        int power = root->children[i]->children[0]->value.tok.value.power;
        f.command(power);
    }
}