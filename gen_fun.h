#ifndef GEN_FUN_H
#define GEN_FUN_H

#include "stegno.h"
#include "basic_fun.h"

/* ─────────────────────────────────────────────────────────────────
   Internal helper: write today's date as "DD/MM/YYYY" into buf.
   ───────────────────────────────────────────────────────────────── */
static void get_today(char *buf, int buflen)
{
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(buf, (size_t)buflen, "%d/%m/%Y", tm_info);
}

/* ─────────────────────────────────────────────────────────────────
   Internal helper: binary-copy a file from src path to dst path.
   Returns 1 on success, 0 on failure.
   ───────────────────────────────────────────────────────────────── */
static int copy_file(const char *src, const char *dst)
{
    FILE         *s, *d;
    unsigned char buf[4096];
    size_t        n;

    s = fopen(src, "rb");
    if (!s) return 0;
    d = fopen(dst, "wb");
    if (!d) { fclose(s); return 0; }

    while ((n = fread(buf, 1, sizeof(buf), s)) > 0)
        fwrite(buf, 1, n, d);

    fclose(s);
    fclose(d);
    return 1;
}


/* ═══════════════════════════════════════════════════════════════
   VIEW ACCOUNT DETAILS
   ═══════════════════════════════════════════════════════════════ */
void View_Account_Details(int acc_id)
{
    Account acc;
    int found = 0;

    clr();
    printf("======= VIEW ACCOUNT DETAILS =======\n");

    rewind(fp_Account);
    while (fread(&acc, sizeof(Account), 1, fp_Account) == 1)
    {
        if (acc.acc_id == acc_id && acc.is_active == 1)
        {
            found = 1;
            printf("\nAccount ID    : %d",    acc.acc_id);
            printf("\nName          : %s",    acc.name);
            printf("\nFather's Name : %s",    acc.father_name);
            printf("\nAddress       : %s",    acc.address);
            printf("\nPhone         : %s",    acc.phone);
            printf("\nBalance       : %.2lf", acc.balance);
            printf("\nAccount Type  : %s",    acc.account_type);
            printf("\nCreated On    : %s",    acc.creation_date);
            printf("\nPhoto         : %s",    acc.image_path[0] ? acc.image_path : "(none)");
            printf("\n-------------------------------------\n");
            break;
        }
    }

    if (!found)
        printf("\nAccount %d not found or inactive.\n", acc_id);

    getch();
}


/* ═══════════════════════════════════════════════════════════════
   DEPOSIT MONEY
   ═══════════════════════════════════════════════════════════════ */
void Deposit_Money(int acc_id)
{
    Account     acc;
    Transaction trans;
    Bank        bank;
    double      amount;
    int         found = 0;

    clr();
    printf("======= DEPOSIT MONEY =======\n");
    printf("Amount to deposit: ");
    scanf("%lf", &amount);
    if (amount <= 0.0) { printf("Invalid amount.\n"); getch(); return; }

    rewind(fp_Account);
    while (fread(&acc, sizeof(Account), 1, fp_Account) == 1)
    {
        if (acc.acc_id == acc_id && acc.is_active == 1)
        {
            acc.balance += amount;
            fseek(fp_Account, -(long)sizeof(Account), SEEK_CUR);
            fwrite(&acc, sizeof(Account), 1, fp_Account);
            fflush(fp_Account);

            memset(&trans, 0, sizeof(Transaction));
            trans.from_acc = 0;
            trans.to_acc   = acc_id;
            trans.amount   = amount;
            trans.type     = 1;
            get_today(trans.date, sizeof(trans.date));
            fseek(fp_Trans, 0, SEEK_END);
            fwrite(&trans, sizeof(Transaction), 1, fp_Trans);
            fflush(fp_Trans);

            printf("Deposit successful. New balance: %.2lf\n", acc.balance);
            found = 1;
            break;
        }
    }

    if (!found) { printf("Account not found.\n"); getch(); return; }

    rewind(fp_Bank);
    if (fread(&bank, sizeof(Bank), 1, fp_Bank) != 1)
        memset(&bank, 0, sizeof(Bank));
    bank.bank_balance += amount;
    bank.dep_today    += (int)amount;
    rewind(fp_Bank);
    fwrite(&bank, sizeof(Bank), 1, fp_Bank);
    fflush(fp_Bank);

    getch();
}


/* ═══════════════════════════════════════════════════════════════
   WITHDRAW MONEY
   ═══════════════════════════════════════════════════════════════ */
void Withdraw_Money(int acc_id)
{
    Account     acc;
    Transaction trans;
    Bank        bank;
    double      amount;
    int         found = 0, did_withdraw = 0;

    clr();
    printf("======= WITHDRAW MONEY =======\n");
    printf("Amount to withdraw: ");
    scanf("%lf", &amount);
    if (amount <= 0.0) { printf("Invalid amount.\n"); getch(); return; }

    rewind(fp_Account);
    while (fread(&acc, sizeof(Account), 1, fp_Account) == 1)
    {
        if (acc.acc_id == acc_id && acc.is_active == 1)
        {
            found = 1;
            if (acc.balance >= amount)
            {
                acc.balance -= amount;
                fseek(fp_Account, -(long)sizeof(Account), SEEK_CUR);
                fwrite(&acc, sizeof(Account), 1, fp_Account);
                fflush(fp_Account);

                memset(&trans, 0, sizeof(Transaction));
                trans.from_acc = acc_id;
                trans.to_acc   = 0;
                trans.amount   = amount;
                trans.type     = -1;
                get_today(trans.date, sizeof(trans.date));
                fseek(fp_Trans, 0, SEEK_END);
                fwrite(&trans, sizeof(Transaction), 1, fp_Trans);
                fflush(fp_Trans);

                printf("Withdrawal successful. Remaining balance: %.2lf\n", acc.balance);
                did_withdraw = 1;
            }
            else
                printf("Insufficient balance. Available: %.2lf\n", acc.balance);
            break;
        }
    }

    if (!found)    { printf("Account not found.\n"); getch(); return; }
    if (!did_withdraw) { getch(); return; }

    rewind(fp_Bank);
    if (fread(&bank, sizeof(Bank), 1, fp_Bank) != 1)
        memset(&bank, 0, sizeof(Bank));
    bank.bank_balance -= amount;
    bank.wid_today    += (int)amount;
    rewind(fp_Bank);
    fwrite(&bank, sizeof(Bank), 1, fp_Bank);
    fflush(fp_Bank);

    getch();
}


/* ═══════════════════════════════════════════════════════════════
   TRANSFER MONEY
   ═══════════════════════════════════════════════════════════════ */
void Transfer_Money(int from_acc_id)
{
    Account     tmp, from_acc, to_acc;
    Transaction trans;
    int         to_acc_id, found_from = 0, found_to = 0;
    long        pos_from = -1, pos_to = -1;
    double      amount;

    clr();
    printf("======= TRANSFER MONEY =======\n");
    printf("Receiver Account ID : ");
    scanf("%d", &to_acc_id);
    printf("Amount to transfer  : ");
    scanf("%lf", &amount);
    if (amount <= 0.0) { printf("Invalid amount.\n"); getch(); return; }

    rewind(fp_Account);
    while (fread(&tmp, sizeof(Account), 1, fp_Account) == 1)
    {
        long cur = ftell(fp_Account) - (long)sizeof(Account);
        if (tmp.acc_id == from_acc_id && tmp.is_active == 1)
            { found_from = 1; from_acc = tmp; pos_from = cur; }
        if (tmp.acc_id == to_acc_id   && tmp.is_active == 1)
            { found_to   = 1; to_acc   = tmp; pos_to   = cur; }
    }

    if (!found_from) { printf("Sender account not found!\n");   getch(); return; }
    if (!found_to)   { printf("Receiver account not found!\n"); getch(); return; }
    if (from_acc_id == to_acc_id)
        { printf("Cannot transfer to the same account!\n"); getch(); return; }
    if (from_acc.balance < amount)
        { printf("Insufficient balance. Available: %.2lf\n", from_acc.balance); getch(); return; }

    from_acc.balance -= amount;
    to_acc.balance   += amount;

    fseek(fp_Account, pos_from, SEEK_SET);
    fwrite(&from_acc, sizeof(Account), 1, fp_Account);
    fseek(fp_Account, pos_to,   SEEK_SET);
    fwrite(&to_acc,   sizeof(Account), 1, fp_Account);
    fflush(fp_Account);

    memset(&trans, 0, sizeof(Transaction));
    trans.from_acc = from_acc_id;
    trans.to_acc   = to_acc_id;
    trans.amount   = amount;
    trans.type     = 0;
    get_today(trans.date, sizeof(trans.date));
    fseek(fp_Trans, 0, SEEK_END);
    fwrite(&trans, sizeof(Transaction), 1, fp_Trans);
    fflush(fp_Trans);

    printf("%.2lf transferred from A/C %d to A/C %d.\n",
           amount, from_acc_id, to_acc_id);
    getch();
}


/* ═══════════════════════════════════════════════════════════════
   APPLY FOR LOAN
   ═══════════════════════════════════════════════════════════════ */
void Apply_for_Loan(int acc_id)
{
    Account acc;
    Loan    loan;
    int     found = 0;

    clr();
    printf("======= APPLY FOR LOAN =======\n");

    rewind(fp_Account);
    while (fread(&acc, sizeof(Account), 1, fp_Account) == 1)
        if (acc.acc_id == acc_id && acc.is_active == 1) { found = 1; break; }

    if (!found) { printf("Account not found!\n"); getch(); return; }

    if (acc.balance < MIN_BALANCE_FOR_LOAN)
    {
        printf("Min balance of %.2lf required. Your balance: %.2lf\n",
               MIN_BALANCE_FOR_LOAN, acc.balance);
        getch(); return;
    }

    memset(&loan, 0, sizeof(Loan));
    printf("Current balance    : %.2lf\n", acc.balance);
    printf("Loan amount        : "); scanf("%lf", &loan.loanAmount);
    printf("Duration (months)  : "); scanf("%d",  &loan.durationMonths);
    printf("Interest rate (%%)  : "); scanf("%lf", &loan.interestRate);

    loan.acc_id = acc_id;
    loan.status = 0;

    fseek(fp_Loans, 0, SEEK_END);
    fwrite(&loan, sizeof(Loan), 1, fp_Loans);
    fflush(fp_Loans);

    printf("\nLoan request submitted (status: Pending).\n");
    getch();
}


/* ═══════════════════════════════════════════════════════════════
   VIEW LOAN STATUS
   ═══════════════════════════════════════════════════════════════ */
void View_Loan_Status(int acc_id)
{
    Loan loan;
    int  found = 0;
    const char *status_str[] = { "Pending", "Approved", "Rejected" };

    clr();
    printf("======= LOAN STATUS =======\n");

    rewind(fp_Loans);
    while (fread(&loan, sizeof(Loan), 1, fp_Loans) == 1)
    {
        if (loan.acc_id == acc_id)
        {
            found = 1;
            printf("\nLoan Amount  : %.2lf",    loan.loanAmount);
            printf("\nDuration     : %d months", loan.durationMonths);
            printf("\nInterest Rate: %.2lf%%",   loan.interestRate);
            printf("\nStatus       : %s\n",
                   (loan.status >= 0 && loan.status <= 2)
                       ? status_str[loan.status] : "Unknown");
            printf("---------------------------\n");
        }
    }

    if (!found) printf("\nNo loan records found.\n");
    getch();
}


/* ═══════════════════════════════════════════════════════════════
   VIEW TRANSACTION HISTORY
   ═══════════════════════════════════════════════════════════════ */
void View_Transaction_History(int acc_id)
{
    Transaction  t;
    int          i = 1;
    const char  *type_str = "";
    char         sign     = ' ';

    clr();
    printf("============================================\n");
    printf("  Transaction History  -  Account %d\n", acc_id);
    printf("============================================\n");
    printf("%-4s  %-12s  %-14s  %s\n", "No.", "Date", "Type", "Amount");
    printf("--------------------------------------------\n");

    rewind(fp_Trans);
    while (fread(&t, sizeof(Transaction), 1, fp_Trans) == 1)
    {
        if (t.from_acc != acc_id && t.to_acc != acc_id) continue;

        if      (t.type ==  1 && t.to_acc   == acc_id)
            { type_str = "Deposit";      sign = '+'; }
        else if (t.type == -1 && t.from_acc == acc_id)
            { type_str = "Withdrawal";   sign = '-'; }
        else if (t.type == 0)
        {
            if (t.from_acc == acc_id)
                { type_str = "Transfer-Out"; sign = '-'; }
            else
                { type_str = "Transfer-In";  sign = '+'; }
        }
        else continue;

        printf("%-4d  %-12s  %-14s  %c%.2lf\n",
               i++,
               t.date[0] ? t.date : "N/A",
               type_str, sign, t.amount);
    }

    if (i == 1) printf("No transactions found.\n");
    getch();
}


/* ═══════════════════════════════════════════════════════════════
   CREATE ACCOUNT
   NEW BEHAVIOUR:
     1. User provides full path to their BMP photo.
     2. Photo is COPIED into the  accounts\  folder, renamed to
        <account_id>.bmp  — so each customer has their own file.
     3. The complete Account struct is embedded into that copy
        using LSB steganography.
     4. acc.image_path stores the local path (accounts\1001.bmp)
        not the original source path.
   ═══════════════════════════════════════════════════════════════ */
void Create_Account(void)
{
    Account acc;
    Bank    bank;
    char    img_src[260];    /* path the user types               */
    char    img_dst[280];    /* accounts\<id>.bmp  (destination)  */

    memset(&acc, 0, sizeof(Account));

    clr();
    printf("======= CREATE NEW ACCOUNT =======\n");

    printf("Account ID           : ");
    scanf("%d", &acc.acc_id); getchar();

    printf("Name                 : ");
    fgets(acc.name, sizeof(acc.name), stdin);
    remove_newline(acc.name);

    printf("Father's Name        : ");
    fgets(acc.father_name, sizeof(acc.father_name), stdin);
    remove_newline(acc.father_name);

    printf("Address              : ");
    fgets(acc.address, sizeof(acc.address), stdin);
    remove_newline(acc.address);

    printf("Phone                : ");
    fgets(acc.phone, sizeof(acc.phone), stdin);
    remove_newline(acc.phone);

    printf("Type (Saving/Current): ");
    fgets(acc.account_type, sizeof(acc.account_type), stdin);
    remove_newline(acc.account_type);

    printf("Initial Deposit      : ");
    scanf("%lf", &acc.balance); getchar();

    printf("Set Password         : ");
    fgets(acc.password, sizeof(acc.password), stdin);
    remove_newline(acc.password);

    acc.is_active = 1;
    get_today(acc.creation_date, sizeof(acc.creation_date));

    /* ── Photo upload ─────────────────────────────────────────── */
    printf("\n--- Upload Your Photo ---\n");
    printf("Full path to your BMP photo\n");
    printf("(e.g. C:\\Users\\You\\pic.bmp  or leave blank to skip):\n> ");
    fgets(img_src, sizeof(img_src), stdin);
    remove_newline(img_src);

    if (img_src[0] != '\0')
    {
        /* Create the accounts folder if it doesn't exist yet */
        system("mkdir accounts 2>nul");

        /* Destination: accounts\<acc_id>.bmp */
        snprintf(img_dst, sizeof(img_dst), "accounts\\%d.bmp", acc.acc_id);

        printf("Copying photo to accounts folder...\n");
        if (copy_file(img_src, img_dst))
        {
            /* Store the local path — not the original source */
            strncpy(acc.image_path, img_dst, sizeof(acc.image_path) - 1);
            printf("[OK] Photo saved as: %s\n", acc.image_path);

            /* Embed all account fields into the copy via LSB */
            printf("Embedding account data into photo (LSB steganography)...\n");
            if (lsb_embed(acc.image_path,
                          (const unsigned char *)&acc,
                          (int)sizeof(Account)))
                printf("[OK] Account info hidden inside photo.\n");
            else
                printf("[Warning] Embed failed — photo is saved but not stego-encoded.\n");
        }
        else
        {
            printf("[Warning] Could not copy image — check the path is correct.\n");
            acc.image_path[0] = '\0';
        }
    }
    else
    {
        acc.image_path[0] = '\0';
        printf("No photo provided — steganography skipped.\n");
    }

    /* ── Write to Account.bin ─────────────────────────────────── */
    fseek(fp_Account, 0, SEEK_END);
    if (fwrite(&acc, sizeof(Account), 1, fp_Account) != 1)
    {
        printf("Error: Could not save account.\n");
        getch(); return;
    }
    fflush(fp_Account);

    /* ── Update Bank.bin ──────────────────────────────────────── */
    rewind(fp_Bank);
    if (fread(&bank, sizeof(Bank), 1, fp_Bank) != 1)
        memset(&bank, 0, sizeof(Bank));
    bank.bank_balance += acc.balance;
    bank.num_bank_acc += 1;
    bank.dep_today    += (int)acc.balance;
    rewind(fp_Bank);
    fwrite(&bank, sizeof(Bank), 1, fp_Bank);
    fflush(fp_Bank);

    printf("\nAccount %d created successfully!\n", acc.acc_id);
    getch();
}


/* ═══════════════════════════════════════════════════════════════
   DELETE ACCOUNT
   ═══════════════════════════════════════════════════════════════ */
void Delete_Account(int acc_id)
{
    Account *list     = NULL;
    Account  temp;
    int      count    = 0;
    int      capacity = 10;
    int      found    = 0;
    int      i;
    FILE    *tmp_fp;

    list = (Account *)malloc((size_t)capacity * sizeof(Account));
    if (!list) { printf("Memory allocation failed.\n"); getch(); return; }

    rewind(fp_Account);
    while (fread(&temp, sizeof(Account), 1, fp_Account) == 1)
    {
        if (count == capacity)
        {
            Account *grown;
            capacity *= 2;
            grown = (Account *)realloc(list, (size_t)capacity * sizeof(Account));
            if (!grown) { free(list); printf("Memory error.\n"); getch(); return; }
            list = grown;
        }
        list[count++] = temp;
    }

    for (i = 0; i < count; i++)
    {
        if (list[i].acc_id == acc_id)
        {
            found = 1;
            for (; i < count - 1; i++) list[i] = list[i + 1];
            count--;
            break;
        }
    }

    if (!found)
    {
        printf("Account %d not found.\n", acc_id);
        free(list); getch(); return;
    }

    tmp_fp = fopen("Account_tmp.bin", "wb");
    if (!tmp_fp)
    {
        printf("Error: cannot create temp file.\n");
        free(list); getch(); return;
    }
    for (i = 0; i < count; i++)
        fwrite(&list[i], sizeof(Account), 1, tmp_fp);
    fclose(tmp_fp);
    free(list);

    fclose(fp_Account);
    remove("Account.bin");
    rename("Account_tmp.bin", "Account.bin");

    fp_Account = fopen("Account.bin", "rb+");
    if (!fp_Account) { printf("Critical: cannot reopen Account.bin!\n"); exit(1); }

    printf("Account %d deleted successfully.\n", acc_id);
    getch();
}


/* ═══════════════════════════════════════════════════════════════
   VIEW ALL ACCOUNTS
   ═══════════════════════════════════════════════════════════════ */
void View_All_Accounts(void)
{
    Account acc;

    clr();
    printf("================================================================\n");
    printf("  %-8s  %-22s  %-10s  %-12s\n", "ID", "Name", "Type", "Balance");
    printf("================================================================\n");

    rewind(fp_Account);
    while (fread(&acc, sizeof(Account), 1, fp_Account) == 1)
    {
        if (acc.is_active == 1)
            printf("  %-8d  %-22s  %-10s  %.2lf\n",
                   acc.acc_id, acc.name, acc.account_type, acc.balance);
    }

    printf("================================================================\n");
    getch();
}


/* ═══════════════════════════════════════════════════════════════
   LOAN APPROVAL
   ═══════════════════════════════════════════════════════════════ */
void Loan_Approval(void)
{
    Loan loan;
    long pos;
    int  choice;

    clr();
    printf("======= LOAN APPROVAL =======\n");

    rewind(fp_Loans);
    while (1)
    {
        pos = ftell(fp_Loans);
        if (fread(&loan, sizeof(Loan), 1, fp_Loans) != 1) break;

        if (loan.status == 0)
        {
            printf("\nAccount ID   : %d",        loan.acc_id);
            printf("\nAmount       : %.2lf",     loan.loanAmount);
            printf("\nDuration     : %d months", loan.durationMonths);
            printf("\nInterest     : %.2lf%%\n", loan.interestRate);
            printf("1. Approve  2. Reject  3. Skip: ");
            scanf("%d", &choice);

            if      (choice == 1) loan.status = 1;
            else if (choice == 2) loan.status = 2;
            else    continue;

            fseek(fp_Loans, pos, SEEK_SET);
            fwrite(&loan, sizeof(Loan), 1, fp_Loans);
            fflush(fp_Loans);
            printf("Status updated.\n");
        }
    }

    printf("\nLoan approval process complete.\n");
    getch();
}


/* ═══════════════════════════════════════════════════════════════
   GENERATE REPORTS
   ═══════════════════════════════════════════════════════════════ */
void Generate_Reports(void)
{
    Account acc;
    Loan    loan;
    Bank    bank;
    int     num_acc = 0, pending = 0, approved = 0, rejected = 0;

    clr();
    printf("======= BANK REPORTS =======\n");

    rewind(fp_Account);
    while (fread(&acc, sizeof(Account), 1, fp_Account) == 1)
        if (acc.is_active == 1) num_acc++;

    rewind(fp_Loans);
    while (fread(&loan, sizeof(Loan), 1, fp_Loans) == 1)
    {
        if      (loan.status == 0) pending++;
        else if (loan.status == 1) approved++;
        else if (loan.status == 2) rejected++;
    }

    memset(&bank, 0, sizeof(Bank));
    rewind(fp_Bank);
    fread(&bank, sizeof(Bank), 1, fp_Bank);

    printf("\nTotal active accounts  : %d",    num_acc);
    printf("\nNet bank balance       : %.2lf", bank.bank_balance);
    printf("\nTotal deposits today   : %d",    bank.dep_today);
    printf("\nTotal withdrawals today: %d",    bank.wid_today);
    printf("\nLoans pending          : %d",    pending);
    printf("\nLoans approved         : %d",    approved);
    printf("\nLoans rejected         : %d\n",  rejected);

    getch();
}


/* ═══════════════════════════════════════════════════════════════
   BACKUP DATA
   ═══════════════════════════════════════════════════════════════ */
void Backup_Data(void)
{
    static const char *src[] = {
        "Account.bin", "Transaction.bin", "Loans.bin", "Bank.bin"
    };
    static const char *dst[] = {
        "backup\\Account.bin", "backup\\Transaction.bin",
        "backup\\Loans.bin",   "backup\\Bank.bin"
    };
    int           n = 4, k;
    unsigned char buf[4096];
    size_t        rd;
    FILE         *s, *d;

    clr();
    printf("======= BACKUP DATA =======\n");
    system("mkdir backup 2>nul");

    for (k = 0; k < n; k++)
    {
        s = fopen(src[k], "rb");
        d = fopen(dst[k], "wb");
        if (!s || !d)
        {
            printf("Could not backup: %s\n", src[k]);
            if (s) fclose(s);
            if (d) fclose(d);
            continue;
        }
        while ((rd = fread(buf, 1, sizeof(buf), s)) > 0)
            fwrite(buf, 1, rd, d);
        fclose(s);
        fclose(d);
        printf("Backed up: %s\n", src[k]);
    }

    printf("\nBackup complete.\n");
    getch();
}

#endif /* GEN_FUN_H */
