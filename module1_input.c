/* Module 1: Transaction Input
   Algorithm: 1. Start  2. Read ID, amount, date, time, location code
              3. Compute amount minus limit  4. Print receipt  5. Stop
   Flowchart: Start -> Input -> Process -> Output -> Stop            */
#include <stdio.h>
#define LIMIT 50000.0

int main(void)
{
    int id, day, month, year, hour, minute, location;
    float amount, difference;

    printf("Customer ID: ");
    scanf("%d", &id);
    printf("Amount (Rs): ");
    scanf("%f", &amount);
    printf("Date (dd/mm/yyyy): ");
    scanf("%d/%d/%d", &day, &month, &year);
    printf("Time (hh:mm): ");
    scanf("%d:%d", &hour, &minute);
    printf("Location code (1-Bengaluru 2-Mysuru 3-Delhi 4-Mumbai): ");
    scanf("%d", &location);

    difference = amount - LIMIT;

    printf("\n----- TRANSACTION RECEIPT -----\n");
    printf("Customer ID   : %d\n", id);
    printf("Amount        : Rs %.2f\n", amount);
    printf("Date and time : %02d/%02d/%d %02d:%02d\n", day, month, year, hour, minute);
    printf("Location code : %d\n", location);
    printf("Amount - limit: Rs %.2f (positive means over limit)\n", difference);
    return 0;
}
