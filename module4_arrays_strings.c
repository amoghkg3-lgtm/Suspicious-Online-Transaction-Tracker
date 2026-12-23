/* Module 4: Stores all transactions in arrays and strings, then reports */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 20
#define LIMIT 50000.0

void stopInput(void) { printf("Invalid input\n"); exit(1); }

int readCount(void)
{
    int n;
    printf("how many (1-%d)? ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) stopInput();  /* index range */
    return n;
}

float average(float a[], int n)                  /* whole array */
{
    int i;
    float sum = 0;
    for (i = 0; i < n; i++) sum += a[i];
    return sum / n;
}

int sameText(char a[], char b[])
{
    int i = 0;
    while (a[i] != '\0' && a[i] == b[i]) i++;
    return a[i] == b[i];
}

int isQuick(int t[][5], int i)                   /* 2-D array: d m y h min */
{
    int gap;
    if (i == 0 || t[i][0] != t[i-1][0] || t[i][1] != t[i-1][1]
               || t[i][2] != t[i-1][2]) return 0;
    gap = (t[i][3] * 60 + t[i][4]) - (t[i-1][3] * 60 + t[i-1][4]);
    return gap >= 0 && gap <= 10;
}

int main(void)
{
    char id[11], home[20], place[MAX][20], reason[MAX][100];
    float history[MAX], amount[MAX], avg;
    int when[MAX][5], score[MAX], past, n, i, flagged = 0;

    printf("Customer ID: ");
    if (scanf("%10s", id) != 1 || strlen(id) < 4) stopInput();
    printf("Home city (one word): ");
    if (scanf("%19s", home) != 1) stopInput();
    printf("Past transactions, ");
    past = readCount();
    for (i = 0; i < past; i++) {
        printf("Past amount: ");
        if (scanf("%f", &history[i]) != 1 || history[i] <= 0) stopInput();
    }
    avg = average(history, past);
    printf("New transactions, ");
    n = readCount();

    for (i = 0; i < n; i++) {
        printf("Amount dd/mm/yyyy hh:mm city: ");
        if (scanf("%f %d/%d/%d %d:%d %19s", &amount[i], &when[i][0], &when[i][1],
                  &when[i][2], &when[i][3], &when[i][4], place[i]) != 7
            || amount[i] <= 0) stopInput();

        score[i] = 0;
        strcpy(reason[i], "");
        if (amount[i] > LIMIT) { score[i] += 40; strcat(reason[i], "HighAmount "); }
        if (isQuick(when, i))  { score[i] += 30; strcat(reason[i], "Frequent "); }
        if (amount[i] > 3 * avg) { score[i] += 30; strcat(reason[i], "UnusualSpend "); }
        if (!sameText(place[i], home)) { score[i] += 10; strcat(reason[i], "NewLocation "); }
    }

    printf("\n===== REPORT for %s =====\n", id);
    for (i = 0; i < n; i++) {
        if (score[i] >= 50) flagged++;
        printf("%d. Rs %.2f %s score %d %s\n   Reasons: %s\n", i + 1, amount[i],
               place[i], score[i], score[i] >= 50 ? "SUSPICIOUS" : "NORMAL",
               strlen(reason[i]) ? reason[i] : "None");
    }
    printf("Suspicious %d, Normal %d\n", flagged, n - flagged);
    return 0;
}
