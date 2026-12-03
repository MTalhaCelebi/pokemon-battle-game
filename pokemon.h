#ifndef POKEMON_H
#define POKEMON_H

#define NAME_LEN 30
#define TYPE_COUNT 18
#define EFFECT_COUNT 19
#define MOVE_COUNT_PER_POKEMON 4
#define TEAM_SIZE 6
#define BOARD_SIZE 10 
#define SUMMARY_LEN 200

//damage multiplier of an attecker type against a deffender type//

typedef struct {
    char atkName[NAME_LEN];
    char defName[NAME_LEN];
    float multiplier;
} TypeEffect;

// A type and its effects against all other types (18 + None) 
//18 + none because some pokemons have 1 effects such as charmander(only fire) his multplier will be 1(none)
typedef struct {
    char atkName[NAME_LEN];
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


#endif

