#include <stdio.h>
#include <stdlib.h>

struct Wallet
{
    int id;
    char name[50];
    float balance;
};

void createWallet()
{
    struct Wallet w;
    FILE *fp = fopen("wallet.dat", "ab");

    if (fp == NULL)
    {
        printf("File Error!");
        return;
    }

    printf("Enter Wallet ID: ");
    scanf("%d", &w.id);

    printf("Enter User Name: ");
    scanf("%49s", w.name);

    printf("Enter Initial Balance: ");
    scanf("%f", &w.balance);

    if (w.balance < 0)
    {
        printf("Invalid Balance!");
        fclose(fp);
        return;
    }

    fwrite(&w, sizeof(w), 1, fp);
    fclose(fp);

    printf("Wallet Created Successfully!\n");
}

void viewWallet()
{
    struct Wallet w;
    FILE *fp = fopen("wallet.dat", "rb");

    if (fp == NULL)
    {
        printf("No Records Found!");
        return;
    }

    while (fread(&w, sizeof(w), 1, fp))
    {
        printf("\nWallet ID: %d", w.id);
        printf("\nName: %s", w.name);
        printf("\nBalance: %.2f\n", w.balance);
    }

    fclose(fp);
}

void searchWallet()
{
    struct Wallet w;
    int id, found = 0;

    FILE *fp = fopen("wallet.dat", "rb");

    if (fp == NULL)
    {
        printf("No Records Found!");
        return;
    }

    printf("Enter Wallet ID: ");
    scanf("%d", &id);

    while (fread(&w, sizeof(w), 1, fp))
    {
        if (w.id == id)
        {
            printf("\nWallet Found!");
            printf("\nName: %s", w.name);
            printf("\nBalance: %.2f\n", w.balance);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Wallet Not Found!");

    fclose(fp);
}

void updateBalance(int type)
{
    struct Wallet w;
    int id, found = 0;
    float amount;

    FILE *fp = fopen("wallet.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if (fp == NULL || temp == NULL)
    {
        printf("File Error!");
        if (fp != NULL) fclose(fp);
        if (temp != NULL) fclose(temp);
        return;
    }

    printf("Enter Wallet ID: ");
    scanf("%d", &id);

    printf("Enter Amount: ");
    scanf("%f", &amount);

    if (amount <= 0)
    {
        printf("Invalid Amount!");
        fclose(fp);
        fclose(temp);
        remove("temp.dat");
        return;
    }

    while (fread(&w, sizeof(w), 1, fp))
    {
        if (w.id == id)
        {
            found = 1;

            if (type == 1)
            {
                w.balance += amount;
                printf("Amount Deposited Successfully!\n");
            }
            else if (w.balance >= amount)
            {
                w.balance -= amount;
                printf("Amount Withdrawn Successfully!\n");
            }
            else
            {
                printf("Insufficient Balance!\n");
            }

            printf("Updated Balance: %.2f\n", w.balance);
        }

        fwrite(&w, sizeof(w), 1, temp);
    }

    if (!found)
        printf("Wallet Not Found!\n");

    fclose(fp);
    fclose(temp);

    remove("wallet.dat");
    rename("temp.dat", "wallet.dat");
}

int main()
{
    int choice;

    do
    {
        printf("\n--- DIGITAL WALLET MANAGEMENT ---");
        printf("\n1. Create Wallet");
        printf("\n2. View Wallet");
        printf("\n3. Search Wallet");
        printf("\n4. Deposit Money");
        printf("\n5. Withdraw Money");
        printf("\n6. Exit");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                createWallet();
                break;

            case 2:
                viewWallet();
                break;

            case 3:
                searchWallet();
                break;

            case 4:
                updateBalance(1);
                break;

            case 5:
                updateBalance(2);
                break;

            case 6:
                printf("Thank You!");
                break;

            default:
                printf("Invalid Choice!");
        }

    } while (choice != 6);

    return 0;
}
