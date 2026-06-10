#ifndef DECLARATION_H
#define DECLARATION_H

#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include <ctype.h>

/* ─────────────────────────────────────────────────────────────────
   STRUCTURES
   ───────────────────────────────────────────────────────────────── */

typedef struct {
    int    acc_id;
    char   name[50];
    char   father_name[50];
    char   address[100];
    char   phone[15];          /* widened: 10 was too small */
    double balance;
    char   account_type[10];   /* "Saving" or "Current" */
    char   creation_date[15];
    char   password[20];
    int    is_active;          /* 1 = active, 0 = deleted  */
    char   image_path[260];    /* full path to user's BMP image for steganography */
} Account;

typedef struct {
    int    from_acc;
    int    to_acc;
    double amount;
    char   date[20];
    int    type;               /* 1 = deposit, -1 = withdraw, 0 = transfer */
} Transaction;

typedef struct {
    int    acc_id;             /* was mixed up as accountID in some places */
    double loanAmount;
    int    durationMonths;
    double interestRate;
    int    status;             /* 0 = pending, 1 = approved, 2 = rejected */
} Loan;

typedef struct {
    double bank_balance;
    int    num_bank_acc;
    int    dep_today;
    int    wid_today;          /* was wit_today in some places — fixed */
} Bank;

/* ─────────────────────────────────────────────────────────────────
   GLOBAL FILE POINTERS  (defined in main.c, declared extern here)
   ───────────────────────────────────────────────────────────────── */
extern FILE *fp_Account;
extern FILE *fp_Trans;
extern FILE *fp_Loans;
extern FILE *fp_Bank;

/* ─────────────────────────────────────────────────────────────────
   CONSTANTS
   ───────────────────────────────────────────────────────────────── */
#define MIN_BALANCE_FOR_LOAN 5000.0
#define ADMIN_PASSWORD       "admin123"

/* ─────────────────────────────────────────────────────────────────
   FUNCTION DECLARATIONS
   ───────────────────────────────────────────────────────────────── */

/* Utility */
void remove_newline(char *s);
void clr(void);
void end(void);
void logo(void);

/* Auth / top-level menus */
int  login(int *out_acc_id);
int  admin_login(void);
int  customer_login(void);

/* Customer operations (acc_id supplied by login) */
void View_Account_Details(int acc_id);
void Deposit_Money(int acc_id);
void Withdraw_Money(int acc_id);
void Transfer_Money(int from_acc_id);
void Apply_for_Loan(int acc_id);
void View_Loan_Status(int acc_id);
void View_Transaction_History(int acc_id);

/* Admin operations */
void Create_Account(void);
void Delete_Account(int acc_id);
void View_All_Accounts(void);
void Loan_Approval(void);
void Generate_Reports(void);
void Backup_Data(void);

/* Steganography (LSB on per-user BMP) */
int lsb_embed(const char *img_path, const unsigned char *data, int data_len);
int lsb_extract(const char *img_path, unsigned char *data, int data_len);

#endif /* DECLARATION_H */
