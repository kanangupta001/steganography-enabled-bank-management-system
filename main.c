/*
 * main.c  -  Bank Management System entry point
 */

#include "core_fun.h"
#include "logo.h"

/* ── Global file pointer definitions (extern in declaration.h) ── */
FILE *fp_Account;
FILE *fp_Trans;
FILE *fp_Loans;
FILE *fp_Bank;

/* ─────────────────────────────────────────────────────────────────
   Open or create a binary data file, then return it in rb+ mode.
   ───────────────────────────────────────────────────────────────── */
static FILE *open_data_file(const char *path)
{
    FILE *fp;
    fp = fopen(path, "ab");   /* create if absent, never truncates */
    if (fp) fclose(fp);
    return fopen(path, "rb+"); /* full random read/write from pos 0 */
}

/* ─────────────────────────────────────────────────────────────────
   seed_dummy_data()
   Runs only when Account.bin is completely empty (first launch).
   Inserts 3 test accounts, 4 transactions, and 1 approved loan so
   the program can be tested immediately without manual data entry.
   ───────────────────────────────────────────────────────────────── */
static void seed_dummy_data(void)
{
    Account     probe;
    Account     dummy[3];
    Bank        bank;
    Transaction trans;
    Loan        loan;
    int         i;

    /* Skip if there is already at least one account */
    rewind(fp_Account);
    if (fread(&probe, sizeof(Account), 1, fp_Account) == 1) return;

    memset(dummy, 0, sizeof(dummy));

    /* ── Account 1001 : Ravi Kumar ─────────────────────────────── */
    dummy[0].acc_id  = 1001;
    strcpy(dummy[0].name,          "Ravi Kumar");
    strcpy(dummy[0].father_name,   "Suresh Kumar");
    strcpy(dummy[0].address,       "12, MG Road, New Delhi");
    strcpy(dummy[0].phone,         "9812345678");
    dummy[0].balance = 13000.00;   /* 15 000 initial - 2 000 transferred out */
    strcpy(dummy[0].account_type,  "Saving");
    strcpy(dummy[0].creation_date, "01/01/2025");
    strcpy(dummy[0].password,      "ravi123");
    dummy[0].is_active = 1;

    /* ── Account 1002 : Priya Sharma ───────────────────────────── */
    dummy[1].acc_id  = 1002;
    strcpy(dummy[1].name,          "Priya Sharma");
    strcpy(dummy[1].father_name,   "Mohan Sharma");
    strcpy(dummy[1].address,       "45, Park Street, Mumbai");
    strcpy(dummy[1].phone,         "9823456789");
    dummy[1].balance = 27000.00;   /* 25 000 initial + 2 000 received */
    strcpy(dummy[1].account_type,  "Current");
    strcpy(dummy[1].creation_date, "15/02/2025");
    strcpy(dummy[1].password,      "priya456");
    dummy[1].is_active = 1;

    /* ── Account 1003 : Arjun Singh ────────────────────────────── */
    dummy[2].acc_id  = 1003;
    strcpy(dummy[2].name,          "Arjun Singh");
    strcpy(dummy[2].father_name,   "Baldev Singh");
    strcpy(dummy[2].address,       "7, Civil Lines, Chandigarh");
    strcpy(dummy[2].phone,         "9734567890");
    dummy[2].balance = 8500.00;
    strcpy(dummy[2].account_type,  "Saving");
    strcpy(dummy[2].creation_date, "20/03/2025");
    strcpy(dummy[2].password,      "arjun789");
    dummy[2].is_active = 1;

    /* Write all 3 accounts */
    fseek(fp_Account, 0, SEEK_END);
    for (i = 0; i < 3; i++)
        fwrite(&dummy[i], sizeof(Account), 1, fp_Account);
    fflush(fp_Account);

    /* ── Bank totals ────────────────────────────────────────────── */
    memset(&bank, 0, sizeof(Bank));
    bank.bank_balance = 13000.0 + 27000.0 + 8500.0;  /* 48 500 */
    bank.num_bank_acc = 3;
    bank.dep_today    = 0;
    bank.wid_today    = 0;
    rewind(fp_Bank);
    fwrite(&bank, sizeof(Bank), 1, fp_Bank);
    fflush(fp_Bank);

    /* ── 4 seed transactions ─────────────────────────────────────  */
    /* 1. Initial deposit -> 1001 */
    memset(&trans, 0, sizeof(Transaction));
    trans.from_acc = 0;  trans.to_acc = 1001;
    trans.amount   = 15000.0;  trans.type = 1;
    strcpy(trans.date, "01/01/2025");
    fseek(fp_Trans, 0, SEEK_END);
    fwrite(&trans, sizeof(Transaction), 1, fp_Trans);

    /* 2. Initial deposit -> 1002 */
    memset(&trans, 0, sizeof(Transaction));
    trans.from_acc = 0;  trans.to_acc = 1002;
    trans.amount   = 25000.0;  trans.type = 1;
    strcpy(trans.date, "15/02/2025");
    fseek(fp_Trans, 0, SEEK_END);
    fwrite(&trans, sizeof(Transaction), 1, fp_Trans);

    /* 3. Initial deposit -> 1003 */
    memset(&trans, 0, sizeof(Transaction));
    trans.from_acc = 0;  trans.to_acc = 1003;
    trans.amount   = 8500.0;  trans.type = 1;
    strcpy(trans.date, "20/03/2025");
    fseek(fp_Trans, 0, SEEK_END);
    fwrite(&trans, sizeof(Transaction), 1, fp_Trans);

    /* 4. Transfer 1001 -> 1002 (Rs 2 000) */
    memset(&trans, 0, sizeof(Transaction));
    trans.from_acc = 1001;  trans.to_acc = 1002;
    trans.amount   = 2000.0;  trans.type = 0;
    strcpy(trans.date, "10/04/2025");
    fseek(fp_Trans, 0, SEEK_END);
    fwrite(&trans, sizeof(Transaction), 1, fp_Trans);
    fflush(fp_Trans);

    /* ── 1 approved loan for 1001 ───────────────────────────────── */
    memset(&loan, 0, sizeof(Loan));
    loan.acc_id         = 1001;
    loan.loanAmount     = 50000.0;
    loan.durationMonths = 12;
    loan.interestRate   = 8.5;
    loan.status         = 1;    /* Approved */
    fseek(fp_Loans, 0, SEEK_END);
    fwrite(&loan, sizeof(Loan), 1, fp_Loans);
    fflush(fp_Loans);

    printf("Sample data loaded (3 accounts, 4 transactions, 1 loan).\n");
    Sleep(1200);
}

/* ─────────────────────────────────────────────────────────────────
   main
   ───────────────────────────────────────────────────────────────── */
int main(void)
{
    fp_Account = open_data_file("Account.bin");
    fp_Trans   = open_data_file("Transaction.bin");
    fp_Loans   = open_data_file("Loans.bin");
    fp_Bank    = open_data_file("Bank.bin");

    if (!fp_Account || !fp_Trans || !fp_Loans || !fp_Bank)
    {
        printf("Fatal: could not open data files.\n");
        return 1;
    }

    seed_dummy_data();   /* no-op if data already exists */
    logo();              /* spinning donut — press ENTER to skip */

    while (1)
    {
        clr();
        printf("================================\n");
        printf("    WELCOME TO THE BANK\n");
        printf("================================\n");
        printf("1. Admin Login\n");
        printf("2. Customer Login\n");
        printf("3. Exit\n");
        printf("Choice: ");

        switch (getch())
        {
        case '1': admin_login();    break;
        case '2': customer_login(); break;
        case '3': end();            break;
        default:
            printf("\nInvalid choice.\n");
            Sleep(600);
            break;
        }
    }

    fclose(fp_Account);
    fclose(fp_Trans);
    fclose(fp_Loans);
    fclose(fp_Bank);

    return 0;
}
