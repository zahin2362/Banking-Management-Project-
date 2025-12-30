#include <stdio.h>
#include <string.h>

struct bank
{
    int accNo;
    char name[50];
    char password[20];
    char nominee[50];
    char mobile[15];
    float balance;
    float loan;
};

struct bank b[10];
int total = 0;

void createAccount()
{
    printf("\n--- Create Account ---\n");
    b[total].accNo = total + 1001;

    printf("Enter Name: ");
    scanf("%s", b[total].name);

    printf("Set Password: ");
    scanf("%s", b[total].password);

    printf("Enter Nominee Name: ");
    scanf("%s", b[total].nominee);

    printf("Enter Mobile Number: ");
    scanf("%s", b[total].mobile);

    b[total].balance = 0;
    b[total].loan = 0;

    printf("\nAccount Created Successfully!");
    printf("\nYour Account Number: %d\n", b[total].accNo);

    total++;
}

int login()
{
    int acc;
    char pass[20];
    printf("\n--- Login ---\n");
    printf("Enter Account Number: ");
    scanf("%d", &acc);
    printf("Enter Password: ");
    scanf("%s", pass);

    for(int i = 0; i < total; i++)
    {
        if(b[i].accNo == acc && strcmp(b[i].password, pass) == 0)
        {
            return i;
        }
    }
    return -1;
}

void deposit(int i)
{
    float amt;
    printf("Enter Amount to Deposit: ");
    scanf("%f", &amt);
    b[i].balance += amt;
    printf("Deposit Successful\n");
}

void withdraw(int i)
{
    float amt;
    printf("Enter Amount to Withdraw: ");
    scanf("%f", &amt);
    if(amt <= b[i].balance)
    {
        b[i].balance -= amt;
        printf("Withdraw Successful\n");
    }
    else
    {
        printf("Insufficient Balance\n");
    }
}

void balanceCheck(int i)
{
    printf("Current Balance: %.2f\n", b[i].balance);
}

void transfer(int i)
{
    int acc;
    float amt;
    printf("Enter Receiver Account Number: ");
    scanf("%d", &acc);
    printf("Enter Amount: ");
    scanf("%f", &amt);

    for(int j = 0; j < total; j++)
    {
        if(b[j].accNo == acc)
        {
            if(amt <= b[i].balance)
            {
                b[i].balance -= amt;
                b[j].balance += amt;
                printf("Transfer Successful\n");
            }
            else
            {
                printf("Not Enough Balance\n");
            }
            return;
        }
    }
    printf("Account Not Found\n");
}

void payBills(int i)
{
    float bill;
    printf("Enter Bill Amount: ");
    scanf("%f", &bill);
    if(bill <= b[i].balance)
    {
        b[i].balance -= bill;
        printf("Bill Paid Successfully\n");
    }
    else
    {
        printf("Insufficient Balance\n");
    }
}

void loanSystem(int i)
{
    float amt;
    printf("Enter Loan Amount: ");
    scanf("%f", &amt);
    b[i].loan += amt;
    b[i].balance += amt;
    printf("Loan Approved\n");
}

void smsInfo(int i)
{
    printf("\n--- SMS ALERT ---\n");
    printf("Account: %d\n", b[i].accNo);
    printf("Balance: %.2f\n", b[i].balance);
    printf("Message sent to %s\n", b[i].mobile);
}

int main()
{
    int choice, user;

    while(1)
    {
        printf("\n--- BANKING MANAGEMENT SYSTEM ---\n");
        printf("1. Create Account\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);

        if(choice == 1)
            createAccount();
        else if(choice == 2)
        {
            user = login();
            if(user == -1)
            {
                printf("Invalid Login\n");
            }
            else
            {
                int ch;
                while(1)
                {
                    printf("\n--- Account Menu ---\n");
                    printf("1. Balance Check\n");
                    printf("2. Deposit Money\n");
                    printf("3. Withdraw Money\n");
                    printf("4. Transfer Money\n");
                    printf("5. Pay Bills\n");
                    printf("6. Loan System\n");
                    printf("7. SMS Information\n");
                    printf("8. Logout\n");
                    printf("Enter Choice: ");
                    scanf("%d", &ch);

                    if(ch == 1) balanceCheck(user);
                    else if(ch == 2) deposit(user);
                    else if(ch == 3) withdraw(user);
                    else if(ch == 4) transfer(user);
                    else if(ch == 5) payBills(user);
                    else if(ch == 6) loanSystem(user);
                    else if(ch == 7) smsInfo(user);
                    else if(ch == 8) break;
                    else printf("Invalid Choice\n");
                }
            }
        }
        else if(choice == 3)
            break;
        else
            printf("Invalid Option\n");
    }
    return 0;
}