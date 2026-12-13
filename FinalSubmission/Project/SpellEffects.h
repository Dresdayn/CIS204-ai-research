//Timothy Helmrich
//Final project

#ifndef SPELLEFFECTS_H
#define SPELLEFFECTS_H
typedef struct{
    int id;
    char name[40];
    char school[20];
    float baseCost;
    int hasMagnitude; //Some spells don't have a magnitude, such as teleportation spells or summon spells. This flag makes it so the SelectEffect function doesn't ask the user for magnitude while inputting values
} SpellEffect;

extern SpellEffect effects[];
extern const int effectCount;

#endif