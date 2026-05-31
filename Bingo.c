#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Prints out 2D Arrays */
void printArr(int arr[][5])
{
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }
}

/* Parse and read a line of standard input */
int *makeOneArr(char *str, int *size)
{
    char *buffer;
    int *nums = NULL; // Stores as many integers as you want
    int count = 0;

    buffer = strtok(str, " "); // Parses String and divides by space

    while (buffer != NULL)
    {
        nums = (int *)realloc(nums, (count + 1) * sizeof(int)); // Adds more memory in each iteration to store new integers
        nums[count] = atoi(buffer);
        count++;
        buffer = strtok(NULL, " ");
    }
    *size = count; // Sets the size of the array
    return nums;   // Returns the dynamically allocated array
}

/*Create an ArrayList*/
int *createArrayList(int *capacity, int *size)
{
    int *nums = malloc(10 * sizeof(int));
    *capacity = 10;
    *size = 0;

    return nums;
}

/*Retrieve a value from an ArrayList*/
int getFromArrayList(int *num, int size, int index)
{
    if(index >= size)
    {
        return -1; //error
    }
    return num[index];
}

/*Add a value to an ArrayList*/
void addToArrayList(int **num, int *size, int val, int *capacity)
{
    (*num)[(*size)] = val;
    (*size)++;
    if(*size == *capacity)
    {
        *num = realloc(*num, ((*capacity) * 2) * sizeof(int));  //doubles capacity
        *capacity = (*capacity) * 2;
    }
}

int patternValid(int *winningNumbers, int*goodNumbers, int lastDrawn, int winSize, int goodSize)
{
    int patternTrack = 0;
    int isLastNumValid = 0;
    for(int i= 0; i < winSize; i++)
    {
        if(getFromArrayList(winningNumbers,winSize, i) == lastDrawn)
        {
            isLastNumValid = 1;
        }
        for(int j =0; j < goodSize; j++)
        {
            if(getFromArrayList(winningNumbers, winSize, i) == getFromArrayList(goodNumbers, goodSize, j))
            {
                patternTrack++;
            }
        }
    }
    int patternValidity = patternTrack >= winSize;
    return (patternValidity && isLastNumValid);
}

/*Create an arrayList of an arrayList*/
int **createArrayListOfAnother(int *capacity, int *size)
{
    int **nums = malloc(10 * sizeof(int *));
    *capacity = 10;
    *size = 0;

    return nums;
}

/*Retrieve a value from an ArrayList*/
int *getFromArrayListOfAnother(int **num, int size, int index) 
//1 pointer since we receive the value of a double pointer
{
    if(index >= size)
    {
        return (int *)(-1); //error
    }
    return num[index];
}

/*Add an ArrayList to an ArrayList list*/
void addToArrayListOfAnother(int ***num, int *size, int *val, int *capacity)
{
    (*num)[(*size)] = val;
    (*size)++;
    if(*size == *capacity)
    {
        *num = realloc(*num, ((*capacity) * 2) * sizeof(int*));
        *capacity = (*capacity) * 2;
    }
}

//Rotate Clockwise
void rotateClockwise(int arr[5][5])
{
    int size = 5;
    for(int i = 0; i < size; i++)
    {
        for(int j =0; j < i; j++)
        {
            int temp = arr[i][j];
            arr[i][j] = arr[j][i];
            arr[j][i] = temp;
        }
    }
    for(int i = 0; i < size; i++)
    {
        for(int j = 0; j < size/2; j++)
        {
            int temp = arr[i][j];
            arr[i][j] = arr[i][size - j - 1];
            arr[i][size - j - 1] = temp;
        }
    }
}

/* Reading the standard input */
int main()
{
    /* Making Scoreboard and yourCard */
    int running = 1;
    while(running != 0)
    {
    int straightPattern = 1;
    int scoreboard[5][5] = {0};
    int yourCard[5][5] = {0};

    /* Filling in Scoreboard */
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            int moreData = scanf("%d", &scoreboard[i][j]);
            if(moreData == EOF){//if moreData reaches the end of the input (moreData equals -1 in C)
                running = 0;
            }
            
            if(scoreboard[i][j] == 4)
            {
                straightPattern = 0;
            }
        }
    }
    if(running == 0){
        break;
    }

    /* Printing/Testing Scoreboard */
    /*printf("Scoreboard:\n");
    printArr(scoreboard);*/

    /* Filling in drawnNumbers */
    char line[256];
    scanf(" %[^\n]", line); // Read a full line of input

    int *drawnNumbers;
    int size = 0;
    drawnNumbers = makeOneArr(line, &size); // Parse the drawn numbers

    /* Printing/Testing drawnNumbers */
    /*printf("Drawn numbers: \n");
    for (int i = 0; i < size; i++)
    {
        printf("%d ", drawnNumbers[i]);
    }
    printf("\n");/*

    /* Free the dynamically allocated memory for numbers */

    /* Filling in yourCard */
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            scanf("%d", &yourCard[i][j]);
        }
    }

    /* Printing/Testing yourCard */
    /*printf("Your Card:\n");
    printArr(yourCard);*/

    /*Iterating the card numbers and drawn numbers (checks for good numbers)*/
    int goodSize;
    int goodCapacity;
    int *goodNumbers = createArrayList(&goodCapacity, &goodSize);
    //printf("%d\n", goodCapacity);
    //goodNumbers.add(0);
    addToArrayList(&goodNumbers, &goodSize, 0,&goodCapacity);
    //printf("%d\n", getFromArrayList(goodNumbers, goodSize,0));

    //printf("Good Numbers:\n");
    for(int i = 0; i < size; i++)
    {
        for(int row = 0; row < 5; row++)
        {
            for(int col = 0; col < 5; col++)
            {
                if(drawnNumbers[i] == yourCard[row][col])
                {
                    addToArrayList(&goodNumbers, &goodSize, drawnNumbers[i], &goodCapacity);
                    //printf("%d\n", getFromArrayList(goodNumbers, goodSize,goodSize - 1));
                }
            }
        }
    }
    
    /*Convert the scoreboard values to the yourCard values (checks for winningNumbers)*/
    int winSize;
    int winCapacity;
    int winListCap;
    int winListSize;
    //int * winningNumbers = createArrayList(&winCapacity, &winSize);
    int ** winningSetArrayList = createArrayListOfAnother(&winListCap, &winListSize);
    if(straightPattern)
    {
        int * winningNumbers = createArrayList(&winCapacity, &winSize);
        for(int i = 0; i < 5; i++)
        {
            for(int j = 0; j < 5; j++)
            {
                if(scoreboard[i][j] != 0)
                {
                    addToArrayList(&winningNumbers, &winSize, yourCard[i][j], &winCapacity);
                }
            }
        }
        addToArrayListOfAnother(&winningSetArrayList, &winListSize, winningNumbers, &winListCap);
    }
    else
    {
        for(int r = 0; r < 4; r++)
        {
            int * winningNumbers = createArrayList(&winCapacity, &winSize);
            for(int i = 0; i < 5; i++)
            {
                for(int j = 0; j < 5; j++)
                {
                    if(scoreboard[i][j] != 0)
                    {
                        addToArrayList(&winningNumbers, &winSize, yourCard[i][j], &winCapacity);
                    }
                }
            }
            addToArrayListOfAnother(&winningSetArrayList, &winListSize, winningNumbers, &winListCap);
            rotateClockwise(scoreboard);
        }
    }
    int lastDrawn = drawnNumbers[size -1];
    int isValid = 0;
    for(int r = 0; r < winListSize; r++)
    {
        int * winningNumbers = getFromArrayListOfAnother(winningSetArrayList, winListSize, r);
        int validity = patternValid(winningNumbers, goodNumbers, lastDrawn, winSize, goodSize);
        isValid = validity || isValid;
    }
    
    if(isValid)
    {
        printf("VALID BINGO\n");
    }
    else
    {
        printf("NO BINGO\n");
    }

    free(drawnNumbers);
    free(goodNumbers);
    for(int i= 0; i < winListSize; i++)
    {
        free(getFromArrayListOfAnother(winningSetArrayList, winListSize, i));
    }
    free(winningSetArrayList);
    }
    return 0;
}