/* Module 3: Modular version with user-defined functions, scope and recursion */
#include <stdio.h>
#include <stdlib.h>
#define LIMIT 50000.0
#define HOME 1

int flagged = 0;                                 /* global scope */

void stopInput(void);
int readCount(void);
float readHistory(int n);
int checkAmount(float amount);
int checkFrequency(int date, int now, int prevDate, int prevTime);
int checkPattern(float amount, float average);
int checkLocation(int location);
void report(int score);

int main(void)
{
    int past, n, i, day, month, year, hour, minute, location;
    int date, now, prevDate = 0, prevTime = 0, score;
    float amount, average;

    printf("Past transactions - ");
    past = readCount();
    average = readHistory(past) / past;
    printf("New transactions - ");
    n = readCount();

    for (i = 1; i <= n; i++) {
        printf("\nAmount dd/mm/yyyy hh:mm code(1-4): ");
        if (scanf("%f %d/%d/%d %d:%d %d", &amount, &day, &month, &year,
                  &hour, &minute, &location) != 7 || amount <= 0) stopInput();
        date = year * 10000 + month * 100 + day;
        now = hour * 60 + minute;

        score = checkAmount(amount)
              + checkFrequency(date, now, prevDate, prevTime)
              + checkPattern(amount, average)
              + checkLocation(location);
        report(score);

        prevDate = date;
        prevTime = now;
    }
    printf("\nTotal %d, Suspicious %d, Normal %d\n", n, flagged, n - flagged);
    return 0;
}

void stopInput(void) { printf("Invalid input\n"); exit(1); }

int readCount(void)
{
    int n;                                       /* local scope */
    printf("how many? ");
    if (scanf("%d", &n) != 1 || n < 1) stopInput();
    return n;
}

float readHistory(int n)                         /* recursive sum */
{
    float amount;
    if (n == 0) return 0;                        /* base case */
    printf("Past amount: ");
    if (scanf("%f", &amount) != 1 || amount <= 0) stopInput();
    return amount + readHistory(n - 1);
}

int checkAmount(float amount)
{
    if (amount <= LIMIT) return 0;
    printf("- High amount\n");
    return 40;
}

int checkFrequency(int date, int now, int prevDate, int prevTime)
{
    if (date != prevDate || now < prevTime || now - prevTime > 10) return 0;
    printf("- Within 10 minutes of last one\n");
    return 30;
}

int checkPattern(float amount, float average)
{
    if (amount <= 3 * average) return 0;
    printf("- Unusual spending\n");
    return 30;
}

int checkLocation(int location)
{
    if (location == HOME) return 0;
    printf("- Away from home location\n");
    return 10;
}

void report(int score)
{
    printf("Risk score %d: %s\n", score, score >= 50 ? "SUSPICIOUS" : "NORMAL");
    if (score >= 50) flagged++;
}
