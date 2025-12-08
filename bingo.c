/*bingo
by Janvi Agravat, Keya Parmar and Heshika Pareek*/

#include<stdio.h>
#include<stdlib.h>
#include<time.h>

void clr_scn(void) //used to clear the board of the previous player
{
    #ifdef _WIN32 //for windows
        system("cls");
    #else //for linux and mac
        printf("\033[2J\033[1;1H");  //using escape sequence for both
        fflush(stdout);  //used for smooth clearing of screen
    #endif
}

typedef struct  //using structure to store the board and count of each player
{
    int board[5][5];
    int count;
} player;

void make_board(int user[5][5]) //function for generating board
{
    int arr[25];
    //Fill array with 1 to 25
    for (int i = 0; i < 25; i++) {
        arr[i] = i + 1;
    }

    //Shuffle using Fisher-Yates
    for (int i = 24; i > 0; i--) {
        int j = rand() % (i + 1);

        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }

    //Put values into 5x5 matrix
    int k = 0;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            user[i][j] = arr[k++];
        }
    }
}

void display(int user[5][5]) //function for displaying board
{
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) 
        {
            if(user[i][j]==0)
                printf("\033[1;33mX\033[0m\t"); //colour code if the number has been crossed out
            else
                printf("%d\t", user[i][j]);
        }
        printf("\n");
    }
}

int check(int user[5][5])  //checking for bingo combination
{   
    int countu=0, countv=0, counth=0, countd1=0, countd2=0;

    //outer loop for rows of matrix
    for(int i=0; i<5; i++)
        {
            //loop for checking horizontal combinations
            for(int j=0; j<5 && user[i][j]==0; j++)
            {   
                counth++;  //if a number in the horizontal row is 0, counth inc
            }
            if(counth==5) //if counth is 5 that means one bingo combination
                countu++;
            counth=0;

            //loop for checking vertical combinations
            for(int k=0; k<5 && user[k][i]==0; k++)
            {
                countv++;  //if a number in the vertical row is 0, countv inc
            }
            if(countv==5) //if countv is 5 that means one bingo combination
                countu++;
            countv=0;
       }

    //loop for checking the diagonals
    //counting logic same as that for horizontal and verticle
    for(int i=0; i<5; i++)
    {
        if(user[i][i]==0)
        {
            countd1++;
        }
        if(user[i][4-i]==0)
            countd2++;   
    }
    if(countd2==5)
            countu++;
        countd2=0;
    if(countd1==5)
            countu++;
        countd1=0;

    return countu;
}

int main()
{
    srand(time(NULL));
    int n, choice;
    printf("\n=============Welcome to BINGO!!=============");
    printf("\nEnter the number of players who wants to play(2-5): ");
    scanf("%d", &n);
    player p[n];

    //only 2-5 players can play at a time
    if(n>=6 && n<=1)
        printf("============Enter 2-5 players===========");
    else
    {
        //making board for each player and storing it in struct
        for(int i=0; i<n; i++)
        {
            make_board(p[i].board);
        }

        printf("\nGame Start....");
        printf("\nPass the screen to player 1.");
        getchar();
        printf("\nPress enter to begin...");
        getchar();

        //main loop which runs untill a player wins
        while(1)
        {
            for(int i=0; i<n; i++)
            {
                display(p[i].board);
                printf("\nPlayer %d: Enter your number:-  ", i+1);
                scanf("%d", &choice);
                printf("\n");

                //loop for crossing out the entered number in each players board
                for(int l=0; l<n; l++)
                {
                    for(int j=0; j<5; j++)
                    {
                        for(int k=0; k<5; k++)
                        {
                            if(p[l].board[j][k]==choice)
                                p[l].board[j][k]=0;
                        }
                    }

                    //checking if any character has 5 bingo combinations, if yes he wins and game ends
                    p[l].count=check(p[l].board);
                    if(p[l].count>=5)
                    {
                        printf("================================\n");
                        printf("            BINGO!\n");
                        printf("================================\n");
                        printf("Player %d is the winner", l+1);
                        printf("\nWinner's board: \n");
                        display(p[l].board);
                        printf("\n========Exiting The Game========");

                        int c;
                        while ((c = getchar()) != '\n') {} //for clearing any buffers before closing the program
                        getchar(); // only close the program when user clicks enter
                        exit(1);
                    }
                }
                display(p[i].board);
                
                printf("\n-----------------------------------------\n\n\n\n");
                printf("\t\tPass the screen to next player\n\n\n\n");
                printf("-------------------------------------------\n");
                getchar();
                printf("Press enter to continue game");
                getchar();

                clr_scn();

            }
        }
    }
    return 0;
}