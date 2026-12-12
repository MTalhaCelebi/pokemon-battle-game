#ifndef POKEMON_H
#define POKEMON_H

#define NAME_LEN 30
#define TYPE_COUNT 18
#define EFFECT_COUNT 19
#define MOVE_COUNT_PER_POKEMON 4
#define TEAM_SIZE 6
#define BOARD_SIZE 10 
#define SUMMARY_LEN 200
#define ATTACK 1
#define CHANGE 2
#define MOVE 3

//damage multiplier of an attecker type against a deffender type//

typedef struct {
    char atkName[NAME_LEN];
    char defName[NAME_LEN];
    float multiplier;
} TypeEffect;

// A type and its effects against all other types (18 + None) 
//18 + none because some pokemons have 1 type such as charmander(only fire) his multplier will be 1(none)
typedef struct {
    char name[NAME_LEN];
    TypeEffect effects[EFFECT_COUNT];
} Type;
//Category of a move (physical or special )
typedef enum {
    PHYSICAL,
    SPECIAL
} Category;
// a move that pokemon can use 
typedef struct {
   char name[NAME_LEN];
   Type type;
   Category category;
   float power; 
   int range;
}Move;
// a square in the board x = column, y = row
typedef struct 
{
   int x;
   int y;
}Position;

// A Pokemon with its stats, types and moves 
typedef struct  
{
    char name [NAME_LEN];
    Type types[2];
    int maxHP;
    int currentHP;
    int attack;
    int defense;
    int spAtk;
    int spDef;
    int speed;
    Move moves[MOVE_COUNT_PER_POKEMON];
}Pokemon;
// player with six pokemon team 
typedef struct
{
    char name[NAME_LEN];
    Pokemon Pokemons[TEAM_SIZE];
    int currentIndex;
    Position position;
}Player;
// short record of one round
typedef struct
{
    int roundNumber;
    char summary[SUMMARY_LEN];
} RoundLog;

//Function prototypes
void initializeTypes(Type Types[]);
int findTypeIndex(Type Types[], char name[]);
Move *initializeMoves(Type Types[], int *moveCount);
Pokemon *initializePokemons(Type Types[], Move Moves[], int moveCount, int *pokemonCount);
void initializePlayer(Player *player, char name[], Pokemon Pokemons[], int pokemonCount, int x, int y);
void initialize(Type Types[], Move **Moves, int *moveCount, Pokemon **Pokemons,
                int *pokemonCount, Player *Player1, Player *Player2);
int calculateDistance(Position a, Position b);
void printBoard(Player *Player1, Player *Player2);
void clearInput(void);
int readNumber(int min, int max);
int countAvailable(Player *player);
int askAction(Player *player);
int askMove(Player *player);
int askSwitch(Player *player);
Position askTarget(Player *player, Player *opponent);
void addToSummary(char summary[], char text[]);
void moveTo(Player *player, Player *opponent, Position target, char summary[]);
float findMultiplier(Type attackType, Type defendType);
int calculateDamage(Pokemon attacker, Pokemon defender, Move move);
void nextAvailablePokemon(Player *player);
int attack(Player *attacker, Player *defender, int moveIndex, char summary[]);
void applyDamage(Player *Player1, Player *Player2, int action1, int move1,
                 int action2, int move2, char summary[]);
void playRound(Player *Player1, Player *Player2, RoundLog *log, int roundNumber);
void game(Player *Player1, Player *Player2);
void freeMemory(Move *Moves, Pokemon *Pokemons);
#endif

