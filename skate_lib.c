#include "skate_lib.h"

const char *const trickArray[trickAmt][stances] = {
	{"Ollie", "Fakie Ollie", "Switch Ollie", "Nollie"},
	{"Pop Shuv", "Fakie Shuv", "Switch Shuv", "Nollie Shuv"},
	{"Kickflip", "Fakie Kickflip", "Switch Kickflip", "Nollie Kickflip"},
	{"Heelflip", "Fakie Heelflip", "Switch Heelflip", "Nollie Heelflip"}
}
const int botEasy[templateAmt][statAmt] = {
	{3,2,1,2,1},
	{1,2,3,1,2},
	{3,1,2,2,1}
}
const int botNormal[templateAmt][statAmt] = {
	{2,3,2,3,2},
	{3,2,3,2,2},
	{2,2,2,3,3}
}
const int botHard[templateAmt][statAmt] = {
	{3,3,3,3,3},
	{4,2,3,4,2},
	{3,4,2,3,4}
}

void initializeRandom() {
	srand(time(NULL));
}

void playerBuilder(int *playerStats) {
	int points = pointAmt;
	int select;
	int newStat;
	while (points > 0) {
		printf("Current stats:\n");
		printf("[1] Flick  : %d/5\n", *playerStats);
		printf("[2] Shuv   : %d/5\n", *(playerStats+1));
		printf("[3] Fakie  : %d/5\n", *(playerStats+2));
		printf("[4] Switch : %d/5\n", *(playerStats+3));
		printf("[5] Nollie : %d/5\n", *(playerStats+4));
		
		printf("\nYou have %d points to use.\n", points);
		printf("Which stat would you like to edit?: ");
		scanf("%d\n", &select);
		switch (select) {
			case flickStat:
				printf("How many points would you like to have in \"Flick\"?: ");
				scanf("%d\n", &newStat);
				if (points - newStat < 0) {
					printf("You don't have that many points to use.\n");
				} else {
					*playerStats = newStat;
					points -= newStat;
				}
				break;
			case shuvStat:
				printf("How many points would you like to have in \"Shuv\"?: ");
				scanf("%d\n", &newStat);
				if (points - newStat < 0) {
					printf("You don't have that many points to use.\n");
				} else {
					*(playerStats+1) = newStat;
					points -= newStat;
				}
				break;
			case fakieStat:
				printf("How many points would you like to have in \"Fakie\"?: ");
				scanf("%d\n", &newStat);
				if (points - newStat < 0) {
					printf("You don't have that many points to use.\n");
				} else {
					*(playerStats+2) = newStat;
					points -= newStat;
				}
				break;
			case switchStat:
				printf("How many points would you like to have in \"Switch\"?: ");
				scanf("%d\n", &newStat);
				if (points - newStat < 0) {
					printf("You don't have that many points to use.\n");
				} else {
					*(playerStats+3) = newStat;
					points -= newStat;
				}
				break;
			case nollieStat:
				printf("How many points would you like to have in \"Nollie\"?: ");
				scanf("%d\n", &newStat);
				if (points - newStat < 0) {
					printf("You don't have that many points to use.\n");
				} else {
					*(playerStats+4) = newStat;
					points -= newStat;
				}
				break;
			default:
				printf("Invalid stat, try again.\n");
				break;
		}
	}
}

void botBuilder(int difficulty, int *botStats) {
	int template = rand() % 3;
	if (difficulty == EASY) {
		for (int i = 0; i < statAmt; i++) {
			*(botStats + i) = botEasy[template][i];
		}
	} else if (difficulty == NORMAL) {
		for (int i = 0; i < statAmt; i++) {
			*(botStats + i) = botNormal[template][i];
		}
	} else if (difficulty == HARD) {
		for (int i = 0; i < statAmt; i++) {
			*(botStats + i) = botHard[template][i];
		}
	} else {
		printf("Something went wrong in botBuilder().");
	}
}

bool coinFlip() {
	int coin;
	printf("[1]Heads or [2]Tails?: ");
	scanf("%d\n", &coin);
	printf("Flipping coin...\n");
	int side = (rand() % 2) + 1;
	if (side == coin) {
		printf("You won the coin toss! You get to go first.\n");
		return true;
	} else {
		printf("You lost the coin toss. Your opponent will go first.\n");
		return false;
	}
}

//needs to return trick that is being attempted in order to be used by rebuttal().
bool trickAttempt(int *stats, int difficulty) {
	int trick;
	int stance;
	printf("[1] Ollie"
		   "[2] Pop Shuv"
		   "[3] Kickflip"
		   "[4] Heelflip"
		   "Choose a trick to do: ");
	scanf("%d\n", &trick);
	printf("[1] Regular"
		   "[2] Fakie"
		   "[3] Switch"
		   "[4] Nollie"
		   "Choose a stance: ");
	scanf("%d\n", &stance);
	char attemptedTrick[] = trickArray[trick-1][stance-1];
	int probability = trickProb(trick, stance, stats, difficulty);
	printf("Probability of success = %d%", probability);
	printf("Attempting %s...\n", attemptedTrick);
	if (((rand() % 100) + 1) <= probability) {
		printf("Trick landed successfully!");
		return LAND;
	} else {
		printf("You didn't land your trick.");
		return MISS;
	}
}

int trickProb(int trick, int stance, int *stats, int difficulty) {
	int probability;
	switch (trick) {
		case OLLIE:
			switch (stance) {
				case REGULAR:
					probability = 80;
					break;
				case FAKIE:
					probability = 55 + *(stats+2) * 5;
					break;
				case SWITCH:
					probability = 55 + *(stats+3) * 5;
					break;
				case NOLLIE:
					probability = 55 + *(stats+4) * 5;
					break;
				default:
					printf("Something went wrong in trickProb(); OLLIE.");
					break;
			}
			break;
		case POPSHUV:
			switch (stance) {
				case REGULAR:
					probability = 25 + *(stats+1) * 11;
					break;
				case FAKIE:
					probability = 15 + *(stats+1) * 8 + *(stats+2) * 5;
					break;
				case SWITCH:
					probability = 15 + *(stats+1) * 8 + *(stats+3) * 5;
					break;
				case NOLLIE:
					probability = 15 + *(stats+1) * 8 + *(stats+4) * 5;
					break;
				default:
					printf("Something went wrong in trickProb(); POPSHUV.");
					break;
			}
			break;
		case KICKFLIP:
			switch (stance) {
				case REGULAR:
					probability = 15 + *stats * 13;
					break;
				case FAKIE:
					probability = 10 + *stats * 9 + *(stats+2) * 5;
					break;
				case SWITCH:
					probability = 10 + *stats * 9 + *(stats+3) * 5;
					break;
				case NOLLIE:
					probability = 10 + *stats * 9 + *(stats+4) * 5;
					break;
				default:
					printf("Something went wrong in trickProb(); KICKFLIP.");
					break;
			}
			break;
		case HEELFLIP:
			switch (stance) {
				case REGULAR:
					probability = 10 + *stats * 14;
					break;
				case FAKIE:
					probability = 5 + *stats * 10 + *(stats+2) * 5;
					break;
				case SWITCH:
					probability = 5 + *stats * 10 + *(stats+3) * 5;
					break;
				case NOLLIE:
					probability = 5 + *stats * 10 + *(stats+4) * 5;
					break;
				default:
					printf("Something went wrong in trickProb(); HEELFLIP.");
					break;
			}
			break;
		default:
			printf("Something went wrong in trickProb().");
			break;
	}
	if (difficulty == NORMAL) {
		return probability;
	} else if (difficulty == EASY) {
		probability += probability/4;
		return probability;
	} else if (difficulty == HARD) {
		probability -= probability/8;
		return probability;
	} else {
		printf("Something went wrong in trickProb(); difficulty.");
		return;
	}
}

//needs to return trick that is being attempted in order to be used by rebuttal().
bool botAttempt(int *botStats, int difficulty) {
	int probability;
	char bagOfTricks[trickAmt][stances];
	if (difficulty == NORMAL) {
		for (int i = 1; i <= trickAmt; i++) {
			for (int j = 1; j <= stances; j++) {
				probability = trickProb(i, j, botStats, difficulty);
				if (probability >= 50) {
					bagOfTricks[i-1][j-1] = trickArray[i-1][j-1];
				} else {
					bagOfTricks[i-1][j-1] = "0";
				}
			}
		}
		int trick;
		int stance;
		do {
			trick = rand() % trickAmt;
			stance = rand() % stances;
		} while (bagOfTricks[trick][stance] == "0");
		printf("Opponent is attempting %s.", bagOfTricks[trick][stance]);
		probability = trickProb(trick+1, stance+1, botStats, difficulty);
		printf("Probability of success = %d%", probability);
		printf("Attempting %s...\n", bagOfTricks[trick][stance]);
		if (((rand() % 100) + 1) <= probability) {
			printf("Their trick was landed successfully.");
			return LAND;
		} else {
			printf("They didn't land their trick!");
			return MISS;
		}
	} else {
		printf("Something went wrong in botAttempt()");
	}
}

bool rebuttal(int *stats, int difficulty) {
	
}