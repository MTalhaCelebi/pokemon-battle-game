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
    game(&Player1, &Player2);

    freeMemory(Moves, Pokemons);
    return 0;
}