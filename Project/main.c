#include "helpers.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void readLine(char *buffer, int size)
{
    fgets(buffer, size, stdin);

    if (strchr(buffer, '\n') != NULL)
    {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

int main(void)
{
    //This program shall take a user's custom spell, and calculate the cost to cast in magicka, and the chance to cast based on player's skills and attributes
    //When the program starts, a main menu appears, with options:
        //1. Load spellbook
        //2. Create new spellbook
        //3. Create new spell
        //4. Search for spell
        //5. Save and exit
    //Then it will ask for the user's choice, and a case-switch statement will handle the user's choice
    //When user selects 5 for exit, the program will save to the file that is currently loaded
    //Free array and exit program

    //WRITTEN WITHOUT AI
    int choice = 0;
    //creates new dyanamic spellbook array
    int capacity = 5;
    CustomSpell *spells = malloc(capacity * sizeof(CustomSpell));
    int spellCount = 0;
    if (spells == NULL){
        printf("Memory allocation failed.\n");
        return 1;
    }

    //Character variables to be used throughout program (Stats)
    Character character;

    //Read from user input character stats and save them into a file
    while (choice != 3 && choice != 4){
        printf("\n================== Character Stat Menu ==================\n");
        printf("1. Load existing character\n");
        printf("2. Create new character\n");
        printf("3. Continue to Spellmaker\n");
        printf("4. Quit program\n");
        printf("========================================================\n");

        choice = getInt("Enter choice 1 - 4: ");
        

        switch (choice){
            case 1:{
                char filename[20];
                printf("Provide the name of the character file to be loaded: ");
                if(fgets(filename, 19, stdin) != NULL){
                    filename[strcspn(filename, "\n")] = '\0';
                }
                FILE *characterFile = fopen(filename, "r");
                if (characterFile == NULL){
                    printf("Error opening file.\n");
                    return 1;
                }
                fscanf(characterFile, "%d %d %d %d %d %d %d %d %d %d", 
                        &character.intelligence,
                        &character.willpower,
                        &character.personality,
                        &character.luck,

                        &character.alteration,
                        &character.conjuration,
                        &character.destruction,
                        &character.illusion,
                        &character.mysticism,
                        &character.restoration 
                );
                fclose(characterFile);
                printf("\nCharacter: %s loaded.", filename);
                break;
            }
            case 2:{
                char filename[20];
                printf("Provide the name of the character file to be created: ");
                if(fgets(filename, 19, stdin) != NULL){
                    filename[strcspn(filename, "\n")] = '\0';
                }
                FILE *characterFile = fopen(filename, "w");
                if (characterFile == NULL){
                    printf("Error opening file.\n");
                    return 1;
                }
                CreateCharacter (&character, characterFile);
                fclose(characterFile);
                printf("\nCharacter file, %s successfully created\n", filename);
                break;
            }
            case 3:
                printf("Continuing to spellmaker\n");
                break;
            case 4:
                printf("Quitting program...\n");
                return 0;
        }       
    }
    choice = 0;
    while(choice != 5){
        printf("\n=============== Morrowind Spellmaker ===================\n");
        printf("To begin, enter a choice from the options below\n");
        printf("1. Load spellbook\n");
        printf("2. Create new spellbook\n");
        printf("3. Create new spell\n");
        printf("4. Search for a spell\n");
        printf("5. Save and exit\n");
        printf("========================================================\n");
        
        choice = getInt("Enter choice 1 - 5: ");

        switch (choice) {
            case 1:{
                char filename[20];
                printf("Load spellbook selected\n");
                printf("Enter the name of the spellbook file: ");
                if(fgets(filename, 19, stdin) != NULL){
                    filename[strcspn(filename, "\n")] = '\0';
                    loadSpellbook(filename, &spells, &spellCount);
                }
                break;
            }
            case 2:{
                char filename[20];
                printf("Create new spellbook selected\n");
                printf("Enter the name of the new spellbook file: ");
                if(fgets(filename, 19, stdin) != NULL){
                    filename[strcspn(filename, "\n")] = '\0';
                    saveSpellbook(filename, &spells, &spellCount);

                }
                break;
            }
            case 3:
                printf("Create new spell selected\n");
                break;
            case 4:
                printf("Spell search selected\n");
                break;
            case 5:
                printf("Saving and exiting...\n");
                break;
            default:
                printf("Invalid input. Please enter a number 1 - 5\n");
                break;
        }
    }
    free(spells);
    return 0;
}
