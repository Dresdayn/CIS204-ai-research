#ifndef HELPERS_H
#define HELPERS_H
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
    char spellName[20];
    char spellType;
    char spellSchool;
    char spellEffect[40];
    int minMagnitude;
    int maxMagnitude;
    int area;
    int duration;
    int cost;
    int chance;
} CustomSpell;

int getInt(const char *prompt);
void CreateCharacter(Character *character, FILE *characterFile);
void CreateSpell(CustomSpell **spells, Character character);
int CalculateCost(CustomSpell spell);
int CalculateChance(Character character, CustomSpell spell);
void saveSpellbook(char *filename, CustomSpell **spells, int *spellcount);
void loadSpellbook(char *filename, CustomSpell **spells, int *spellCount);
int FindSpell(CustomSpell *spells, int spellCount, char *name);
int FindEffect(char *name);
int growSpellbook(CustomSpell **spells, int *capacity);

#endif
