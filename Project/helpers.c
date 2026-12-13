#include "helpers.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


int getInt(const char *prompt)
{
    int value;
    int ch;

    printf("%s", prompt);

    while (scanf("%d", &value) != 1)
    {
        printf("Invalid input. Please enter a number.\n");

        while ((ch = getchar()) != '\n' && ch != EOF);

        printf("%s", prompt);
    }

    while ((ch = getchar()) != '\n' && ch != EOF);

    return value;
}

void CreateCharacter(Character *character, FILE *characterFile){
    character->intelligence = getInt("Enter intelligence: ");
    character->willpower = getInt("Enter willpower: ");
    character->personality = getInt("Enter personality: ");
    character->luck = getInt("Enter luck: ");
    character->alteration = getInt("Enter alteration: ");
    character->conjuration = getInt("Enter conjuration: ");
    character->destruction = getInt("Enter destruction: ");
    character->illusion = getInt("Enter illusion: ");
    character->mysticism = getInt("Enter mysticism: ");
    character->restoration = getInt("Enter restoration: ");
    fprintf(characterFile, "%d %d %d %d %d %d %d %d %d %d", 
            character->intelligence,
            character->willpower,
            character->personality,
            character->luck,
            character->alteration,
            character->conjuration,
            character->destruction,
            character->illusion,
            character->mysticism,
            character->restoration 
    );
}
void CreateSpell(CustomSpell **spells, Character character){
    
}
//WRITTEN WITHOUT AI
int CalculateCost(CustomSpell spell)
{
    int effectIndex = FindEffect(spell.spellEffect);
    if(effectIndex == -99){
        printf("Spell Effect does not exist. Check spelling and try again.\n");
        return -99;
    }
    //Some spell effects have no magnitude. This statement prevents spells with no magnitude from costing 0 magicka by instead assigning avgMagnitude to 1.0
    float avgMagnitude = effects[effectIndex].hasMagnitude ? (spell.minMagnitude + spell.maxMagnitude) / 2.0 : 1.0;
    float baseCost = effects[effectIndex].baseCost;
    float spellCost = ((2 * avgMagnitude * (spell.duration + 1) * baseCost / 40.0) + (spell.area * baseCost / 40.0));

    //applies multiplier to spell cost if the spell type is on target
    if(spell.spellType == 't'){
        spellCost *= 1.5;
    }
    //rounds down the result of the formula into a whole int
    return (int)spellCost;
}

int CalculateChance(int skill, int luck, int willpower, CustomSpell spell)
{
    float chance = (float)(skill * 2.0 + willpower / 5.0 + luck / 10.0 - spell.cost);
    
    //Simplifies results that have greater than 100% chance to cast and less than 0% chance to cast
    if(chance < 0){
        chance = 0;
    } else if(chance > 100){
        chance = 100;
    }

    //rounds down to whole number
    return (int)chance;
}

void setSpellName(CustomSpell *spell, char *name)
{
    if (spell == NULL || name == NULL)
    {
        return;
    }

    strncpy(spell->spellName, name, sizeof(spell->spellName) - 1);
    spell->spellName[sizeof(spell->spellName) - 1] = '\0';
}

void setSpellEffect(CustomSpell *spell, char *effect)
{
    if (spell == NULL || effect == NULL)
    {
        return;
    }

    strncpy(spell->spellEffect, effect, sizeof(spell->spellEffect) - 1);
    spell->spellEffect[sizeof(spell->spellEffect) - 1] = '\0';
}

void setSpellType(CustomSpell *spell, char type)
{
    if (spell == NULL)
    {
        return;
    }

    spell->spellType = type;
}

void saveSpellbook(char *filename, CustomSpell **spells, int *spellcount)
{
    FILE *file;
    int i;

    if (filename == NULL || spells == NULL || *spells == NULL)
    {
        return;
    }

    file = fopen(filename, "w");
    if (file == NULL)
    {
        return;
    }

    for (i = 0; i < *spellcount; i++)
    {
        fprintf(file, "%s|%s|%c|%c|%d|%d|%d|%d|%d|%d\n",
                (*spells)[i].spellName,
                (*spells)[i].spellEffect,
                (*spells)[i].spellType,
                (*spells)[i].spellSchool,
                (*spells)[i].minMagnitude,
                (*spells)[i].maxMagnitude,
                (*spells)[i].area,
                (*spells)[i].duration,
                (*spells)[i].cost,
                (*spells)[i].chance);
    }

    fclose(file);
}

void loadSpellbook(char *filename, CustomSpell **spells, int *spellCount)
{
    FILE *file;
    char line[256];
    int capacity;
    int count;

    if (filename == NULL || spells == NULL || spellCount == NULL)
    {
        return;
    }

    file = fopen(filename, "r");
    if (file == NULL)
    {
        *spellCount = 0;
        *spells = NULL;
        return;
    }

    capacity = 0;
    count = 0;
    if (!growSpellbook(spells, &capacity))
    {
        fclose(file);
        *spellCount = 0;
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        CustomSpell spell;
        char *name = spell.spellName;
        char *effect = spell.spellEffect;
        char type;
        char school;
        int parsed;

        memset(&spell, 0, sizeof(spell));
        parsed = sscanf(line, "%19[^|]|%39[^|]|%c|%c|%d|%d|%d|%d|%d|%d",
                        name,
                        effect,
                        &type,
                        &school,
                        &spell.minMagnitude,
                        &spell.maxMagnitude,
                        &spell.area,
                        &spell.duration,
                        &spell.cost,
                        &spell.chance);

        if (parsed != 10)
        {
            continue;
        }

        spell.spellType = type;
        spell.spellSchool = school;

        if (count == capacity)
        {
            if (!growSpellbook(spells, &capacity))
            {
                free(*spells);
                *spells = NULL;
                *spellCount = 0;
                fclose(file);
                return;
            }
        }

        (*spells)[count] = spell;
        count++;
    }

    fclose(file);
    *spellCount = count;
}

int growSpellbook(CustomSpell **spells, int *capacity)
{
    CustomSpell *temp;
    int newCapacity;

    if (spells == NULL || capacity == NULL)
    {
        printf("Realloc failed: invalid spellbook arguments.\n");
        return 0;
    }

    if (*capacity == 0)
    {
        newCapacity = 4;
    }
    else
    {
        newCapacity = *capacity * 2;
    }

    temp = realloc(*spells, newCapacity * sizeof(CustomSpell));
    if (temp == NULL)
    {
        printf("Realloc failed: unable to grow spellbook.\n");
        return 0;
    }

    *spells = temp;
    *capacity = newCapacity;
    printf("Realloc succeeded: spellbook capacity is now %d.\n", newCapacity);
    return 1;
}

//WRITTEN WITHOUT AI
int FindSpell(CustomSpell *spells, int spellCount, char *name)
{
    if(spells == NULL || name == NULL){
        return -99;
    }
    for(int i = 0; i < spellCount; i++){
        if (strcmp(spells[i].spellName, name) == 0){
            return i;
        }
    }
    return -99;
}

//WRITTEN WITHOUT AI
int FindEffect(char *name){
    if(name == NULL){
        return -99;
    }
    for(int i = 0; i < effectCount; i++){
        if (strcmp(effects[i].name, name) == 0){
            return i;
        }
    }
    return -99;
}
