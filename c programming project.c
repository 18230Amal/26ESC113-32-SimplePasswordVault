
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main()
{
    char site[100][30], username[100][30], password[100][30];
    char searchSite[30], maskedPassword[30];
    int choice, count = 0, i, j, found, hasDigit, len;

    while (1)
    {
        printf("\n===== SIMPLE PASSWORD VAULT =====\n");
        printf("1. Add entry\n2. View all entry\n3. Search entry\n4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Please enter a number.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice)
        {
            case 1:
                if (count < 100)
                {
                    printf("Enter site name: ");
                    scanf("%29s", site[count]);

                    printf("Enter Username: ");
                    scanf("%29s", username[count]);

                    do
                    {
                        hasDigit = 0;
                        printf("Enter Password (minimum 8 characters and one digit): ");
                        scanf("%29s", password[count]);
                        len = strlen(password[count]);

                        for (i = 0; i < len; i++)
                            if (isdigit((unsigned char)password[count][i]))
                                hasDigit = 1;

                        if (len < 8 || hasDigit == 0)
                            printf("Invalid password! Try again.\n");

                    } while (len < 8 || hasDigit == 0);

                    count++;
                    printf("\nEntry added successfully\n");
                }
                else
                    printf("\nVault is full\n");
                break;

            case 2:
                if (count == 0)
                    printf("\nNo entries available\n");
                else
                {
                    printf("\n===== SAVED ENTRIES =====\n");
                    printf("%-5s %-15s %-15s %s\n",
                           "No.", "Site", "Username", "Password");

                    for (i = 0; i < count; i++)
                    {
                        len = strlen(password[i]);

                        for (j = 0; j < len - 2; j++)
                            maskedPassword[j] = '*';

                        maskedPassword[len - 2] = password[i][len - 2];
                        maskedPassword[len - 1] = password[i][len - 1];
                        maskedPassword[len] = '\0';

                        printf("%-5d %-15.15s %-15.15s %s\n",
                               i + 1, site[i], username[i], maskedPassword);
                    }
                }
                break;

            case 3:
                if (count == 0)
                {
                    printf("\nNo entries available\n");
                    break;
                }

                printf("Enter site name to search: ");
                scanf("%29s", searchSite);

                found = 0;

                for (i = 0; i < count; i++)
                {
                    j = 0;
                    while (site[i][j] == searchSite[j] && site[i][j] != '\0')
                        j++;

                    if (site[i][j] == '\0' && searchSite[j] == '\0')
                    {
                        printf("\nEntry found\n");
                        printf("Site Name : %s\n", site[i]);
                        printf("Username : %s\n", username[i]);
                        printf("Password : ");

                        len = strlen(password[i]);

                        for (j = 0; j < len - 2; j++)
                            printf("*");

                        printf("%s\n", password[i] + len - 2);
                        found = 1;
                        break;
                    }
                }

                if (found == 0)
                    printf("\nEntry not found\n");
                break;

            case 4:
                printf("\nThank you for using Password Vault!\n");
                return 0;

            default:
                printf("\nInvalid choice! Try again.\n");
        }
    }

    return 0;
}
