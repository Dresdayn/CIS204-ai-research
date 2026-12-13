#ifndef SPELLEFFECTS_H
#define SPELLEFFECTS_H
typedef struct{
    int id;
    char name[40];
    char school[20];
    float baseCost;
    int hasMagnitude;
} SpellEffect;

extern SpellEffect effects[];
extern const int effectCount;

#endif