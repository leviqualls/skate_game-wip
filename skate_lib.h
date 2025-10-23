#ifindef SKATE_LIB
#define SKATE_LIB

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define OLLIE 1
#define POPSHUV 2
#define KICKFLIP 3
#define HEELFLIP 4
#define REGULAR 1
#define FAKIE 2
#define SWITCH 3
#define NOLLIE 4

#define flickStat 1
#define shuvStat 2
#define fakieStat 3
#define switchStat 4
#define nollieStat 5
#define statAmt 5
#define maxStat 5
#define pointAmt (statAmt*2 + statAmt/2)

#define trickAmt 4
#define stances 4
#define templateAmt 3

#define EASY 1
#define NORMAL 2
#define HARD 3

#define MISS false
#define LAND true

#define HEADS 1
#define TAILS 2

extern const char *const trickArray[trickAmt][stances];
extern const int botEasy[templateAmt][statAmt];
extern const int botNormal[templateAmt][statAmt];
extern const int botHard[templateAmt][statAmt];

void initializeRandom();

void playerBuilder(int *playerStats);

void botBuilder(int difficulty, int *botStats);

int coinFlip();

bool trickAttempt(int *stats, int difficulty);

int trickProb(int trick, int stance, int *stats, int difficulty);

bool botAttempt(int *botStats, int difficulty);

bool rebuttal(int *stats, int difficulty);

#endif