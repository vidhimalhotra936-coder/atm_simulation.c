/*
 * ============================================================
 *  ATM Simulation in C
 *  Author : Vidhi Malhotra
 *  GitHub : github.com/vidhimalhotra
 *  Description : Simulates a basic ATM — PIN verification,
 *                balance check, deposit, withdraw, and exit.
 *                Demonstrates: arrays, structs, loops,
 *                conditionals, and functions.
 * ============================================================
 */

#include <stdio.h>    /* for printf, scanf */
#include <string.h>   /* for strcmp() — compares two strings */

/* ── DEFINE CONSTANTS ─────────────────────────────────────────
   '#define' creates a named constant. Using names instead of
   raw numbers makes code readable and easy to change later.    */
#define CORRECT_PIN  "1234"    /* the ATM PIN (stored as a string) */
#define MAX_ATTEMPTS  3        /* max wrong PIN tries before lockout */

/* ── FUNCTION DECLARATIONS ────────────────────────────────────*/
void  displayMenu();
void  checkBalance(float balance);
float deposit(float balance);
float withdraw(float balance);
int   verifyPIN();

/* ── MAIN FUNCTION ────────────────────────────────────────────*/
int main() {

    float balance = 10000.00;   /* starting account balance in rupees */
    int   choice;               /* user's menu choice                  */
    int   loggedIn;             /* 1 if PIN was correct, 0 if failed   */

    printf("\n╔══════════════════════════════╗\n");
    printf(  "║   Welcome to Vidhi's ATM     ║\n");
    printf(  "╚══════════════════════════════╝\n\n");

    /* ── PIN VERIFICATION ───────────────────────────────────── */
    loggedIn = verifyPIN();   /* call function, get back 1 or 0 */

    /* If PIN failed 3 times, verifyPIN() returns 0 — block access */
    if (loggedIn == 0) {
        printf("Card blocked. Contact your bank.\n");
        return 1;   /* return 1 = exit with error code */
    }

    printf("Login successful! Welcome.\n\n");

    /* ── MAIN ATM LOOP ──────────────────────────────────────── */
    while (1) {

        displayMenu();

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                checkBalance(balance);
                break;

            case 2:
                /* deposit() returns the NEW balance — we update it */
                balance = deposit(balance);
                break;

            case 3:
                /* withdraw() also returns the new balance */
                balance = withdraw(balance);
                break;

            case 4:
                printf("\nThank you for using Vidhi's ATM. Goodbye!\n\n");
                return 0;   /* exit the program */

            default:
                /* 'default' runs if no case matches */
                printf("Invalid choice! Try again.\n\n");
        }
    }

    return 0;
}

/* ── PIN VERIFICATION FUNCTION ────────────────────────────────
   Returns 1 if user enters correct PIN within MAX_ATTEMPTS.
   Returns 0 if all attempts are used up.                       */
int verifyPIN() {

    char enteredPIN[10];   /* char array (string) to store typed PIN
                              [10] means max 10 characters           */
    int  attempts = 0;     /* counts how many tries the user has had */

    while (attempts < MAX_ATTEMPTS) {

        printf("Enter PIN: ");
        scanf("%s", enteredPIN);   /* %s reads a string (word) */

        /* strcmp compares two strings.
           Returns 0 if they are EQUAL (confusing but standard C!)   */
        if (strcmp(enteredPIN, CORRECT_PIN) == 0) {
            return 1;   /* PIN correct — return success */
        }

        attempts++;   /* ++ adds 1 to attempts (short for attempts = attempts + 1) */

        /* Show remaining tries, but not after the last attempt */
        if (attempts < MAX_ATTEMPTS) {
            printf("Wrong PIN! %d attempt(s) remaining.\n", MAX_ATTEMPTS - attempts);
        }
    }

    printf("\nToo many wrong attempts!\n");
    return 0;   /* PIN failed — return failure */
}

/* ── DISPLAY MENU ─────────────────────────────────────────────*/
void displayMenu() {
    printf("┌──────────────────────────┐\n");
    printf("│       ATM Menu           │\n");
    printf("│  1. Check Balance        │\n");
    printf("│  2. Deposit              │\n");
    printf("│  3. Withdraw             │\n");
    printf("│  4. Exit                 │\n");
    printf("└──────────────────────────┘\n");
}

/* ── CHECK BALANCE ────────────────────────────────────────────
   Takes balance as input, just prints it. Returns nothing.     */
void checkBalance(float balance) {
    printf("\n  Current Balance: Rs. %.2f\n\n", balance);
}

/* ── DEPOSIT ──────────────────────────────────────────────────
   Takes old balance, adds deposit amount, returns new balance. */
float deposit(float balance) {

    float amount;

    printf("Enter deposit amount: Rs. ");
    scanf("%f", &amount);

    if (amount <= 0) {
        printf("Invalid amount! Deposit must be greater than 0.\n\n");
        return balance;   /* return unchanged balance */
    }

    balance = balance + amount;   /* update balance */
    printf("Rs. %.2f deposited successfully!\n", amount);
    printf("New Balance: Rs. %.2f\n\n", balance);

    return balance;   /* send updated balance back to main() */
}

/* ── WITHDRAW ─────────────────────────────────────────────────
   Takes old balance, subtracts withdrawal, returns new balance. */
float withdraw(float balance) {

    float amount;

    printf("Enter withdrawal amount: Rs. ");
    scanf("%f", &amount);

    /* Two validation checks before allowing withdrawal */
    if (amount <= 0) {
        printf("Invalid amount! Must be greater than 0.\n\n");
        return balance;
    }

    if (amount > balance) {
        printf("Insufficient funds! Your balance is Rs. %.2f\n\n", balance);
        return balance;
    }

    balance = balance - amount;   /* deduct from balance */
    printf("Rs. %.2f withdrawn successfully!\n", amount);
    printf("Remaining Balance: Rs. %.2f\n\n", balance);

    return balance;
}
