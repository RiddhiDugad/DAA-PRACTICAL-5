#include <stdio.h>
#include <string.h>
#define MAX 100

void print_lcs(char A[], char d[MAX+1][MAX+1], int i, int j)
{
    if (i == 0 || j == 0)
    return;
   
    if (d[i][j] == 'd')
    {
        print_lcs(A, d, i-1, j-1);
        printf("%c", A[i-1]);
    }
    else if (d[i][j] == 'u')
    {
        print_lcs(A, d, i-1, j);
    }
    else
    {
        print_lcs(A, d, i, j-1);
    }
}

int main(void)
{
    char A[MAX], B[MAX];
    int m, n;
    printf("Enter string A: ");
    scanf("%s", A);
    printf("Enter string B: ");
    scanf("%s", B);
    m = (int)strlen(A);
    n = (int)strlen(B);
    int  c[MAX+1][MAX+1];
    char d[MAX+1][MAX+1];

    for (int i = 0; i <= m; i++)
    {
        c[i][0] = 0;
        d[i][0] = 'h';
    }
    for (int j = 0; j <= n; j++)
    {
        c[0][j] = 0;
        d[0][j] = 'h';
    }

    for (int i = 1; i <= m; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            if (A[i-1] == B[j-1])
            {
                c[i][j] = c[i-1][j-1] + 1;
                d[i][j] = 'd';
            }
            else if (c[i-1][j] >= c[i][j-1])
            {
                c[i][j] = c[i-1][j];
                d[i][j] = 'u';
            }
            else
            {
                c[i][j] = c[i][j-1];
                d[i][j] = 's';
            }
        }
    }

    printf("Cost matrix (value(dir)):\n");
    for (int i = 0; i <= m; ++i)
    {
        for (int j = 0; j <= n; ++j)
        {
            printf("%2d(%c) ", c[i][j], d[i][j]);
        }
        printf("\n");
    }

    printf("\nFinal cost (Length of LCS) = %d\n", c[m][n]);

    // print LCS
    printf("LCS = ");
    print_lcs(A, d, m, n);
    printf("\n");
    return 0;
}