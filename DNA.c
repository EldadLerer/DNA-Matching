/*Author: Eldad Lerer
Course #: COP 3223C
Section #: 00148
Assignment 12
Date: April 12, 2023*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void){
    // Below, declares 2 character arrays with a size of 100
    char file_name[100];
    char sample_DNA[100];
    // Below, declares 7 integer variables, with one initialized to 0
    int n, L, i, j, temp_score, pos, max = 0;
    
    // Below, declares a FILE pointer
    FILE *fp;
    // Below, prompts the user to enter a file name 
    //and scans for an a string input.
    printf("What file stores the DNA test cases?\n");
    scanf("%s", file_name);

    // Below, the code block opens the file inputted by the user and
    // checks if the file entered does not exist. If it doesn't it prompt
    // the user that there was an error opening the file and exit the program.
    fp = fopen(file_name, "r");
    if (!fp)
    {
        printf("Error Opening File\n");
        exit(1);
    }

    // Below, scans the first line of the file and assigns
    // it to the sample_DNA character array
    fscanf(fp,"%s", sample_DNA);
    // Below, scans the second line of the file and assigns
    // it to the integer variable n.
    fscanf(fp, "%d", &n);
    // Below, declares a 2D character array with n rows and 100 columns.
    char candidates[n][100];
    
    // Below, the for loop scans the next lines of the file and assigns
    // them to the 2D candidates character array.
    for (i = 0; i < n; i++)
    {
        fscanf(fp, "%s", candidates[i]);
    }
    
    // Below, declares an integer array with size n.
    int score[n];
    
    // Below, the for loop and nested for loop read into the 2D array.
    for (i = 0; i < n; i++)
    {
        // Below, initializes temp_score to 0
        temp_score = 0;
        // Below, initializes L to the string length of each candidate in the candidates array.
        L = strlen(candidates[i]);
        for (j = 0; j < L; j++)
        {
            // Below, the if statement checks to see if two corresponding characters in the same
            // position in their respective strings are equal. If so, it adds 3 to the temp_score
            if (sample_DNA[j] == candidates[i][j])
            {
                temp_score += 3;
            }
            // Below, the else if statements check if the two characters are equal to 'A' and 'T' or 'T' and 'A'
            // as well as 'C' and 'G' or 'G' and 'C'. If so, it will add 1 to the temp_score.
            else if (sample_DNA[j] == 'A' && candidates[i][j] == 'T' || sample_DNA[j] == 'T' && candidates[i][j] == 'A')
            {
                temp_score += 1;
            }
            else if (sample_DNA[j] == 'C' && candidates[i][j] == 'G' || sample_DNA[j] == 'G' && candidates[i][j] == 'C')
            {
                temp_score += 1;
            }
        }
        // Below, calculates the score, which will be in range from 0 to 100 inclusive.
        temp_score = (temp_score * 100) / (3 * L);
        // Below, the score array gets the value of temp_score.
        score[i] = temp_score;
    }
    
    // Below, the for loop gets the max score value from the score array and it's position in the array
    for (i = 0; i < n; i++)
    {
        if (score[i] > max)
        {
            max = score[i];
            pos = i + 1;
        }
    }

    // Below, the if statement checks if the max is equal to 100. If so, it will prompt the
    // user that the candidate is a perfect match.
    if(max == 100)
    {
        printf("Candidate %d is a perfect match.", pos);
    }
    // Below, the else statement will prompt the user with the candidate that is the best match and their score.
    else
    {
        printf("The best match is Candidate %d, with a score of %d.", pos, max);
    }

    return 0;
}