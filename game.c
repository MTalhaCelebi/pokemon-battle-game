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
}/* Number of Pokemons of the player whose currentHP is greater than 0 */
int countAvailable(Player *player)
{
    int count = 0;
    for (int i = 0; i < TEAM_SIZE; i++) {
        if (player->Pokemons[i].currentHP > 0) {
            count++;
        }
    }
    return count;
}

/* Shows the main menu and returns ATTACK, CHANGE or MOVE */
int askAction(Player *player)
{
    int action;

    printf("%s (%s), choose your action:\n", player->name,
           player->Pokemons[player->currentIndex].name);
    printf("1 - Attack\n2 - Change Pokemon\n3 - Move\n");
    printf("Your choice: ");

    while (1) {
        action = readNumber(1, 3);
        if (action == CHANGE && countAvailable(player) < 2) {
            printf("No other Pokemon is available. Please choose again: ");
        } else {
            return action;
        }
    }
}

/* Lists the moves of the current Pokemon and returns the selected index (0-3) */
int askMove(Player *player)
{
    Pokemon p = player->Pokemons[player->currentIndex];

    printf("%s, choose a move for %s:\n", player->name, p.name);
    for (int i = 0; i < MOVE_COUNT_PER_POKEMON; i++) {
        printf("%d - %s (range %d)\n", i + 1, p.moves[i].name, p.moves[i].range);
    }
    printf("Please select a move: ");
    return readNumber(1, MOVE_COUNT_PER_POKEMON) - 1;
}

/* Lists the available Pokemons and returns the selected index (0-5) */
int askSwitch(Player *player)
{
    int choice;

    printf("%s, available Pokemons:\n", player->name);
    for (int i = 0; i < TEAM_SIZE; i++) {
        if (player->Pokemons[i].currentHP > 0 && i != player->currentIndex) {
            printf("%d - %s (HP %d/%d)\n", i + 1, player->Pokemons[i].name,
                   player->Pokemons[i].currentHP, player->Pokemons[i].maxHP);
        }
    }
    printf("Please select a Pokemon to switch: ");

    while (1) {
        choice = readNumber(1, TEAM_SIZE) - 1;
        if (player->Pokemons[choice].currentHP > 0 && choice != player->currentIndex) {
            return choice;
        }
        printf("This Pokemon cannot be selected. Please choose again: ");
    }
}

/* Asks for a target cell until a valid one is entered */
Position askTarget(Player *player, Player *opponent)
{
    Position target;
    int result;
    int distance;

    while (1) {
        printf("%s, please enter target x and y: ", player->name);
        result = scanf("%d %d", &target.x, &target.y);
        if (result == EOF) {
            printf("\nInput ended.\n");
            exit(1);
        }
        clearInput();

        if (result != 2) {
            printf("Invalid input. Please enter two numbers.\n");
        } else if (target.x < 0 || target.x >= BOARD_SIZE ||
                   target.y < 0 || target.y >= BOARD_SIZE) {
            printf("The target cell is outside the board.\n");
        } else if (target.x == opponent->position.x && target.y == opponent->position.y) {
            printf("The target cell is occupied by the opponent.\n");
        } else {
            distance = calculateDistance(player->position, target);
            if (distance < 1 || distance > 3) {
                printf("The distance must be between 1 and 3 (it is %d).\n", distance);
            } else {
                return target;
            }
        }
    }
}
