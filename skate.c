#include "skate_lib.h"

int main() {
	//RNG
	initializeRandom();
	//Title
	printf("\n"
		   "   _____________  __.  ___________________________ "
		   "  /   _____/    |/ _| /  _  \__    ___/\_   _____/ "
		   "  \_____  \|      <  /  /_\  \|    |    |    __)_  "
		   "  /        \    |  \/    |    \    |    |        \ "
		   " /_______  /____|__ \____|__  /____|   /_______  / "
		   "==================================================="
		   "\n");
	//Player and Bot declaration
	int playerStats[statAmt];
	int botStats[statAmt];
	//Player and Bot stat creation
	playerBuilder(playerStats);
	botBuilder(difficulty, botStats);
	//Difficulty selection
	int difficulty = NORMAL;
	printf("Select a difficulty; [1] Easy, [2] Normal, [3] Hard: ");
	scanf("%d\n", &difficulty);
	//Game
	int playerLetters = 0;
	int botLetters = 0;
	if (coinflip(); == true) {
		while (playerLetters != 5 && botLetters != 5) {
			if (trickAttempt(playerStats, difficulty) == LAND) {
				if (botAttempt() == MISS) {
					botLetters += 1;
				}
			} else {
				if (botAttempt() == LAND) {
					if (trickAttempt(playerStats, difficulty) == MISS) {
						playerLetters += 1;
					}
				}
			}
			
		}
	} else {
		
	}
	trickAttempt(playerStats, difficulty);
	
	return 0;
}