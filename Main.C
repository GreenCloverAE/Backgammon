/* This Program Allows you to play backagamammon
Written by Anthony Green
EGN 3211
compiler used: GCC, editor: VsCode
Definition of our include
 #Include<stdio.h>, Allows printf to work (Input/output)
 #include <stdbool.h> Allows for boolean variables
 #include <time.h> Allows for the use a random set of numbers everytime i run the program which i use for the dice.
#include <stdbool.h> Allows for boolean varaibles
        Revision History
Inital Revision - 1 , 10/20/2026. Establixhed main and created the function diceRoll
                  2 , 10/23/2026.
                  3 , 10/29/2026.
                  4 , 11/2/2026. Fixed dice roll. added boardSetup()
                  5 , 11/9/2026. Implemented movechecker() and isLegal()
                  6 , 11/10/2026. changed variables in main and made a structure called gameMode to store them. Made player valididty changes to moveChecker()
                  7 , 11/20/2026. islegal() added automation to movechecker
                  8 , 11/22/2026, added player 2 to movechecker
                  9 , 11/23/2026 , improved algorith for player 1 and 2 in movechecker, simulated 10 games.
                  10, 11/24/2026. implemented bearing off
                  11, 11/25/2026. improved isLegal() to work with bearing off
                  12, 11/26/2026.
                  13, 11/26/2026. improved movechecker algorithm for player 1 and player 2 movmeent and bearing off
                  14, 11/27/2026 create winning function "checkWinner"
                  15, 11/28/2026 add gamemodes singelGame, mulimplement into diceroll and movechecker
                  16, 11/29/2026. Make improvments to the algorith in advanced game and add more stats for each of the players, movment, wins, winrate, etc.
                  17, 12/1/2026. Implement extra comments explaing code, check for any errors in code before submitting assignment

function used:

*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// utilizng a structure to keep track of all the varaibles i want to use during the game.
typedef struct
{
    int d1; // dice 1
    int d2; // dice 2 
    int currentPlayer; // keesp track on who the current player is 
    int player1Bar; // 0 or 1 depending on if player 1 is on the bar 
    int player2Bar; // 0 or 1 depending on if player 2 is on the bar.
    int player1Off; // keeps track when player 1 bear off pieces 
    int player2Off; // keps track when player 2 bear off pieces. 
    int board[24]; // the game board 
    bool d1Used; // when a player has used dice 1 
    bool d2Used; // when a player has used dice 2 
    int doublesRemaining; // are there any doubles left when we roll 
    int mode; // keeps track what gamemode we are player. 1. single, 2. multiple, 3 advanced. 
    int player1Moves; // how many moves that player 1 did during the game.
    int player2Moves; // how many moves that player 2 did during the game. 
} gameMode;

void diceRoll(gameMode *game);
void boardSetup(gameMode *game);
void gameBoard(gameMode *game);
void moveChecker(gameMode *game);
int isLegal(gameMode *game, int position, int destination);
bool canBearOff(gameMode *game);
int checkWinner(gameMode *game);
void singleGame(gameMode *game);
void multipleGames(gameMode *game);
int advancedGame(gameMode *game, int spaceCount);

int main()
{
    srand((unsigned int)time(NULL));
    gameMode game;
    printf("Welcome to Backgammon!!!\n"); // Game prompt
    printf("1. Single game\n");
    printf("2. Multiple games\n");
    printf("3. Advanced game\n");
    printf("Please Select the game mode: ");
    scanf("%d", &game.mode);
    if (game.mode == 1) // if selects 1 we do a single game
    {
        singleGame(&game);
    }
    else if (game.mode == 2) // 2. we do multiple games without the board
    {
        multipleGames(&game);
    }
    else if (game.mode == 3) // 3. player 2 has a better alorithm to choose moves
    {
        multipleGames(&game);
    }
    else
    {
        printf("Invalid game mode entered, please try again.\n");
    }
    return 0;
} // end of main()

void diceRoll(gameMode *game) // controls the dice
{
    // dice are randomized each playtrough highest single value 6 and lowest 1.
    game->d1 = (rand() % 6) + 1;
    game->d2 = (rand() % 6) + 1;
    game->d1Used = false;
    game->d2Used = false;
    if (game->d1 == game->d2) // if the two dice are the same value
    {
        game->doublesRemaining = 2;
    }
    else
    {
        game->doublesRemaining = 0;
    }
    // if we have a single game it displays the dice rolled. doesnt on any other gamemode.
    if (game->mode == 1)
    {
        printf("-------------------\n");
        printf("|Dice Rolled: %d , %d|\n", game->d1, game->d2);
    }
} // end of diceRoll

// main board set up that the game is based on
void boardSetup(gameMode *game)
{
    game->currentPlayer = 1; 
    game->player1Bar = 0;
    game->player2Bar = 0;
    game->player1Off = 0;
    game->player2Off = 0;
    game->doublesRemaining = 0;
    game->player1Moves = 0;
    game->player2Moves = 0;

    // resets the board
    for (int i = 0; i < 24; i++)
    {
        game->board[i] = 0;
    } // end of for loop()
    // player 1
    game->board[23] = 2;
    game->board[12] = 5;
    game->board[7] = 3;
    game->board[5] = 5;

    // player 2 
    game->board[0] = -2;
    game->board[11] = -5;
    game->board[16] = -3;
    game->board[18] = -5;

} // end of boardSetup()

void gameBoard(gameMode *game) // prints the board
{
    // top row
    printf("|-----------------------------------------------------------|\n");
    printf("|  Top Row                                                  |    \n");
    // top board farmata
    for (int i = 13; i < 25; i++)
    {
        printf("%5d", i);
    }
    printf("|\n");
    // top player format
    for (int i = 12; i < 24; i++)
    {
        printf("%5d", game->board[i]);
    } // end of for loop()

    printf("\n\n");

    // bottom row player
    for (int i = 11; i >= 0; i--)
    {
        printf("%5d", game->board[i]);
    } // end of for loop()
    printf("|\n");
    // bottom row format
    for (int i = 12; i >= 1; i--)
    {
        printf("%5d", i);
    }
    printf("|\n| Bottom Row                                                |\n");
    printf("|-----------------------------------------------------------|\n");
    // shows when players pieces are on/ off the bar. 
    printf("Player 1 Bar: %d\n", game->player1Bar);
    printf("Player 2 Bar: %d\n", game->player2Bar);
    printf("Player 1 Off: %d\n", game->player1Off);
    printf("Player 2 Off: %d\n", game->player2Off);
} // end of gameBoard()
// keeps track of the movements of the pieces each player makes
void moveChecker(gameMode *game)
{

    int position = 0;    // current position
    int destination = 0; // where we want to go
    int spaceCount;      // how many moves we can do
    bool moreAvaliable = false;
    // while each die hasnt been used and there is no winner yet, and we have doubles remaining
    while ((game->d1Used == false || game->d2Used == false || game->doublesRemaining > 0) && checkWinner(game) == 0)
    {
        // when a player uses each of their die values and there are doubles we reset the die and set doubles to 0
        if (game->d1Used == true && game->d2Used == true && game->doublesRemaining > 0)
        {
            game->d1Used = false;
            game->d2Used = false;
            game->doublesRemaining = 0;
        }

        spaceCount = rand() % 2;
        //  only the second die is use then we can only use the first one now
        if (game->d1Used == false && game->d2Used == true)
        {
            spaceCount = game->d1;
        }
        // if the first die is use then we can only use the second
        else if (game->d2Used == false && game->d1Used == true)
        {
            spaceCount = game->d2;
        }
        // of we used both die then we return.
        else if (game->d2Used == true && game->d1Used == true)
        {
            return;
        }
        else if (spaceCount == 0)
        {
            spaceCount = game->d1;
        }
        else
        {
            spaceCount = game->d2;
        }
        // when its player 1s turn and
        if (game->currentPlayer == 1 && game->player1Bar > 0)
        {
            destination = 25 - spaceCount;
            if (isLegal(game, 25, destination))
            {
                if (game->board[destination - 1] == -1)
                {
                    game->player2Bar++;
                    game->board[destination - 1] = 1;
                }
                else
                {
                    game->board[destination - 1]++;
                }
                game->player1Bar--;
                game->player1Moves++;
            }

            if (spaceCount == game->d1 && game->d1Used == false)
            {
                game->d1Used = true;
            }
            else
            {
                game->d2Used = true;
            }
            continue;
        }
        else if (game->currentPlayer == 2 && game->player2Bar > 0)
        {
            destination = spaceCount;

            if (isLegal(game, 0, destination))
            {
                if (game->board[destination - 1] == 1)
                {
                    game->player1Bar++;
                    game->board[destination - 1] = -1;
                }
                else
                {
                    game->board[destination - 1]--;
                }
                game->player2Bar--;
                game->player2Moves++;
            }
            if (spaceCount == game->d1 && game->d1Used == false)
            {
                game->d1Used = true;
            }
            else
            {
                game->d2Used = true;
            }
            continue;
        }

        moreAvaliable = false;

        // there are 24 splaces on board and we cycle though 
        for (int i = 0; i < 24; i++)
        {
            int destination = 0;
            if (game->currentPlayer == 1 && game->board[i] > 0)
            {
                destination = (i + 1) - spaceCount;
            }
            else if (game->currentPlayer == 2 && game->board[i] < 0)
            {
                destination = (i + 1) + spaceCount;
            }
            else
            {
                continue;
            }
            if (isLegal(game, i + 1, destination))
            {
                moreAvaliable = true;
                break;
            }
        } 
        // if there are no more moves availaible turn is over 
        if (moreAvaliable == false)
        {
            if (spaceCount == game->d1 && game->d1Used == false)
            {
                game->d1Used = true;
            }
            else
            {
                game->d2Used = true;
            }
            continue;
        }
        // conditon for the advanced gamemode for player 2 to have improved movement. 
        if (game->mode == 3 && game->currentPlayer == 2)
        {
            position = advancedGame(game, spaceCount);
            destination = position + spaceCount;
        }
        else
        {
            do
            {
                do
                {
                    position = rand() % 24 + 1;

                } while (game->currentPlayer == 1 && game->board[position - 1] <= 0 || game->currentPlayer == 2 && game->board[position - 1] >= 0);
                if (game->currentPlayer == 1)
                {
                    destination = position - spaceCount;
                }
                else
                {
                    destination = position + spaceCount;
                }

            } while (isLegal(game, position, destination) == 0);
        }
        // condition for bearing off player 1
        if (game->currentPlayer == 1 && destination <= 0)
        {
            game->board[position - 1]--;
            game->player1Off++;
        }
        // conditon for bearing off player 2
        else if (game->currentPlayer == 2 && destination >= 25)
        {
            game->board[position - 1]++;
            game->player2Off++;
        }
        // player 1 movement
        else if (game->currentPlayer == 1)
        {
            if (game->board[destination - 1] == -1)
            {
                game->player2Bar++;
                game->board[destination - 1] = 1;
            }
            else
            {
                game->board[destination - 1]++;
            }
            game->board[position - 1]--;
        }
        // player 2 movment
        else
        {
            // if player 1 has only one piece in that place, player 2 can move there and we send player 1 to the bar 
            if (game->board[destination - 1] == 1)
            {
                game->player1Bar++;
                game->board[destination - 1] = -1;
            }
            else
            {
                game->board[destination - 1]--;
            }
            game->board[position - 1]++;
        }
        if (game->currentPlayer == 1)
        {
            game->player1Moves++;
        }
        else
        {
            game->player2Moves++;
        }

        if (spaceCount == game->d1 && game->d1Used == false)
        {
            game->d1Used = true;
        }
        else if (spaceCount == game->d2 && game->d2Used == false)
        {
            game->d2Used = true;
        }

    } // end whileloop()
    // if we go single game then we print the board 
    if (game->mode == 1)
    {
        gameBoard(game);
    }
} // end of moveChecker()

// checks if a move is gonna be legal 
int isLegal(gameMode *game, int position, int destination)
{

    // player 1 conditions 
    if (game->currentPlayer == 1 && destination <= 0)
    {
        // if we cannot bear off 
        if (canBearOff(game) == false)
        {
            return 0;
        }
        if (destination == 0)
        {
            return 1;
        }
        for (int i = position; i < 6; i++)
        {
            if (game->board[i] > 0)
            {
                return 0;
            }
        }
        return 1;
    }
    if (game->currentPlayer == 2 && destination >= 25)
    {
        
        if (canBearOff(game) == false)
        {
            return 0;
        }
        if (destination == 25)
        {
            return 1;
        }
        for (int i = position - 2; i >= 18; i--)
        {
            if (game->board[i] < 0)
            {
                return 0;
            }
        }

        return 1;
    }
    if (destination < 1 || destination > 24)
    {
        return 0;
    }
    else if (game->currentPlayer == 1 && game->board[destination - 1] <= -2)
    {
        return 0;
    }
    else if (game->currentPlayer == 2 && game->board[destination - 1] >= 2)
    {
        return 0;
    }
    return 1;
} // end of isLegal()

// retuns a bool on whether a player can actually bear off their piece
bool canBearOff(gameMode *game)
{
    // for player 1 
    if (game->currentPlayer == 1)
    {   // if this player has a piece on the bar we cannot bear off yet 
        if (game->player1Bar > 0)
        {
            return false;
        }
        
        for (int i = 6; i < 24; i++)
        {
            // if there are no pieces on the board left you cannot bear off 
            if (game->board[i] > 0)
            {
                return false;
            }
        }
    }
    // for player 2 
    else if (game->currentPlayer == 2)
    {
         // if this player has a piece on the bar we cannot bear off yet 
        if (game->player2Bar > 0)
        {
            return false;
        }
        for (int i = 0; i < 18; i++)
        {
             // if there are no pieces on the board left you cannot bear off 
            if (game->board[i] < 0)
            {
                return false;
            }
        }
    }
    return true;
} // end of canBearOff()

// determines when we have a winner
int checkWinner(gameMode *game)
{
    // keeps track if player 1 wins when all their pieces have been taken off the board
    if (game->player1Off == 15)
    {
        return 1;
    }
    // keeps track of player 2 when all their pieces have been takes off of the board.
    else if (game->player2Off == 15)
    {
        return 2;
    }
    return 0;
} // end of checkWinner()

// main job is to simulate a single game,  keep track of turn count, and displays who wins. Used in other game modes
void singleGame(gameMode *game)
{
    int turnCount = 0;

    boardSetup(game);
    if (game->mode == 1)
    {
        gameBoard(game);
    }
    // while there is no winner its gonna simulate the game
    while (checkWinner(game) == 0)
    {
        if (game->mode == 1)
        {
            printf("\nPlayer %d's turn\n", game->currentPlayer);
        }
        diceRoll(game);
        moveChecker(game);
        turnCount++;

        if (checkWinner(game) != 0)
        {
            break;
        }
        if (game->currentPlayer == 1)
        {
            game->currentPlayer = 2;
        }
        else
        {
            game->currentPlayer = 1;
        }
    }
    if (game->mode == 1)
    {
        printf("\nPlayer %d wins!!\n", checkWinner(game));
        printf("Total turns: %d\n", turnCount);
        printf("Player 1 moves: %d\n", game->player1Moves);
        printf("Player 2 moves: %d\n", game->player2Moves);
    }
} // end of singleMode()

void multipleGames(gameMode *game)
{
    int numberGames;
    int player1Wins = 0;
    int player2Wins = 0;
    int player1TotalMoves = 0;
    int player2TotalMoves = 0;

    printf("How many game's do you want to simulate??\n");
    // if scanf doesnt get the correct integer value or if the number of games enterd is an integer but negative it will tell the user
    if (scanf("%d", &numberGames) != 1 || numberGames <= 0)
    {
        printf("Invalid number of games entered\n");
        return;
    }
    // cycles through the number of games calls the singleGame function each time and when we have a winner of each of those game we keep track
    for (int i = 0; i < numberGames; i++)
    {
        singleGame(game);
        player1TotalMoves += game->player1Moves;
        player2TotalMoves += game->player2Moves;
        // when  a player wins we increment each win value 
        if (checkWinner(game) == 1)
        {
            player1Wins++;
        }
        else
        {
            player2Wins++;
        }
    } // end of for loop() 
    // The printed format of the results each players performance in the game
    printf("\nSimilated Game Results\n");
    printf("Total Games: %d\n", numberGames);
    printf("Player 1 wins: %d\n", player1Wins);
    printf("Player 2 wins: %d\n", player2Wins);
    //casting to a float value 
    printf("Player 1 win Rate: %.2f%%\n", (float)player1Wins / numberGames * 100);
    printf("Player 2 win Rate: %.2f%%\n", (float)player2Wins / numberGames * 100);
    printf("Player 1 Total Moves: %d\n", player1TotalMoves);
    printf("Player 2 Total Moves: %d\n", player2TotalMoves);

    printf("Player 1 Average Moves: %.2f\n", (float)player1TotalMoves / numberGames);
    printf("Player 2 Average Moves: %.2f\n", (float)player2TotalMoves / numberGames);

} // end of multipleGames()

// gamemode where player 2 makes more advaced choices in move choice
int advancedGame(gameMode *game, int spaceCount)
{
    int bestPosition = 0;
    int bestScore = 0;
    int score;
    int destination;

    // cycles throgh the board
    for (int i = 0; i < 24; i++)
    {
        if (game->board[i] < 0)
        {
            destination = (i + 1) + spaceCount;
            if (isLegal(game, i + 1, destination))
            {
                if (destination >= 25)
                {
                    score = 4;
                }
                else if (game->board[destination - 1] == 1)
                {
                    score = 3;
                }
                else if (game->board[destination - 1] < 0)
                {
                    score = 2;
                }
                else
                {
                    score = 1;
                }
                if (score > bestScore)
                {
                    bestScore = score;
                    bestPosition = i + 1;
                }
            }
        }
    }
    return bestPosition;
} // end of advancedGame()
