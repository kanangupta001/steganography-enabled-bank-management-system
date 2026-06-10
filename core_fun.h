#ifndef CORE_FUN_H
#define CORE_FUN_H

#include "gen_fun.h"

/* ═══════════════════════════════════════════════════════════════
   ADMIN LOGIN + MENU
   FIX: function returned void but was declared int; menu case '8'
        was used as the error-case (should be default); missing
        closing brace on the while loop.
   ═══════════════════════════════════════════════════════════════ */
int admin_login(void)
{
    char pass[30];
    int  del_id;

    clr();
    printf("======= ADMIN LOGIN =======\n");
    printf("Admin Password: ");
    fgets(pass, sizeof(pass), stdin);
    remove_newline(pass);

    if (strcmp(pass, ADMIN_PASSWORD) != 0)
    {
        printf("\nIncorrect admin password.\n");
        getch();
        return 0;
    }

    while (1)
    {
        clr();
        printf("======= ADMIN MENU =======\n");
        printf("1. Create Account\n");
        printf("2. Delete Account\n");
        printf("3. View All Accounts\n");
        printf("4. Approve / Reject Loans\n");
        printf("5. Generate Reports\n");
        printf("6. Backup Data\n");
        printf("7. Logout\n");
        printf("Choice: ");

        switch (getch())
        {
        case '1':
            Create_Account();
            break;
        case '2':
            printf("\nEnter Account ID to delete: ");
            scanf("%d", &del_id);
            getchar();
            Delete_Account(del_id);
            break;
        case '3':
            View_All_Accounts();
            break;
        case '4':
            Loan_Approval();
            break;
        case '5':
            Generate_Reports();
            break;
        case '6':
            Backup_Data();
            break;
        case '7':
            return 1;   /* logout */
        default:
            printf("\nInvalid choice. Try again.\n");
            Sleep(600);
            break;
        }
    }
}


/* ═══════════════════════════════════════════════════════════════
   CUSTOMER LOGIN + MENU
   FIX: missing closing brace '}' for the function; customer menu
        called functions without passing acc_id; login() was called
        without the required out-parameter; return type was void
        but declared int.
   ═══════════════════════════════════════════════════════════════ */
int customer_login(void)
{
    int acc_id = -1;

    if (!login(&acc_id))
    {
        printf("\nLogin failed.\n");
        getch();
        return 0;
    }

    while (1)
    {
        clr();
        printf("======= CUSTOMER MENU =======\n");
        printf("1. View Account Details\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Transfer Money\n");
        printf("5. Apply for Loan\n");
        printf("6. View Loan Status\n");
        printf("7. View Transaction History\n");
        printf("8. Logout\n");
        printf("Choice: ");

        switch (getch())
        {
        case '1':
            View_Account_Details(acc_id);
            break;
        case '2':
            Deposit_Money(acc_id);
            break;
        case '3':
            Withdraw_Money(acc_id);
            break;
        case '4':
            Transfer_Money(acc_id);
            break;
        case '5':
            Apply_for_Loan(acc_id);
            break;
        case '6':
            View_Loan_Status(acc_id);
            break;
        case '7':
            View_Transaction_History(acc_id);
            break;
        case '8':
            return 1;   /* logout */
        default:
            printf("\nInvalid choice.\n");
            Sleep(600);
            break;
        }
    }
}

#endif /* CORE_FUN_H */
