/* Module 5: Final system using pointers, typedef, structures and unions */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 20
#define LIMIT 50000.0

typedef struct { int day, month, year; } Date;
typedef struct { int hour, minute; } Time;
typedef union  { int cardLast4; char upi[30]; } Payment;

typedef struct {
    float amount;
    Date date;                                   /* nested structures */
    Time time;
    char city[20];
    char mode;                                   /* C = card, U = UPI */
    Payment pay;
    int score;
    char reason[100];
} Transaction;

typedef struct {
    char id[11], home[20];
    float history[MAX];
    int past;
} Customer;

void stopInput(void) { printf("Invalid input\n"); exit(1); }

int readCount(void)
{
    int n;
    printf("how many (1-%d)? ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) stopInput();
    return n;
}

int sameText(const char *a, const char *b)
{
    while (*a != '\0' && *a == *b) { a++; b++; }
    return *a == *b;
}

float average(const Customer *c)
{
    const float *p;
    float sum = 0;
    for (p = c->history; p < c->history + c->past; p++) sum += *p;
    return sum / c->past;
}

void readTransaction(Transaction *t)
{
    printf("\nAmount dd/mm/yyyy hh:mm city: ");
    if (scanf("%f %d/%d/%d %d:%d %19s", &t->amount, &t->date.day, &t->date.month,
              &t->date.year, &t->time.hour, &t->time.minute, t->city) != 7
        || t->amount <= 0 || t->date.day < 1 || t->date.day > 31
        || t->date.month < 1 || t->date.month > 12
        || t->time.hour < 0 || t->time.hour > 23
        || t->time.minute < 0 || t->time.minute > 59) stopInput();

    printf("Mode (C-card, U-UPI): ");
    if (scanf(" %c", &t->mode) != 1) stopInput();
    if (t->mode == 'C' || t->mode == 'c') {
        printf("Last 4 digits: ");
        if (scanf("%d", &t->pay.cardLast4) != 1) stopInput();
    } else if (t->mode == 'U' || t->mode == 'u') {
        printf("UPI ID: ");
        if (scanf("%29s", t->pay.upi) != 1) stopInput();
    } else stopInput();
}

int isQuick(const Transaction *now, const Transaction *prev)
{
    int gap;
    if (now->date.day != prev->date.day || now->date.month != prev->date.month
        || now->date.year != prev->date.year) return 0;
    gap = (now->time.hour * 60 + now->time.minute)
        - (prev->time.hour * 60 + prev->time.minute);
    return gap >= 0 && gap <= 10;
}

void addRisk(Transaction *t, int points, const char *why)
{
    t->score += points;
    strcat(t->reason, why);
}

void analyse(Transaction *t, const Transaction *prev, const Customer *c)
{
    t->score = 0;
    strcpy(t->reason, "");
    if (t->amount > LIMIT) addRisk(t, 40, "HighAmount ");
    if (prev != NULL && isQuick(t, prev)) addRisk(t, 30, "Frequent ");
    if (t->amount > 3 * average(c)) addRisk(t, 30, "UnusualSpend ");
    if (!sameText(t->city, c->home)) addRisk(t, 10, "NewLocation ");
}

void show(const Transaction *t)
{
    printf("%02d/%02d/%d %02d:%02d Rs %.2f %s ", t->date.day, t->date.month,
           t->date.year, t->time.hour, t->time.minute, t->amount, t->city);
    if (t->mode == 'C' || t->mode == 'c') printf("Card ****%04d\n", t->pay.cardLast4);
    else printf("UPI %s\n", t->pay.upi);
    printf("   Score %d, Reasons: %s\n", t->score,
           strlen(t->reason) ? t->reason : "None");
}

int main(void)
{
    Customer c;
    Transaction list[MAX];
    int n, i, pass, flagged = 0;

    printf("Customer ID: ");
    if (scanf("%10s", c.id) != 1 || strlen(c.id) < 4) stopInput();
    printf("Home city (one word): ");
    if (scanf("%19s", c.home) != 1) stopInput();
    printf("Past transactions, ");
    c.past = readCount();
    for (i = 0; i < c.past; i++) {
        printf("Past amount: ");
        if (scanf("%f", &c.history[i]) != 1 || c.history[i] <= 0) stopInput();
    }
    printf("New transactions, ");
    n = readCount();
    for (i = 0; i < n; i++) {
        readTransaction(&list[i]);
        analyse(&list[i], i > 0 ? &list[i-1] : NULL, &c);
        if (list[i].score >= 50) flagged++;
    }

    printf("\n===== REPORT for %s =====\n", c.id);
    for (pass = 0; pass < 2; pass++) {
        printf("\n--- %s ---\n", pass == 0 ? "NORMAL" : "SUSPICIOUS");
        for (i = 0; i < n; i++)
            if ((list[i].score >= 50) == pass) show(&list[i]);
    }
    printf("\nTotal %d, Suspicious %d, Normal %d\n", n, flagged, n - flagged);
    return 0;
}
