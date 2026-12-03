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

    initializeTypes(Types);
    Moves = initializeMoves(Types, &moveCount);
    Pokemons = initializePokemons(Types, Moves, moveCount, &pokemonCount);
    free(Pokemons);
    free(Moves); /* will be moved to freeMemory later */
    return 0;
}