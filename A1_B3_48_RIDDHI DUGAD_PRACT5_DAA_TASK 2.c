#include <stdio.h>
#include <string.h>

#define MAX 100
#define MAXR 1024

int  c[MAX+1][MAX+1];
char results[MAXR][MAX];
int  rcount = 0;
int  target_len = 0;

int exists(char s[]) {
    for (int i = 0; i < rcount; i++)
        if (strcmp(results[i], s) == 0) return 1;
    return 0;
}

void add_result(char s[]) {
    if (!exists(s) && rcount < MAXR) strcpy(results[rcount++], s);
}

void reverse_copy(char in[], int len, char out[]) {
    for (int i = 0; i < len; i++) out[i] = in[len - 1 - i];
    out[len] = '\0';
}

void collect_all(char S[], int i, int j, char buf[], int k) {
    if (i == 0 || j == 0) {
        if (k == target_len) {
            char r[MAX];
            reverse_copy(buf, k, r);
            add_result(r);
        }
        return;
    }

    if (S[i-1] == S[j-1] && i != j && c[i][j] == c[i-1][j-1] + 1) {
        buf[k] = S[i-1];
        collect_all(S, i-1, j-1, buf, k+1);
    }
    if (c[i-1][j] == c[i][j]) collect_all(S, i-1, j, buf, k);
    if (c[i][j-1] == c[i][j]) collect_all(S, i, j-1, buf, k);
}

void sort_results() {
    for (int i = 0; i < rcount; i++)
        for (int j = i + 1; j < rcount; j++)
            if (strcmp(results[i], results[j]) > 0) {
                char t[MAX];
                strcpy(t, results[i]);
                strcpy(results[i], results[j]);
                strcpy(results[j], t);
            }
}

int main(void) {
    char S[MAX];
    int n;

    printf("Enter string S: ");
    scanf("%99s", S);
    n = (int)strlen(S);

    for (int i = 0; i <= n; i++) c[i][0] = 0;
    for (int j = 0; j <= n; j++) c[0][j] = 0;

    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            if (S[i-1] == S[j-1] && i != j)
                c[i][j] = c[i-1][j-1] + 1;
            else
                c[i][j] = (c[i-1][j] >= c[i][j-1]) ? c[i-1][j] : c[i][j-1];

    target_len = c[n][n];

    char buf[MAX];
    collect_all(S, n, n, buf, 0);
    sort_results();

    printf("Length of LRS: %d\n", target_len);
    printf("All LRS of length %d:\n", target_len);
    if (rcount == 0) {
        printf("(none)\n");
    } else {
        for (int i = 0; i < rcount; i++)
            if ((int)strlen(results[i]) == target_len)
                printf("%s\n", results[i]);
    }
    return 0;
}