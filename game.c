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
}/* Adds text to the summary only if it fits */
void addToSummary(char summary[], char text[])
{
    if (strlen(summary) + strlen(text) < SUMMARY_LEN) {
        strcat(summary, text);
    }
}

/* Moves the player unless the opponent already stands on the target cell */
void moveTo(Player *player, Player *opponent, Position target, char summary[])
{
    char text[100];
    char *name = player->Pokemons[player->currentIndex].name;

    if (target.x == opponent->position.x && target.y == opponent->position.y) {
        printf("%s could not move, (%d,%d) is occupied.\n", name, target.x, target.y);
        sprintf(text, "%s could not move. ", name);
    } else {
        player->position = target;
        printf("%s moved to (%d,%d).\n", name, target.x, target.y);
        sprintf(text, "%s moved to (%d,%d). ", name, target.x, target.y);
    }
    addToSummary(summary, text);
}

/* Multiplier of an attacking type against a defending type */
float findMultiplier(Type attackType, Type defendType)
{
    for (int i = 0; i < EFFECT_COUNT; i++) {
        if (strcmp(attackType.effects[i].defName, defendType.name) == 0) {
            return attackType.effects[i].multiplier;
        }
    }
    return 1.0f;
}

/* damage = power * attack / defense * typeEffect1 * typeEffect2 * STAB */
int calculateDamage(Pokemon attacker, Pokemon defender, Move move)
{
    float atk;
    float def;
    float stab = 1.0f;

    if (move.category == PHYSICAL) {
        atk = attacker.attack;
        def = defender.defense;
    } else {
        atk = attacker.spAtk;
        def = defender.spDef;
    }

    float effect1 = findMultiplier(move.type, defender.types[0]);
    float effect2 = findMultiplier(move.type, defender.types[1]);

    if (strcmp(move.type.name, attacker.types[0].name) == 0 ||
        strcmp(move.type.name, attacker.types[1].name) == 0) {
        stab = 1.5f;
    }

    return (int)(move.power * atk / def * effect1 * effect2 * stab);
}

/* After a faint, the next Pokemon with HP greater than 0 becomes the current one */
void nextAvailablePokemon(Player *player)
{
    for (int i = 0; i < TEAM_SIZE; i++) {
        if (player->Pokemons[i].currentHP > 0) {
            player->currentIndex = i;
            printf("%s sends out %s!\n", player->name, player->Pokemons[i].name);
            return;
        }
    }
}

/* One attack. Returns 1 if the defender's Pokemon fainted, otherwise 0 */
int attack(Player *attacker, Player *defender, int moveIndex, char summary[])
{
    char text[100];
    Pokemon a = attacker->Pokemons[attacker->currentIndex];
    Move move = a.moves[moveIndex];
    int d = defender->currentIndex;
    int distance = calculateDistance(attacker->position, defender->position);

    if (distance > move.range) {
        printf("%s is out of range! (distance %d, range %d)\n", move.name, distance, move.range);
        sprintf(text, "%s missed (out of range). ", move.name);
        addToSummary(summary, text);
        return 0;
    }

    int damage = calculateDamage(a, defender->Pokemons[d], move);
    defender->Pokemons[d].currentHP -= damage;
    printf("%s used %s (%d damage)\n", a.name, move.name, damage);
    sprintf(text, "%s used %s (%d damage). ", a.name, move.name, damage);
    addToSummary(summary, text);

    if (defender->Pokemons[d].currentHP <= 0) {
        defender->Pokemons[d].currentHP = 0;
        printf("%s fainted!\n", defender->Pokemons[d].name);
        sprintf(text, "%s fainted. ", defender->Pokemons[d].name);
        addToSummary(summary, text);
        nextAvailablePokemon(defender);
        return 1;
    }
    return 0;
}

/* Attacks of a round. The faster Pokemon attacks first (Player1 if speeds are equal) */
void applyDamage(Player *Player1, Player *Player2, int action1, int move1,
                 int action2, int move2, char summary[])
{
    int speed1 = Player1->Pokemons[Player1->currentIndex].speed;
    int speed2 = Player2->Pokemons[Player2->currentIndex].speed;
    int fainted = 0;

    if (speed1 >= speed2) {
        if (action1 == ATTACK) {
            fainted = attack(Player1, Player2, move1, summary);
        }
        if (action2 == ATTACK && fainted == 0) {
            attack(Player2, Player1, move2, summary);
        }
    } else {
        if (action2 == ATTACK) {
            fainted = attack(Player2, Player1, move2, summary);
        }
        if (action1 == ATTACK && fainted == 0) {
            attack(Player1, Player2, move1, summary);
        }
    }
}/* One round: take the inputs, then apply switches, moves and attacks */
void playRound(Player *Player1, Player *Player2, RoundLog *log, int roundNumber)
{
    int action1, action2;
    int move1 = 0, move2 = 0;
    int switch1 = 0, switch2 = 0;
    Position target1 = Player1->position;
    Position target2 = Player2->position;
    char text[100];

    log->roundNumber = roundNumber;
    log->summary[0] = '\0';

    printf("\n========== ROUND %d ==========\n", roundNumber);
    printBoard(Player1, Player2);

    /* main menu for both players */
    action1 = askAction(Player1);
    action2 = askAction(Player2);

    /* following questions */
    if (action1 == ATTACK) {
        move1 = askMove(Player1);
    } else if (action1 == CHANGE) {
        switch1 = askSwitch(Player1);
    } else {
        target1 = askTarget(Player1, Player2);
    }

    if (action2 == ATTACK) {
        move2 = askMove(Player2);
    } else if (action2 == CHANGE) {
        switch2 = askSwitch(Player2);
    } else {
        target2 = askTarget(Player2, Player1);
    }

    printf("\n");

    /* 1. switches */
    if (action1 == CHANGE) {
        Player1->currentIndex = switch1;
        printf("Player1 switched to %s.\n", Player1->Pokemons[switch1].name);
        sprintf(text, "Player1 switched to %s. ", Player1->Pokemons[switch1].name);
        addToSummary(log->summary, text);
    }
    if (action2 == CHANGE) {
        Player2->currentIndex = switch2;
        printf("Player2 switched to %s.\n", Player2->Pokemons[switch2].name);
        sprintf(text, "Player2 switched to %s. ", Player2->Pokemons[switch2].name);
        addToSummary(log->summary, text);
    }

    /* 2. moves, faster Pokemon first */
    int speed1 = Player1->Pokemons[Player1->currentIndex].speed;
    int speed2 = Player2->Pokemons[Player2->currentIndex].speed;
    if (speed1 >= speed2) {
        if (action1 == MOVE) {
            moveTo(Player1, Player2, target1, log->summary);
        }
        if (action2 == MOVE) {
            moveTo(Player2, Player1, target2, log->summary);
        }
    } else {
        if (action2 == MOVE) {
            moveTo(Player2, Player1, target2, log->summary);
        }
        if (action1 == MOVE) {
            moveTo(Player1, Player2, target1, log->summary);
        }
    }

    /* 3. attacks */
    applyDamage(Player1, Player2, action1, move1, action2, move2, log->summary);
}
/* Plays rounds until one player has no Pokemon left, then prints the history */
void game(Player *Player1, Player *Player2)
{
    RoundLog *history = NULL;
    RoundLog *temp;
    int roundCount = 0;

    while (countAvailable(Player1) > 0 && countAvailable(Player2) > 0) {
        /* make the history one element larger */
        temp = realloc(history, (roundCount + 1) * sizeof(RoundLog));
        if (temp == NULL) {
            printf("Error: memory allocation failed for battle history.\n");
            free(history);
            exit(1);
        }
        history = temp;

        playRound(Player1, Player2, &history[roundCount], roundCount + 1);
        roundCount++;
    }

    printf("\n========== GAME OVER ==========\n");
    if (countAvailable(Player1) > 0) {
        printf("Winner: %s\n", Player1->name);
    } else {
        printf("Winner: %s\n", Player2->name);
    }

    printf("\n---------- BATTLE HISTORY ----------\n");
    for (int i = 0; i < roundCount; i++) {
        printf("Round %d: %s\n", history[i].roundNumber, history[i].summary);
    }

    free(history);
}
