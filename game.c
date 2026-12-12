#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pokemon.h"

// Manhattan distance between two cells 
int calculateDistance(Position a, Position b)
{
    int dx = a.x - b.x;
    int dy = a.y - b.y;
    if (dx < 0) {
        dx = -dx;
    }
    if (dy < 0) {
        dy = -dy;
    }
    return dx + dy;
}

// Prints the board and the current Pokemon of each player 
void printBoard(Player *Player1, Player *Player2)
{
    Pokemon p1 = Player1->Pokemons[Player1->currentIndex];
    Pokemon p2 = Player2->Pokemons[Player2->currentIndex];

    printf("\n    ");
    for (int x = 0; x < BOARD_SIZE; x++) {
        printf("%d ", x);
    }
    printf("\n");

    for (int y = 0; y < BOARD_SIZE; y++) {
        printf(" %d  ", y);
        for (int x = 0; x < BOARD_SIZE; x++) {
            if (Player1->position.x == x && Player1->position.y == y) {
                printf("1 ");
            } else if (Player2->position.x == x && Player2->position.y == y) {
                printf("2 ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }

    printf("\n1: %-12s HP %d/%d  (%d,%d)\n", p1.name, p1.currentHP, p1.maxHP,
           Player1->position.x, Player1->position.y);
    printf("2: %-12s HP %d/%d  (%d,%d)\n", p2.name, p2.currentHP, p2.maxHP,
           Player2->position.x, Player2->position.y);
    printf("Distance: %d\n\n", calculateDistance(Player1->position, Player2->position));

    
}
    // Throws away the rest of the line the user typed 
void clearInput(void)
{
    int c;
    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}

// Reads a number between min and max, asks again until the input is valid 
int readNumber(int min, int max)
{
    int value;
    int result;

    while (1) {
        result = scanf("%d", &value);
        if (result == EOF) {
            printf("\nInput ended.\n");
            exit(1);
        }
        clearInput();
        if (result == 1 && value >= min && value <= max) {
            return value;
        }
        printf("Invalid input. Please enter a number between %d and %d: ", min, max);
    }
}
