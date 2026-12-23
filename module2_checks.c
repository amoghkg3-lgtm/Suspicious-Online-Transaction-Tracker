/* Module 2: Amount, frequency and pattern checks using selection and loops */
#include <stdio.h>
#define LIMIT 50000.0
#define HOME 1

int main(void)
{
    int past, n, i, day, month, year, hour, minute, location;
    int date, now, prevDate = 0, prevTime = 0, score, flagged = 0;
    float amount, total = 0, average;

    printf("How many past transactions? ");
    if (scanf("%d", &past) != 1 || past < 1) return 1;
    for (i = 1; i <= past; i++) {
        printf("Past amount %d: ", i);
        if (scanf("%f", &amount) != 1 || amount <= 0) return 1;
        total += amount;
    }
    average = total / (float) past;              /* explicit conversion */

    printf("How many new transactions? ");
    if (scanf("%d", &n) != 1 || n < 1) return 1;

    for (i = 1; i <= n; i++) {                   /* enter in time order */
        printf("\nTransaction %d\nAmount dd/mm/yyyy hh:mm code(1-4): ", i);
        if (scanf("%f %d/%d/%d %d:%d %d", &amount, &day, &month, &year,
                  &hour, &minute, &location) != 7 || amount <= 0) return 1;

        date = year * 10000 + month * 100 + day;
        now = hour * 60 + minute;
        score = 0;

        if (amount > LIMIT) { score += 40; printf("- High amount\n"); }
        if (date == prevDate && now - prevTime >= 0 && now - prevTime <= 10) {
            score += 30; printf("- Within 10 minutes of last one\n");
        }
        if (amount > 3 * average) { score += 30; printf("- Unusual spending\n"); }
        if (location != HOME) { score += 10; printf("- Away from home: "); 
            switch (location) {
                case 2:  printf("Mysuru\n"); break;
                case 3:  printf("Delhi\n");  break;
                case 4:  printf("Mumbai\n"); break;
                default: printf("Unknown\n");
            }
        }

        printf("Risk score %d: %s\n", score, score >= 50 ? "SUSPICIOUS" : "NORMAL");
        if (score >= 50) flagged++;
        prevDate = date;
        prevTime = now;
    }
    printf("\nTotal %d, Suspicious %d, Normal %d\n", n, flagged, n - flagged);
    return 0;
}
