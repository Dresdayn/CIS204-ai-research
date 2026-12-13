//Timothy Helmrich
//Final Project

#ifndef HELPERS_H
#define HELPERS_H
//These defines make reading certain functions easier
#define ALTERATION 1
#define CONJURATION 2
#define DESTRUCTION 3
#define ILLUSION 4
#define MYSTICISM 5
#define RESTORATION 6
#include <stdio.h>
#include "SpellEffects.h"

typedef struct {
    int intelligence;
    int willpower;
    int personality;
    int luck;

    int alteration;
    int conjuration;
    int destruction;
    int illusion;
    int mysticism;
    int restoration;
} Character;

typedef struct {
    char name[20];
    int isTarget;
    int school;

    SpellEffect effect; //Since spell effects contain many relevant values on their own, I thought it best to create a compound struct here

    int minMagnitude;
    int maxMagnitude;
    int area;
    int duration;
    int cost;
    int chance;
} CustomSpell;

void readLine(char *buffer, int size);
int getInt(const char *prompt);
void CreateCharacter(Character *character, FILE *characterFile);
SpellEffect SelectEffect(int school);
void CreateSpell(CustomSpell **spells, int *spellCount, int *capacity, Character character);
int CalculateCost(CustomSpell spell);
int CalculateChance(Character character, CustomSpell spell);
void saveSpellbook(char *filename, CustomSpell **spells, int *spellcount);
void loadSpellbook(char *filename, CustomSpell **spells, int *spellCount);
int FindSpell(CustomSpell *spells, int spellCount, char *name);
int FindEffect(char *name);
int growSpellbook(CustomSpell **spells, int *capacity);

#endif
