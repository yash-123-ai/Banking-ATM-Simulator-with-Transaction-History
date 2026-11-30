#include <stdio.h>
#include <string.h>

#define MAX_ACC 3
#define MAX_TRANS 20

// Transaction structure
struct Transaction {
    char type[10];   // "Deposit" or "Withdraw"
    float amount;
};

// Stack for transaction history
struct Stack {
    struct Transaction data[MAX_TRANS];
    int top;
};

// Account structure
struct Account {
    int accNo;
    int pin;
    char name[30];
    float balance;
    struct Stack history;
};

struct Account accounts[MAX_ACC];   // Array of accounts

// Initialize Stack
void initStack(struct Stack *s) {
    s->top = -1;
}

// Push transaction into stack
void push(struct Stack *s, char type[], float amount) {
    if (s->top < MAX_TRANS - 1) {
        s->top++;
        strcpy(s->data[s->top].type, type);
        s->data[s->top].amount = amount;
    }
}

// Linear Search for account
int searchAccount(int accNo) {
    for (int i = 0; i < MAX_ACC; i++) {
        if (accounts[i].accNo == accNo)
            return i;
    }
    return -1;
}

// Show transaction history (from Stack - latest first)
void showHistory(struct Stack *s) {
    if (s->top == -1) {
        printf("No transactions yet.\n");
        return;
    }
    printf("\n--- Transaction History (Latest First) ---\n");
    for (int i = s->top; i >= 0; i--) {
        printf("%s : Rs. %.2f\n", s->data[i].type, s->data[i].amount);
    }
}

int main() {
    // Initialize 3 sample accounts
    accounts[0].accNo = 1001; accounts[0].pin = 1234;
    strcpy(accounts[0].name, "Rahul"); accounts[0].balance = 10000;
    initStack(&accounts[0].history);

    accounts[1].accNo = 1002; accounts[1].pin = 2345;
    strcpy(accounts[1].name, "Priya"); accounts[1].balance = 15000;
    initStack(&accounts[1].history);

    accounts[2].accNo = 1003; accounts[2].pin = 3456;
    strcpy(accounts[2].name, "Amit"); accounts[2].balance = 8000;
    initStack(&accounts[2].history);

    int accNo, pin, index, choice;
    float amount;

    printf("===== Simple ATM Simulator =====\n");
    printf("Sample Accounts:\n");
    printf("1001 | PIN: 1234 | Rahul\n");
    printf("1002 | PIN: 2345 | Priya\n");
    printf("1003 | PIN: 3456 | Amit\n\n");

    // Login
    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    index = searchAccount(accNo);          // Linear Search
    if (index == -1) {
        printf("Account not found!\n");
        return 0;
    }

    printf("Enter PIN: ");
    scanf("%d", &pin);

    if (accounts[index].pin != pin) {
        printf("Wrong PIN!\n");
        return 0;
    }

    printf("\nWelcome, %s!\n", accounts[index].name);

    // Main Menu
    do {
        printf("\n1. Check Balance\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Transaction History\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Balance: Rs. %.2f\n", accounts[index].balance);
                break;

            case 2:
                printf("Enter amount to deposit: ");
                scanf("%f", &amount);
                if (amount > 0) {
                    accounts[index].balance += amount;
                    push(&accounts[index].history, "Deposit", amount);
                    printf("Deposited successfully! New Balance: Rs. %.2f\n", accounts[index].balance);
                } else {
                    printf("Invalid amount!\n");
                }
                break;

            case 3:
                printf("Enter amount to withdraw: ");
                scanf("%f", &amount);
                if (amount > 0 && amount <= accounts[index].balance) {
                    accounts[index].balance -= amount;
                    push(&accounts[index].history, "Withdraw", amount);
                    printf("Withdrawn successfully! New Balance: Rs. %.2f\n", accounts[index].balance);
                } else {
                    printf("Insufficient balance or invalid amount!\n");
                }
                break;

            case 4:
                showHistory(&accounts[index].history);
                break;

            case 5:
                printf("Thank you! Goodbye.\n");
                break;

            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 5);

    return 0;
}