#include <stdio.h>
#include <string.h>

#define BOOKS 8
#define LEN 30

int main(void)
{
    char titles[BOOKS][LEN];
    char issued_to[BOOKS][LEN];
    char title[LEN], member[LEN];
    int i, found, choice;

    strcpy(titles[0], "Ocean_Notes");
    strcpy(titles[1], "Silent_Monsoon");
    strcpy(titles[2], "The_Paper_Kite");
    strcpy(titles[3], "Lanterns_of_Sundarpur");
    strcpy(titles[4], "Clockwork_Garden");
    strcpy(titles[5], "Desert_Postman");
    strcpy(titles[6], "Midnight_Tiffin");
    strcpy(titles[7], "River_of_Stars");

    /* Every shelf starts free */
    for (i = 0; i < BOOKS; i++) {
        issued_to[i][0] = '\0';
    }

    for (i = 0; i < BOOKS; i++) {
        printf("%s (%zu)\n", titles[i], strlen(titles[i]));
    }

    do {
        printf("\n1. Search and issue\n");
        printf("2. Return a book\n");
        printf("3. Show register\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            choice = 4;   /* stop if the input is not a number */
        }

        if (choice == 1 || choice == 2) {
            title[0] = '\0';
            printf("Book title: ");
            scanf("%29s", title);

            found = -1;
            for (i = 0; i < BOOKS; i++) {
                if (strcmp(titles[i], title) == 0) {
                    found = i;
                }
            }

            if (found == -1) {
                printf("Not available\n");
            } else if (choice == 1) {
                printf("Found on shelf %d\n", found + 1);
                if (strlen(issued_to[found]) == 0) {
                    member[0] = '\0';
                    printf("Member name: ");
                    scanf("%29s", member);
                    strcpy(issued_to[found], member);
                    printf("Issued to %s\n", issued_to[found]);
                } else {
                    printf("Already issued to %s\n", issued_to[found]);
                }
            } else {
                if (strlen(issued_to[found]) == 0) {
                    printf("This book was not issued\n");
                } else {
                    strcpy(issued_to[found], "");
                    printf("Returned %s\n", titles[found]);
                }
            }
        }

        /* The register is shown after a return and on option 3 */
        if (choice == 2 || choice == 3) {
            printf("\nRegister\n");
            for (i = 0; i < BOOKS; i++) {
                if (strlen(issued_to[i]) == 0) {
                    printf("%d. %-25s Available\n", i + 1, titles[i]);
                } else {
                    printf("%d. %-25s %s\n", i + 1, titles[i], issued_to[i]);
                }
            }
        } else if (choice != 1 && choice != 4) {
            printf("Try again\n");
        }
    } while (choice != 4);

    return 0;
}
