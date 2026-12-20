#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NUMBER_OF_GAMES 100
#define MAX_LENGTH_OF_NAME 256
#define MAX_DIGITS_IN_NUMBER 10

int gameCounter = 0;

struct game
{
    char name[256];
    unsigned char max_players;
    int score;
};




void addGame(struct game * gameElement, char * name, unsigned char max_players)
{
    strcpy(gameElement->name, name);
    gameElement->max_players = max_players;
}



int cmpGames(const void* a, const void* b)
{
    struct game arg1 = *(const struct game*)a;
    struct game arg2 = *(const struct game*)b;

    if (arg1.score == arg2.score)
        return 0;
    else if (arg1.score < arg2.score)
        return 1;
    else if (arg1.score > arg2.score)
        return -1;
}




void inputNumber(int * number_ptr, FILE * input)
{
    int i = 0;
    char number[MAX_DIGITS_IN_NUMBER];
    int ch;

    ch = fgetc(input);

    while (ch != EOF && ch != '\n')
    {
        number[i++] = ch;
        ch = fgetc(input);
    }
    number[i] = '\0';
    
    *number_ptr = atoi(number);
}




void inputGames(FILE * input, struct game * gameArray)
{
    int ch;
    int max_players = 0;
    char name[MAX_LENGTH_OF_NAME];
    char number[MAX_DIGITS_IN_NUMBER];
    

    //reading line
    int i = 0;
    int j = 0;
    while ((ch = fgetc(input)) != EOF)
    {
        //name of game
        while (ch != ':')
        {
            name[i++] = ch;
            ch = fgetc(input);
        }
        name[i] = '\0';


        //max_players in game
        inputNumber(&max_players, input);
        // ch = fgetc(input);
        // while (ch != '\n' && ch != EOF)
        // {
        //     number[j++] = ch;
        //     ch = fgetc(input);
        // }
        // number[j] = '\0';
        // max_players = atoi(number);


        //adding game to array
        addGame(gameArray+gameCounter, name, max_players);
        gameCounter++;


        //preparing for next line
        memset(name, 0, sizeof(char)*MAX_LENGTH_OF_NAME);
        memset(number, 0, sizeof(char)*MAX_DIGITS_IN_NUMBER);
        i=0;
        j=0;
    }
}



void showGames(struct game * gameArray, int playersNumber)
{
    int consoleCounter = 1;

    for (int i=0; i<gameCounter; i++)
    {
        if (gameArray[i].max_players >= playersNumber)
        {
            printf("%d) %s - %d\n", consoleCounter++, gameArray[i].name, gameArray[i].score);
        }
    }
}




void firstFilter(struct game * gameArray, int playersNumber)
{
    int score;

    for (int i=0; i<gameCounter; i++)
    {
        if (gameArray[i].max_players >= playersNumber)
        {
            printf("How many people want to play %s?\n", gameArray[i].name);
            inputNumber(&score, stdin);
            gameArray[i].score = score;
        }
    }

    qsort(gameArray, gameCounter, sizeof(struct game), cmpGames);
}




void secondFilter(struct game * gameArray, int gamesConsidering, int playersNumber)
{
    char * sequence = (char*)malloc(sizeof(char)*gamesConsidering);

    for (int i = 0; i < playersNumber; i++)
    {
        printf("\nPlayer %d, please, sort the list below by your preferences\n(For example: 24513, where 2 is more preferrable)\n", i+1);
        for (int j =0;j < gamesConsidering; j++)
        {
            printf("%d) %s - %d\n", j+1, gameArray[j].name, gameArray[j].score);
        }

        int ch;
        int k = 0;
        while ((ch = getc(stdin)) != '\n')
        {
            sequence[k++] = ch - '0';
        }
        sequence[k] = '\0';


        for (int z = 0; z < gamesConsidering;z++)
        {
            gameArray[sequence[z]-1].score += 5*(gamesConsidering-z);
        }

        memset(sequence, 0, sizeof(char)*gamesConsidering);
    }

    qsort(gameArray, gameCounter, sizeof(struct game), cmpGames);
}




int main(void)
{
    FILE * input = fopen("games.txt", "r");
    int playersNumber = 0;
    int gamesConsidering = 0;

    //init data structure
    struct game gameArray[MAX_NUMBER_OF_GAMES];
    memset(gameArray, 0, sizeof(struct game)*MAX_NUMBER_OF_GAMES);


    if (input == NULL)
    {
        printf("Did not find games.txt\nPlease, create one.\n");
        return -1;
    }


    inputGames(input, gameArray);


    // for (int i=0;i<gameCounter;i++)
    //     printf("%s:%d\n", gameArray[i].name, gameArray[i].max_players);
    printf("Please, enter number of players:\n");
    inputNumber(&playersNumber, stdin);


    showGames(gameArray, playersNumber);
    
    firstFilter(gameArray, playersNumber);

    showGames(gameArray, playersNumber);


    printf("Please, enter how much games we will be considering:\n");
    inputNumber(&gamesConsidering, stdin);


    secondFilter(gameArray, gamesConsidering, playersNumber);

    showGames(gameArray, playersNumber);
}