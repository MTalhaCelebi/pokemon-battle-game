#include <stdio.h>
#include <stdlib.h>
#include "pokemon.h"

int main(void)
{
    Type Types[TYPE_COUNT];
    Move *Moves;
    int moveCount;
    Pokemon *Pokemons;
    int pokemonCount;
    Player Player1;
    Player Player2;

    initialize(Types, &Moves, &moveCount, &Pokemons, &pokemonCount, &Player1, &Player2);

    /* TEST: remove before commit */
    for (int i = 0; i < TEAM_SIZE; i++) {
        printf("%s - %s\n", Player1.Pokemons[i].name, Player2.Pokemons[i].name);
    }

    free(Pokemons);
    free(Moves); // will be moved to freeMemory later 
    return 0;
}