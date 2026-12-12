#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "pokemon.h"

void initializeTypes(Type Types[])
{
    FILE *fp = fopen("types.txt", "r");
    if (fp == NULL) 
    {
        printf("Error: types.txt could not be opened.\n");
        exit(1);
    } 
    for(int i = 0 ;i < TYPE_COUNT; i++)
    {
        // first line of a block name of the attacking type 
        fscanf(fp,"%29s",Types[i].name);

        // defending type and multiplier
        for (int  j = 0; j < TYPE_COUNT; j++){
            strcpy(Types[i].effects[j].atkName, Types[i].name);
            fscanf(fp,"%29s %f",Types[i].effects[j].defName,&Types[i].effects[j].multiplier);
        }
        // last effect: against "None", multiplier is always 1 
        strcpy(Types[i].effects[TYPE_COUNT].atkName,Types[i].name);
        strcpy(Types[i].effects[TYPE_COUNT].defName,"None");
        Types[i].effects[TYPE_COUNT].multiplier = 1.0f;
    }
    fclose(fp);

}
 // Returns the index of the type with the given name or -1 if not found 
int findTypeIndex(Type Types[], char name[])
{
    for(int i = 0; i < TYPE_COUNT; i++)
    {
        if(strcmp(Types[i].name, name) == 0){
            return i;
        }
    }
    return -1;
}
Move *initializeMoves(Type Types[], int *moveCount)
{
    char name [NAME_LEN], typeName[NAME_LEN], category[NAME_LEN];
    float power;
    // first pass: count the lines 

    FILE *fp = fopen("moves.txt","r");
    if(fp == NULL )
    {
        printf("Error: moves.txt could not be opened.\n");
        exit(1);    
    }
    *moveCount = 0;
    while (fscanf(fp, "%29s %29s %29s %f", name, typeName, category, &power) == 4) {
        (*moveCount)++;
    }
    fclose(fp);

    // allocate exactly moveCount elements 
    Move *Moves = malloc(*moveCount * sizeof(Move));
    if (Moves == NULL) {
        printf("Error: memory allocation failed for Moves.\n");
        exit(1);
    }

    // second pass: read the values 
    fp = fopen("moves.txt", "r");
    if (fp == NULL) {
        printf("Error: moves.txt could not be opened.\n");
        free(Moves);
        exit(1);
    }
    for (int i = 0; i < *moveCount; i++) {
        fscanf(fp, "%29s %29s %29s %f", Moves[i].name, typeName, category, &Moves[i].power);

        int t = findTypeIndex(Types, typeName);
        if (t == -1) {
            printf("Error: unknown type %s in moves.txt\n", typeName);
            fclose(fp);
            free(Moves);
            exit(1);
        }
        Moves[i].type = Types[t];

        if (strcmp(category, "Physical") == 0) {
            Moves[i].category = PHYSICAL;
            Moves[i].range = 2;
        } else {
            Moves[i].category = SPECIAL;
            Moves[i].range = 4;
        }
    }
    fclose(fp);

    return Moves;
}
     Pokemon *initializePokemons(Type Types[], Move Moves[], int moveCount, int *pokemonCount)
{
    char name[NAME_LEN], type1[NAME_LEN], type2[NAME_LEN];
    int hp, atk, def, spAtk, spDef, speed;

    //"None" type for Pokemons that have no secondary type 
    Type none;
    strcpy(none.name, "None");
    for (int j = 0; j < EFFECT_COUNT; j++) {
        strcpy(none.effects[j].atkName, "None");
        if (j < TYPE_COUNT) {
            strcpy(none.effects[j].defName, Types[j].name);
        } else {
            strcpy(none.effects[j].defName, "None");
        }
        none.effects[j].multiplier = 1.0f;
    }

    // first pass: count the lines 
    FILE *fp = fopen("pokemon.txt", "r");
    if (fp == NULL) {
        printf("Error: pokemon.txt could not be opened.\n");
        exit(1);
    }
    *pokemonCount = 0;
    while (fscanf(fp, "%29s %29s %29s %d %d %d %d %d %d", name, type1, type2,
                  &hp, &atk, &def, &spAtk, &spDef, &speed) == 9) {
        (*pokemonCount)++;
    }
    fclose(fp);

    // allocate exactly pokemonCount elements 
    Pokemon *Pokemons = malloc(*pokemonCount * sizeof(Pokemon));
    if (Pokemons == NULL) {
        printf("Error: memory allocation failed for Pokemons.\n");
        exit(1);
    }

    // second pass: read the values 
    fp = fopen("pokemon.txt", "r");
    if (fp == NULL) {
        printf("Error: pokemon.txt could not be opened.\n");
        free(Pokemons);
        exit(1);
    }
    for (int i = 0; i < *pokemonCount; i++) {
        fscanf(fp, "%29s %29s %29s %d %d %d %d %d %d", Pokemons[i].name, type1, type2,
               &Pokemons[i].maxHP, &Pokemons[i].attack, &Pokemons[i].defense,
               &Pokemons[i].spAtk, &Pokemons[i].spDef, &Pokemons[i].speed);
        Pokemons[i].currentHP = Pokemons[i].maxHP;

        /* first type */
        int t1 = findTypeIndex(Types, type1);
        if (t1 == -1) {
            printf("Error: unknown type %s in pokemon.txt\n", type1);
            fclose(fp);
            free(Pokemons);
            exit(1);
        }
        Pokemons[i].types[0] = Types[t1];

        // second type: "-" means no secondary type 
        if (strcmp(type2, "-") == 0) {
            Pokemons[i].types[1] = none;
        } else {
            int t2 = findTypeIndex(Types, type2);
            if (t2 == -1) {
                printf("Error: unknown type %s in pokemon.txt\n", type2);
                fclose(fp);
                free(Pokemons);
                exit(1);
            }
            Pokemons[i].types[1] = Types[t2];
        }

        // four random and unique moves 
        for (int m = 0; m < MOVE_COUNT_PER_POKEMON; m++) {
            int index;
            int duplicate;
            do {
                index = rand() % moveCount;
                duplicate = 0;
                for (int k = 0; k < m; k++) {
                    if (strcmp(Pokemons[i].moves[k].name, Moves[index].name) == 0) {
                        duplicate = 1;
                    }
                }
            } while (duplicate);
            Pokemons[i].moves[m] = Moves[index];
        }
    }
    fclose(fp);

    return Pokemons;
}
// Gives a player six random and unique Pokemons and places it on the board 
void initializePlayer(Player *player, char name[], Pokemon Pokemons[], int pokemonCount, int x, int y)
{
    strcpy(player->name, name);

    for (int i = 0; i < TEAM_SIZE; i++) {
        int index;
        int duplicate;
        do {
            index = rand() % pokemonCount;
            duplicate = 0;
            for (int k = 0; k < i; k++) {
                if (strcmp(player->Pokemons[k].name, Pokemons[index].name) == 0) {
                    duplicate = 1;
                }
            }
        } while (duplicate);
        player->Pokemons[i] = Pokemons[index];
    }

    player->currentIndex = 0;
    player->position.x = x;
    player->position.y = y;
}

void initialize(Type Types[], Move **Moves, int *moveCount, Pokemon **Pokemons,
                int *pokemonCount, Player *Player1, Player *Player2)
{
    srand(time(NULL));

    initializeTypes(Types);
    *Moves = initializeMoves(Types, moveCount);
    *Pokemons = initializePokemons(Types, *Moves, *moveCount, pokemonCount);

    initializePlayer(Player1, "Player1", *Pokemons, *pokemonCount, 0, 4);
    initializePlayer(Player2, "Player2", *Pokemons, *pokemonCount, 9, 4);
}
/* Releases the arrays allocated in initializeMoves and initializePokemons */
void freeMemory(Move *Moves, Pokemon *Pokemons)
{
    free(Moves);
    free(Pokemons);
}