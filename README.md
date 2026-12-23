# Suspicious-Online-Transaction-Tracker
 1. Problem Identification, Uniqueness & Analysis
1.1 Real-world context and problem statement (who faces this problem, and why does it matter?):
4. Suspicious Online Transaction Detection System
Develop a system that analyses transaction amount, frequency and unusual spending patterns to flag potentially suspicious transactions
 1.2 Existing/manual approach and its limitation (if applicable):
Currently suspicious transactions are identified through manual checking and basic monitoring systems. This process is time-consuming, may cause human errors, and can miss unusual transactions.
1.3 Objectives of the proposed C application (measurable objectives):
1.	Analyse transaction amounts.
2.	Monitor transaction frequency.
3.	Detect unusual spending patterns.
4.	Identify suspicious transactions.
5.	Display transaction status.
1.4 Scope and boundaries (included and excluded features):
   Included:
1.	Enter and analyse transaction details.
2.	Check transaction amount and frequency.
3.	Detect unusual spending patterns.
4.	Flag suspicious transactions.
  Excluded:
1.	Real-time bank connectivity.
2.	Actual money transfers.
3.	Automatic fraud prevention.
4.	Online database integration.

Inputs	Processing / business rules	Expected outputs
Customer ID (text), home city (text), past amounts (float), amount (float), date and time (integers), city (text), payment mode (C/U), card digits or UPI ID	Amount > Rs 50,000: +40. Same date and within 10 minutes of previous: +30. Amount > 3 x past average: +30. Not home city: +10. Score >= 50 is suspicious. Up to 20 entries.	Score, NORMAL or SUSPICIOUS status, reasons, and count of each
1.5 Uniqueness / distinguishing feature compared with common examples:
1.	Analyses both transaction amount and frequency.
2.	Detects unusual spending patterns.
3.	Uses multiple conditions to identify suspicious transactions.
4.	Provides simple and quick fraud alerts using C programming.
1.6 Assumptions, constraints and initial validation rules:
Assumptions:
1.	Transaction details are entered correctly.
2.	Predefined limits are used for detection.
Constraints:
1.	Works only with user-entered data.
2.	No real-time bank connection.
Validation Rules:
1.	Transaction amount must be positive.
2.	Transaction count must be valid.
3.	Empty or invalid inputs are not accepted.

2. Module 1 — Algorithm, Flowchart & Basic C Constructs

A. Specific objective / functionality delivered in this stage:
Read one transaction (customer ID, amount, date, time and location code) and print a receipt showing how far the amount is from the Rs 50,000 limit.
B. Algorithm steps and flowchart references:
1. Start.
2. Read customer ID, amount, date, time and location code.
3. Compute difference = amount - LIMIT.
4. Print the receipt.
5. Stop. (Flowchart: Figure 1)
 
Figure 1: Module 1 flowchart
C. Data dictionary (variable / type / purpose / constraints):
Variable	Type	Purpose	Constraint
id	int	Customer ID	Positive
amount	float	Transaction amount	Positive
day, month, year	int	Date	dd/mm/yyyy
hour, minute	int	Time	24-hour
location	int	City code	1 to 4
difference	float	amount - LIMIT	May be negative
LIMIT	named constant	Amount limit	50000.0

D. Changes relative to the previous stage (new, modified, retained):
New: first version with input, one arithmetic calculation and formatted output.
Modified / retained: not applicable, as this is the first stage. No decisions are made yet.
Evidence item	Insert content / file name / page reference
Algorithm / flowchart / design diagram	Figure 1 and section B
C source code listing (with comments)	module1.c (listing follows this table)
Compile / run command or IDE details	gcc -std=c99 -Wall module1.c -o module1, then ./module1 (GCC, Linux)
Screenshot or text of actual output	Input: 101 60000 21/12/2026 10:00 1
Output:
Date (dd/mm/yyyy): Time (hh:mm): Location code (1-Bengaluru 2-Mysuru 3-Delhi 4-Mumbai): 
----- TRANSACTION RECEIPT -----
Customer ID   : 101
Rs 60000.00
Date and time : 21/12/2026 10:00
Location code : 1
Rs 10000.00 (positive means over limit)
Observed issue and correction	A negative amount is accepted because this stage has no selection statements. Corrected in Module 2.
Stage validation	Expected result	Actual result	Pass / Fail
Normal input	Receipt, difference 10000.00	As expected: difference 10000.00	Pass
Boundary / invalid input	-500 rejected	Accepted; difference -50500.00	Fail
Code listing: module1.c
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
Stage checkpoint: ☐ Demonstrated to faculty   ☐ Corrections requested   ☐ Accepted
Faculty initials/date: ____________________ 
3. Module 2 — Decision Making & Iterative Constructs
Version: V2    Date completed: _______________    Team members involved: K G AMOGH 
Expected evidence: Describe the feature added using selection and repetition. Explain decision conditions, loop condition/update, validation and termination. Preserve V1 functionality. A. Specific objective / functionality delivered in this stage:
Check several transactions for high amount, frequency, unusual spending and new location, then give a risk score and status.
B. Selection logic / decision table:
Condition	Points	Construct
amt > 50000	40	if
Same date and gap of 0 to 10 minutes	30	if with &&
amt > 3 x average	30	if
loc is 2, 3 or 4	10	switch
score >= 50	SUSPICIOUS, else NORMAL	conditional operator

Flowchart: Figure 2.
 
Figure 2: Module 2 flowchart
C. Loop design, example iteration and boundary conditions:
A for loop from i = 0 while i < past adds the past amounts; (float) past performs explicit type conversion for the average.
A second for loop from i = 0 while i < n processes each new transaction and updates the previous date and time. It ends after n transactions, or at once on invalid input.
Example: average 1500. Rs 60,000 in Delhi, 5 minutes after the previous one, scores 40 + 30 + 30 + 10 = 110.
Boundaries: exactly Rs 50,000 and exactly 3 x average add no points; a gap of exactly 10 minutes counts as frequent.
D. Changes relative to the previous stage (new, modified, retained):
New: selection, loops, type conversion, risk score and input checks.
Modified: one transaction became n transactions; the receipt is now one line.
Retained: customer ID, amount, date, time, location code and the Rs 50,000 limit.
Evidence item	Insert content / file name / page reference
Algorithm / flowchart / design diagram	Figure 2 and section B
C source code listing (with comments)	module2.c (listing follows this table)
Compile / run command or IDE details	gcc -std=c99 -Wall module2.c -o module2, then ./module2 (GCC, Linux)
Screenshot or text of actual output	Input: 101 2 1000 2000 2 500 21/12/2026 10:00 1 60000 21/12/2026 10:05 3
Output:
Customer 101: Rs 500.00 on 21/12/2026 10:00
Score 0: NORMAL

Customer 101: Rs 60000.00 on 21/12/2026 10:05
- High amount
- Frequent
- Unusual spending
- New location: Delhi
Score 110: SUSPICIOUS
Suspicious 1, Normal 1
Observed issue and correction	The first short version accepted -500 and marked it NORMAL. Added checks on amount, counts, date and time; retested and it now prints Invalid input.
Stage validation	Expected result	Actual result	Pass / Fail
Normal input	Second transaction score 110, SUSPICIOUS	Score 110, SUSPICIOUS	Pass
Boundary / invalid input	-500 rejected	Invalid input	Pass
Code listing: module2.c
/* Module 2: selection, loops, type conversion */
#include <stdio.h>

int main(void)
{
    int id, past, n, i, d, m, y, h, min, loc, date, now, pDate = 0, pTime = 0, score, flag = 0;
    float amt, total = 0, avg;

    printf("Customer ID: ");
    if (scanf("%d", &id) != 1 || id <= 0) { printf("Invalid input\n"); return 1; }
    printf("No. of past transactions and amounts: ");
    if (scanf("%d", &past) != 1 || past < 1) { printf("Invalid input\n"); return 1; }
    for (i = 0; i < past; i++) {
        if (scanf("%f", &amt) != 1 || amt <= 0) { printf("Invalid input\n"); return 1; }
        total += amt;
    }
    avg = total / (float) past;

    printf("No. of new transactions: ");
    if (scanf("%d", &n) != 1 || n < 1) { printf("Invalid input\n"); return 1; }
    for (i = 0; i < n; i++) {
        printf("Amount dd/mm/yyyy hh:mm code(1-4): ");
        if (scanf("%f %d/%d/%d %d:%d %d", &amt, &d, &m, &y, &h, &min, &loc) != 7
            || amt <= 0 || d < 1 || d > 31 || m < 1 || m > 12
            || h < 0 || h > 23 || min < 0 || min > 59 || loc < 1 || loc > 4) { printf("Invalid input\n"); return 1; }
        printf("\nCustomer %d: Rs %.2f on %02d/%02d/%d %02d:%02d\n", id, amt, d, m, y, h, min);
        date = y * 10000 + m * 100 + d;
        now = h * 60 + min;
        score = 0;

        if (amt > 50000) { score += 40; printf("- High amount\n"); }
        if (date == pDate && now >= pTime && now - pTime <= 10) { score += 30; printf("- Frequent\n"); }
        if (amt > 3 * avg) { score += 30; printf("- Unusual spending\n"); }
        switch (loc) {
            case 1:  break;                              /* home city */
            case 2:  score += 10; printf("- New location: Mysuru\n"); break;
            case 3:  score += 10; printf("- New location: Delhi\n");  break;
            default: score += 10; printf("- New location: Mumbai\n");
        }

        printf("Score %d: %s\n", score, score >= 50 ? "SUSPICIOUS" : "NORMAL");
        if (score >= 50) flag++;
        pDate = date;
        pTime = now;
    }
    printf("Suspicious %d, Normal %d\n", flag, n - flag);
    return 0;
}
Stage checkpoint: ☐ Demonstrated to faculty   ☐ Corrections requested   ☐ Accepted
Faculty initials/date: ____________________ 
4. Module 3 — Functions, Modular Programming & Recursion

Expected evidence: Refactor the existing code into meaningful functions. Describe declarations, definitions, parameters, return values and scope. Apply recursion only if it naturally fits, otherwise record justification.
A. Specific objective / functionality delivered in this stage:
Organise the checks into functions and use recursion to total the past amounts.
B. Function decomposition and call flow:
main() -> readPast(n) -> readPast(n - 1) ... -> readPast(0)
main() -> loop -> check() once for each of the four rules
readPast() and main() -> stop() when input is invalid
Flowchart: Figure 3.
 
Figure 3: Module 3 flowchart
C. Function interface table / scope / recursion rationale:
Function	Parameters	Returns	Purpose
main	none	int	Controls input and output
stop	none	void	Reports invalid input and exits
readPast	int n	float	Recursively reads and adds n amounts
check	int condition, int points, char code	void	Adds points and prints the rule letter

Scope: score is global so check() can update it; amt, date and the other variables are local to their functions.
Recursion fits the sum: total of n amounts = one amount + total of the remaining n - 1, with n = 0 as the base case.
Rule letters: A amount, F frequency, P spending pattern, L location.
D. Changes relative to the previous stage (new, modified, retained):
New: stop(), readPast() and check() with declarations; recursion.
Modified: repeated if blocks became calls to check(); city names from the switch were replaced by the letter L.
Retained: all four rules, the threshold of 50 and input checks.
Evidence item	Insert content / file name / page reference
Algorithm / flowchart / design diagram	Figure 3 and section B
C source code listing (with comments)	module3.c (listing follows this table)
Compile / run command or IDE details	gcc -std=c99 -Wall module3.c -o module3, then ./module3 (GCC, Linux)
Screenshot or text of actual output	Input: 101 2 1000 2000 2 500 21/12/2026 10:00 1 60000 21/12/2026 10:05 3
Output:
Customer 101: Rs 500.00 on 21/12/2026 10:00
Score 0: NORMAL

Customer 101: Rs 60000.00 on 21/12/2026 10:05
- Rule A failed
- Rule F failed
- Rule P failed
- Rule L failed
Score 110: SUSPICIOUS
Suspicious 1, Normal 1
Observed issue and correction	The first short version accepted -500 and marked it NORMAL. Added checks on amount, counts, date and time; retested and it now prints Invalid input.
Stage validation	Expected result	Actual result	Pass / Fail
Normal input	Second transaction score 110, SUSPICIOUS	Score 110, SUSPICIOUS	Pass
Boundary / invalid input	-500 rejected	Invalid input	Pass
Code listing: module3.c
/* Module 3: functions, scope, recursion */
#include <stdio.h>
#include <stdlib.h>

int score;                                              /* global */

void stop(void);                                        /* declarations */
float readPast(int n);
void check(int condition, int points, char code);

void stop(void) { printf("Invalid input\n"); exit(1); }

float readPast(int n)                                   /* recursive sum */
{
    float amt;
    if (n == 0) return 0;
    if (scanf("%f", &amt) != 1 || amt <= 0) stop();
    return amt + readPast(n - 1);
}

void check(int condition, int points, char code)
{
    if (condition) { score += points; printf("- Rule %c failed\n", code); }
}

int main(void)
{
    int id, past, n, i, d, m, y, h, min, loc, date, now, pDate = 0, pTime = 0, flag = 0;
    float amt, avg;

    printf("Customer ID: ");
    if (scanf("%d", &id) != 1 || id <= 0) stop();
    printf("No. of past transactions and amounts: ");
    if (scanf("%d", &past) != 1 || past < 1) stop();
    avg = readPast(past) / past;

    printf("No. of new transactions: ");
    if (scanf("%d", &n) != 1 || n < 1) stop();
    for (i = 0; i < n; i++) {
        printf("Amount dd/mm/yyyy hh:mm code(1-4): ");
        if (scanf("%f %d/%d/%d %d:%d %d", &amt, &d, &m, &y, &h, &min, &loc) != 7
            || amt <= 0 || d < 1 || d > 31 || m < 1 || m > 12
            || h < 0 || h > 23 || min < 0 || min > 59 || loc < 1 || loc > 4) stop();
        printf("\nCustomer %d: Rs %.2f on %02d/%02d/%d %02d:%02d\n", id, amt, d, m, y, h, min);
        date = y * 10000 + m * 100 + d;
        now = h * 60 + min;
        score = 0;

        check(amt > 50000, 40, 'A');                    /* amount */
        check(date == pDate && now >= pTime && now - pTime <= 10, 30, 'F');
        check(amt > 3 * avg, 30, 'P');                  /* pattern */
        check(loc != 1, 10, 'L');                       /* location */

        printf("Score %d: %s\n", score, score >= 50 ? "SUSPICIOUS" : "NORMAL");
        if (score >= 50) flag++;
        pDate = date;
        pTime = now;
    }
    printf("Suspicious %d, Normal %d\n", flag, n - flag);
    return 0;
}
Stage checkpoint: ☐ Demonstrated to faculty   ☐ Corrections requested   ☐ Accepted
Faculty initials/date: ____________________ 
5. Module 4 — Arrays & Strings

Expected evidence: Show where a collection or text-processing need arises. Explain array dimensions, indices/bounds, array passing and/or string storage/manipulation chosen for the scenario.
A. Specific objective / functionality delivered in this stage:
Store up to 20 transactions, use city names as strings, and print a report with reasons after all input.
B. Data organization and operations:
Array	Size	Holds
past, amt	[20] float	Past and new amounts
t	[20][5] int	Day, month, year, hour, minute
city	[20][20] char	City of each transaction
why	[20][60] char	Reason text
score	[20] int	Risk score
id, home	[11], [20] char	Customer ID and home city

average() receives the whole past array, quick() receives the 2-D time array, and same() compares two strings. strlen, strcpy and strcat check length, initialise and join the text.
Flowchart: Figure 4.
 
Figure 4: Module 4 flowchart
C. Array/string edge cases and bounds checking:
Both counts must be from 1 to 20 before any array is filled.
quick() returns 0 for the first transaction, so index i - 1 is never negative.
%10s and %19s limit string input so the buffers do not overflow; the ID needs at least 4 characters.
All four reasons together need fewer than 60 characters.
D. Changes relative to the previous stage (new, modified, retained):
New: 1-D and 2-D arrays, city names, reason strings and a final report.
Modified: location code became city name; past amounts are stored in an array instead of summed recursively; check() and readPast() were replaced by average(), quick(), same() and valid().
Retained: scoring rules, threshold and validation.
Evidence item	Insert content / file name / page reference
Algorithm / flowchart / design diagram	Figure 4 and section B
C source code listing (with comments)	module4.c (listing follows this table)
Compile / run command or IDE details	gcc -std=c99 -Wall module4.c -o module4, then ./module4 (GCC, Linux)
Screenshot or text of actual output	Input: C101 Bengaluru 2 1000 2000 2 500 21/12/2026 10:00 Bengaluru 60000 21/12/2026 10:05 Delhi
Output:
REPORT for C101
500.00 Bengaluru 0 NORMAL None
60000.00 Delhi 110 SUSPICIOUS HighAmount Frequent UnusualSpend NewLocation
Observed issue and correction	The first short version accepted -500 and marked it NORMAL. Added checks on amount, counts, date and time; retested and it now prints Invalid input.
Stage validation	Expected result	Actual result	Pass / Fail
Normal input	Second transaction score 110, SUSPICIOUS	Score 110, SUSPICIOUS	Pass
Boundary / invalid input	-500 rejected	Invalid input	Pass
Code listing: module4.c
/* Module 4: arrays, 2-D arrays, strings (up to 20 entries) */
#include <stdio.h>
#include <string.h>

float average(float a[], int n)
{
    int i;
    float sum = 0;
    for (i = 0; i < n; i++) sum += a[i];
    return sum / n;
}

int same(char a[], char b[])
{
    int i = 0;
    while (a[i] && a[i] == b[i]) i++;
    return a[i] == b[i];
}

int quick(int t[][5], int i)                            /* d m y h min */
{
    int gap;
    if (i == 0 || t[i][0] != t[i-1][0] || t[i][1] != t[i-1][1] || t[i][2] != t[i-1][2]) return 0;
    gap = t[i][3] * 60 + t[i][4] - t[i-1][3] * 60 - t[i-1][4];
    return gap >= 0 && gap <= 10;
}

int valid(float a, int d, int m, int h, int min)
{
    return a > 0 && d >= 1 && d <= 31 && m >= 1 && m <= 12
        && h >= 0 && h <= 23 && min >= 0 && min <= 59;
}

int main(void)
{
    char id[11], home[20], city[20][20], why[20][60];
    float past[20], amt[20], avg;
    int t[20][5], score[20], p, n, i;

    printf("ID, home city: ");
    if (scanf("%10s %19s", id, home) != 2 || strlen(id) < 4) { printf("Invalid input\n"); return 1; }
    printf("No. of past transactions and amounts: ");
    if (scanf("%d", &p) != 1 || p < 1 || p > 20) { printf("Invalid input\n"); return 1; }
    for (i = 0; i < p; i++)
        if (scanf("%f", &past[i]) != 1 || past[i] <= 0) { printf("Invalid input\n"); return 1; }
    avg = average(past, p);

    printf("No. of new transactions: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 20) { printf("Invalid input\n"); return 1; }
    for (i = 0; i < n; i++) {
        printf("Amount dd/mm/yyyy hh:mm city: ");
        if (scanf("%f %d/%d/%d %d:%d %19s", &amt[i], &t[i][0], &t[i][1], &t[i][2],
                  &t[i][3], &t[i][4], city[i]) != 7
            || !valid(amt[i], t[i][0], t[i][1], t[i][3], t[i][4])) { printf("Invalid input\n"); return 1; }
        score[i] = 0;
        strcpy(why[i], "");
        if (amt[i] > 50000)     { score[i] += 40; strcat(why[i], "HighAmount "); }
        if (quick(t, i))        { score[i] += 30; strcat(why[i], "Frequent "); }
        if (amt[i] > 3 * avg)   { score[i] += 30; strcat(why[i], "UnusualSpend "); }
        if (!same(city[i], home)) { score[i] += 10; strcat(why[i], "NewLocation "); }
    }

    printf("\nREPORT for %s\n", id);
    for (i = 0; i < n; i++)
        printf("%.2f %s %d %s %s\n", amt[i], city[i], score[i],
               score[i] >= 50 ? "SUSPICIOUS" : "NORMAL", strlen(why[i]) ? why[i] : "None");
    return 0;
}
Stage checkpoint: ☐ Demonstrated to faculty   ☐ Corrections requested   ☐ Accepted
Faculty initials/date: ____________________ 
6. Module 5 — Pointers, Structures / typedef / Unions

Expected evidence: Describe the final data representation and efficient access using pointers and structures/typedef and, if suitable, unions. Explain pointer initialization/use and member access. Integrate prior features.
A. Specific objective / functionality delivered in this stage:
Represent each transaction as a structure, access records through pointers, and record card or UPI payment details with a union.
B. Structure/type definitions and pointer usage:
Type	Members	Use
When (struct)	d, m, y, h, min	Date and time
Payment (union)	card, upi[30]	One payment detail
Txn (struct)	amt, when, city, mode, why, pay, score	One complete transaction

Pointer t starts at list and moves with t++. Members are accessed with ->. add() changes the record through its pointer, quick() takes const pointers to the current and previous records, and same() walks two strings with pointers.
Flowchart: Figure 5.
 
Figure 5: Module 5 flowchart
C. Justification of data model / safe access:
A structure keeps all details of one transaction together. A union suits payment details because only card or UPI applies, and mode records which member is valid.
t - 1 is used only when t > list. The loop stops at list + n, and n is at most 20. const prevents accidental changes in same() and quick().
D. Changes relative to the previous stage (new, modified, retained):
New: typedef, nested structure, union, pointers and payment mode.
Modified: parallel arrays became an array of Txn structures.
Retained: all scoring rules, report with reasons and validation; totals are not printed in this short version.
Evidence item	Insert content	
Algorithm / flowchart / design diagram	Figure 5 and section B	
C source code listing (with comments)	module5.c (listing follows this table)	
Compile / run command or IDE details	gcc -std=c99 -Wall module5.c -o module5, then ./module5 (GCC, Linux)	
Screenshot or text of actual output	Input: C101 Bengaluru 2 1000 2000 2 500 21/12/2026 10:00 Bengaluru C 1234 60000 21/12/2026 10:05 Delhi U a@upi
Output:
REPORT for C101
500.00 Bengaluru Card 1234 0 NORMAL None
60000.00 Delhi UPI a@upi 110 SUSPICIOUS HighAmount Frequent UnusualSpend NewLocation	
Observed issue and correction	The first short version accepted -500 and marked it NORMAL. Added checks on amount, counts, date and time; retested and it now prints Invalid input.	
Stage validation	Expected result	Actual result	Pass / Fail
Normal input	Second transaction score 110, SUSPICIOUS	Score 110, SUSPICIOUS	Pass
Boundary / invalid input	-500 rejected	Invalid input	Pass
Code listing: module5.c
/* Module 5: pointers, typedef, structures, union (up to 20 entries) */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct { int d, m, y, h, min; } When;
typedef union  { int card; char upi[30]; } Payment;
typedef struct {
    float amt;
    When when;
    char city[20], mode, why[60];
    Payment pay;
    int score;
} Txn;

void stop(void) { printf("Invalid input\n"); exit(1); }

int valid(const Txn *t)
{
    return t->amt > 0 && t->when.d >= 1 && t->when.d <= 31
        && t->when.m >= 1 && t->when.m <= 12 && t->when.h >= 0 && t->when.h <= 23
        && t->when.min >= 0 && t->when.min <= 59
        && (t->mode == 'C' || t->mode == 'U');
}

int same(const char *a, const char *b)
{
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}

void add(Txn *t, int points, const char *why)
{
    t->score += points;
    strcat(t->why, why);
}

int quick(const Txn *a, const Txn *b)
{
    int gap = a->when.h * 60 + a->when.min - b->when.h * 60 - b->when.min;
    return a->when.d == b->when.d && a->when.m == b->when.m
        && a->when.y == b->when.y && gap >= 0 && gap <= 10;
}

int main(void)
{
    char id[11], home[20];
    float x, sum = 0;
    int p, n, i;
    Txn list[20], *t;

    printf("ID, home city: ");
    if (scanf("%10s %19s", id, home) != 2 || strlen(id) < 4) stop();
    printf("No. of past transactions and amounts: ");
    if (scanf("%d", &p) != 1 || p < 1 || p > 20) stop();
    for (i = 0; i < p; i++) {
        if (scanf("%f", &x) != 1 || x <= 0) stop();
        sum += x;
    }

    printf("No. of new transactions: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 20) stop();
    for (t = list; t < list + n; t++) {
        printf("Amount dd/mm/yyyy hh:mm city mode(C/U): ");
        if (scanf("%f %d/%d/%d %d:%d %19s %c", &t->amt, &t->when.d, &t->when.m,
                  &t->when.y, &t->when.h, &t->when.min, t->city, &t->mode) != 8
            || !valid(t)) stop();
        printf("Card last 4 digits or UPI ID: ");
        if (t->mode == 'C') { if (scanf("%d", &t->pay.card) != 1) stop(); }
        else if (scanf("%29s", t->pay.upi) != 1) stop();

        t->score = 0;
        strcpy(t->why, "");
        if (t->amt > 50000) add(t, 40, "HighAmount ");
        if (t > list && quick(t, t - 1)) add(t, 30, "Frequent ");
        if (t->amt > 3 * sum / p) add(t, 30, "UnusualSpend ");
        if (!same(t->city, home)) add(t, 10, "NewLocation ");
    }

    printf("\nREPORT for %s\n", id);
    for (t = list; t < list + n; t++) {
        printf("%.2f %s ", t->amt, t->city);
        if (t->mode == 'C') printf("Card %04d ", t->pay.card);
        else printf("UPI %s ", t->pay.upi);
        printf("%d %s %s\n", t->score, t->score >= 50 ? "SUSPICIOUS" : "NORMAL",
               strlen(t->why) ? t->why : "None");
    }
    return 0;
}
Stage checkpoint: ☐ Demonstrated to faculty   ☐ Corrections requested   ☐ Accepted
Faculty initials/date: ____________________ 
7. Final Integration, Testing, Debugging & Program Quality
7.1 Final application overview and integrated feature list:
module5.c is the final application. It takes customer and past spending details, reads up to 20 transactions with card or UPI information, applies the amount, frequency, pattern and location rules, and prints each score, status and reason.
7.2 Final program control flow / function call tree / data flow:
main() -> read customer -> loop [read Txn -> valid() -> add() / quick() / same()] -> report
valid() and main() call stop() on invalid input. Data flow: input -> Txn list[20] -> score and reasons -> report. See Figure 5.
Test ID	Feature & test purpose	Input / conditions	Expected output	Actual output	Pass / Fail
T1	Normal transaction	C101 Bengaluru 2 1000 2000 1 500 21/12/2026 10:00 Bengaluru C 1234	0 NORMAL	500.00 Bengaluru Card 1234 0 NORMAL None	Pass
T2	High amount only	C101 Bengaluru 1 30000 1 60000 21/12/2026 10:00 Bengaluru C 1234	40 NORMAL	60000.00 Bengaluru Card 1234 40 NORMAL HighAmount	Pass
T3	Boundary: 50000 and 10-minute gap	C101 Bengaluru 1 30000 2 50000 21/12/2026 10:00 Bengaluru C 1234 50000 21/12/2026 10:10 Bengaluru C 1234	Last: 30 NORMAL	50000.00 Bengaluru Card 1234 0 NORMAL None
50000.00 Bengaluru Card 1234 30 NORMAL Frequent	Pass
T4	Integration of all rules	C101 Bengaluru 2 1000 2000 2 500 21/12/2026 10:00 Bengaluru C 1234 60000 21/12/2026 10:05 Delhi U a@upi	110 SUSPICIOUS	500.00 Bengaluru Card 1234 0 NORMAL None
60000.00 Delhi UPI a@upi 110 SUSPICIOUS HighAmount Frequent UnusualSpend NewLocation	Pass
T5	Invalid: negative amount	C101 Bengaluru 2 1000 2000 1 -500 21/12/2026 10:00 Bengaluru C 1234	Invalid input	Invalid input	Pass
T6	Invalid: 21 transactions	C101 Bengaluru 1 1000 21	Invalid input	Invalid input	Pass
Include normal, boundary and invalid-input cases, plus at least one integration test covering multiple module features.
7.3 Debugging and revision log
Date / version	Fault or 
symptom	Root cause	Change made	Retest evidence
V2	Negative amount accepted	No input checks	Added range and scanf checks	-500 gives Invalid input
V3	Same fault in function version	No checks in readPast() or main()	Added stop() and checks	-500 gives Invalid input
V4	Negative amount appeared in report	Array input not validated	Added valid() and count checks	-500 gives Invalid input
V5	Same fault in structure version	Structure fields not validated	Added valid() for Txn and mode	T5 and T6 pass
7.4 Code-quality self-review
☒ Compiles without errors   ☐ Meaningful identifiers   ☒ Clear comments   ☒ Functions are cohesive 
☒ Input validated   ☒ Array bounds considered   ☒ Pointers safely used   ☐ No obvious unused code
7.5 Known limitations and possible future improvements:
Limitations: data is lost when the program ends; transactions must be typed in time order; a gap across midnight is not detected; dates are only range checked (31/02 is accepted); city names are one word and case-sensitive; card digits are not length checked; limits are fixed in the code.
Improvements: save history to a file, compare full date and time, check dates properly, and let the user set limits.
Submit all source files needed to compile and reproduce the results. Document any necessary build instructions or dependencies.
8. Individual Contribution, Demonstration & Viva
Member / USN	Modules / tasks personally completed	Evidence (commits, files, functions, tests)	Contribution %
K G AMOGH / 26UG1BYBS050-T			
N.A.			
Contribution explanation (specific functions, debugging tasks, tests and documentation responsibilities):
________________________________________________________________________________________________
________________________________________________________________________________________________
Demonstration readiness checklist
☐ I can describe problem inputs/outputs and assumptions.
☐ I can explain the algorithm and flowchart.
☐ I can compile and run the latest program independently.
☐ I can show the evolution from Module 1 to Module 5.
☐ I can justify functions, arrays, strings, pointers and structures used.
☐ I can demonstrate tests, explain a bug fix and predict code behavior.
Student declaration
We declare that this progressive CCA report and submitted source code represent our own work. The versions, screenshots, outputs, tests and contributions reported here are genuine. We understand that each member may be assessed individually during viva.
Student 1 signature / date: ____________________    Student 2 signature / date: ____________________
9. Faculty Evaluation Sheet — As per Course CCA Rubric
Each criterion is scored using the supplied course rubric. Raw total out of 50 is scaled to the 20-mark CCA component.
Assessment criterion	Maximum marks	Marks awarded
Problem identification, uniqueness & analysis	5	
Module 1 — algorithm, flowchart & basic C constructs	5	
Module 2 — decision making & iterative constructs	5	
Module 3 — functions, modular programming & recursion	5	
Module 4 — arrays & strings	5	
Module 5 — pointers, structures / unions	5	
Final integration, testing, debugging & program quality	8	
Progressive technical report & documentation	5	
Demonstration, viva & individual contribution	7	
TOTAL (raw)	50	
CCA marks = raw total × 20 / 50	20	
Faculty remarks / improvement points: ________________________________________________________
__________________________________________________________________________________________________________
Faculty name/signature: ___________________________                                     Date: __________________
