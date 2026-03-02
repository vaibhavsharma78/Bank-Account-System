#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* -------- STRUCTURES -------- */

struct user {
    char username[50];
    char fname[50];
    char lname[50];
    char phone[20];
};

struct money {
    char to[50];
    char from[50];
    int amount;
};

/* -------- CREATE ACCOUNT -------- */

void createAccount()
{
    FILE *fp;
    struct user u;

    fp = fopen("users.txt", "ab");

    printf("\n--- CREATE ACCOUNT ---\n");

    printf("First Name: ");
    scanf("%s", u.fname);

    printf("Last Name: ");
    scanf("%s", u.lname);

    printf("Phone: ");
    scanf("%s", u.phone);

    printf("Username: ");
    scanf("%s", u.username);

    fwrite(&u, sizeof(u), 1, fp);
    fclose(fp);

    printf("\n✅ Account Created Successfully!\n");
}

/* -------- LOGIN -------- */

int login(char username[])
{
    FILE *fp;
    struct user u;

    fp = fopen("users.txt", "rb");

    printf("\n--- LOGIN ---\n");
    printf("Enter Username: ");
    scanf("%s", username);

    while (fread(&u, sizeof(u), 1, fp))
    {
        if (strcmp(username, u.username) == 0)
        {
            fclose(fp);
            printf("✅ Login Successful!\n");
            return 1;
        }
    }

    fclose(fp);
    printf("❌ User not found!\n");
    return 0;
}

/* -------- TRANSFER MONEY -------- */

void transferMoney(char username[])
{
    FILE *fm;
    struct money m;

    fm = fopen("money.txt", "ab");

    strcpy(m.from, username);

    printf("Send money TO username: ");
    scanf("%s", m.to);

    printf("Amount: ");
    scanf("%d", &m.amount);

    fwrite(&m, sizeof(m), 1, fm);
    fclose(fm);

    printf("✅ Money transferred!\n");
}

/* -------- CHECK BALANCE -------- */

void checkBalance(char username[])
{
    FILE *fm;
    struct money m;
    int total = 0;

    fm = fopen("money.txt", "rb");

    while (fread(&m, sizeof(m), 1, fm))
    {
        if (strcmp(username, m.to) == 0)
            total += m.amount;
    }

    fclose(fm);

    printf("\n💰 TOTAL BALANCE = %d\n", total);
}

/* -------- USER MENU -------- */

void userMenu(char username[])
{
    int choice;

    while (1)
    {
        printf("\n--- USER MENU ---\n");
        printf("1. Check Balance\n");
        printf("2. Transfer Money\n");
        printf("3. Logout\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1: checkBalance(username); break;
            case 2: transferMoney(username); break;
            case 3: return;
            default: printf("Invalid choice\n");
        }
    }
}

/* -------- MAIN -------- */

int main()
{
    int choice;
    char username[50];

    while (1)
    {
        printf("\n===== BANK SYSTEM =====\n");
        printf("1. Create Account\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter choice: ");

        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                createAccount();
                break;

            case 2:
                if (login(username))
                    userMenu(username);
                break;

            case 3:
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}