#ifndef BASIC_FUN_H
#define BASIC_FUN_H

#include "declaration.h"

/* ─────────────────────────────────────────────────────────────────
   Strip trailing '\n' or '\r' (left by fgets)
   ───────────────────────────────────────────────────────────────── */
void remove_newline(char *s)
{
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r'))
        s[--len] = '\0';
}

/* ─────────────────────────────────────────────────────────────────
   Clear the console screen
   ───────────────────────────────────────────────────────────────── */
void clr(void)
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* ─────────────────────────────────────────────────────────────────
   Timed exit
   ───────────────────────────────────────────────────────────────── */
void end(void)
{
    printf("\n\t\tExiting in 3 seconds...\n");
    Sleep(3000);
    exit(0);
}

/* ─────────────────────────────────────────────────────────────────
   login()
   Authenticate a customer against Account.bin.
   On success  : stores matched acc_id in *out_acc_id, returns 1.
   On failure  : returns 0.

   FIX: was using undeclared globals 'fp_accounts' and 'out_acc_id';
        now uses global fp_Account and the out-parameter correctly.
   ───────────────────────────────────────────────────────────────── */
int login(int *out_acc_id)
{
    int     acc_id_input;
    char    input_pass[20];
    Account acc;
    int     found = 0;

    clr();
    printf("======= CUSTOMER LOGIN =======\n");

    printf("Account ID : ");
    scanf("%d", &acc_id_input);
    getchar();   /* consume the '\n' left by scanf */

    printf("Password   : ");
    fgets(input_pass, sizeof(input_pass), stdin);
    remove_newline(input_pass);

    rewind(fp_Account);
    while (fread(&acc, sizeof(Account), 1, fp_Account) == 1)
    {
        if (acc.acc_id == acc_id_input && acc.is_active == 1)
        {
            found = 1;
            if (strcmp(acc.password, input_pass) == 0)
            {
                printf("\nLogin successful. Welcome, %s!\n", acc.name);
                Sleep(800);
                if (out_acc_id != NULL)
                    *out_acc_id = acc_id_input;
                return 1;
            }
            else
            {
                printf("\nIncorrect password.\n");
                getch();
                return 0;
            }
        }
    }

    if (!found)
        printf("\nAccount ID %d not found.\n", acc_id_input);

    getch();
    return 0;
}

#endif /* BASIC_FUN_H */
