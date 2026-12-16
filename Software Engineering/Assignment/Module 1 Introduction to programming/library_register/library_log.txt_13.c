#include <stdio.h>
#include <string.h>

#define BOOKS 8
#define LEN 30
#define REGISTER_FILE "library.txt"
#define LOG_FILE "library_log.txt"

struct Date {
    int day;
    int month;
    int year;
};

struct Book {
    int id;
    char title[LEN];
    char member[LEN];
    struct Date issue_date;
};

/* Prototypes */
void print_book(struct Book b);
void save_register(struct Book books[]);
void load_register(struct Book books[]);
void log_action(const char *action, int id, struct Date date);

int main(void)
{
    /* Default books, used when library.txt does not exist */
    struct Book books[BOOKS] = {
        {101, "Ocean_Notes",           "", {0, 0, 0}},
        {102, "Silent_Monsoon",        "", {0, 0, 0}},
        {103, "The_Paper_Kite",        "", {0, 0, 0}},
        {104, "Lanterns_of_Sundarpur", "", {0, 0, 0}},
        {105, "Clockwork_Garden",      "", {0, 0, 0}},
        {106, "Desert_Postman",        "", {0, 0, 0}},
        {107, "Midnight_Tiffin",       "", {0, 0, 0}},
        {108, "River_of_Stars",        "", {0, 0, 0}}
    };
    int i, choice, id, found;

    load_register(books);

    do {
        printf("\n1. Issue\n");
        printf("2. Return\n");
        printf("3. Show register\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            choice = 4;   /* stop if the input is not a number */
        }

        if (choice == 1 || choice == 2) {
            id = 0;
            printf("Book id: ");
            scanf("%d", &id);

            found = -1;
            for (i = 0; i < BOOKS; i++) {
                if (books[i].id == id) {
                    found = i;
                }
            }

            if (found == -1) {
                printf("No such book\n");
            } else if (choice == 1) {
                if (strlen(books[found].member) != 0) {
                    printf("Already issued to %s\n", books[found].member);
                } else {
                    char member[LEN] = "";
                    struct Date date = {0, 0, 0};

                    printf("Member name: ");
                    scanf("%29s", member);
                    printf("Issue date (dd mm yyyy): ");
                    scanf("%d %d %d", &date.day, &date.month, &date.year);

                    strcpy(books[found].member, member);
                    books[found].issue_date = date;
                    log_action("ISSUED", id, date);
                    printf("Issued: %d, %s, %02d/%02d/%d\n", id, member,
                           date.day, date.month, date.year);
                }
            } else {
                if (strlen(books[found].member) == 0) {
                    printf("This book was not issued\n");
                } else {
                    struct Date date = {0, 0, 0};

                    printf("Return date (dd mm yyyy): ");
                    scanf("%d %d %d", &date.day, &date.month, &date.year);

                    strcpy(books[found].member, "");
                    books[found].issue_date.day = 0;
                    books[found].issue_date.month = 0;
                    books[found].issue_date.year = 0;
                    log_action("RETURNED", id, date);
                    printf("Returned %s\n", books[found].title);
                }
            }
        } else if (choice == 3) {
            printf("\nRegister\n");
            for (i = 0; i < BOOKS; i++) {
                print_book(books[i]);
            }
        } else if (choice == 4) {
            save_register(books);
        } else {
            printf("Try again\n");
        }
    } while (choice != 4);

    return 0;
}

void print_book(struct Book b)
{
    if (strlen(b.member) == 0) {
        printf("%d  %-25s Available\n", b.id, b.title);
    } else {
        printf("%d  %-25s %s (%02d/%02d/%d)\n", b.id, b.title, b.member,
               b.issue_date.day, b.issue_date.month, b.issue_date.year);
    }
}

void save_register(struct Book books[])
{
    FILE *fp = fopen(REGISTER_FILE, "w");
    int i;

    if (fp == NULL) {
        printf("Could not save the register\n");
        return;
    }
    for (i = 0; i < BOOKS; i++) {
        /* A - stands for an empty member name */
        fprintf(fp, "%d %s %s %d %d %d\n", books[i].id, books[i].title,
                strlen(books[i].member) == 0 ? "-" : books[i].member,
                books[i].issue_date.day, books[i].issue_date.month,
                books[i].issue_date.year);
    }
    fclose(fp);
    printf("Register saved\n");
}

void load_register(struct Book books[])
{
    FILE *fp = fopen(REGISTER_FILE, "r");
    struct Book b;
    int i = 0;

    if (fp == NULL) {
        printf("No saved register, using default books\n");
        return;
    }
    while (i < BOOKS &&
           fscanf(fp, "%d %29s %29s %d %d %d", &b.id, b.title, b.member,
                  &b.issue_date.day, &b.issue_date.month,
                  &b.issue_date.year) == 6) {
        if (strcmp(b.member, "-") == 0) {
            strcpy(b.member, "");
        }
        books[i] = b;
        i++;
    }
    fclose(fp);
    printf("Register loaded\n");
}

void log_action(const char *action, int id, struct Date date)
{
    FILE *fp = fopen(LOG_FILE, "a");

    if (fp == NULL) {
        printf("Could not write the log\n");
        return;
    }
    fprintf(fp, "%s %d %02d/%02d/%d\n", action, id,
            date.day, date.month, date.year);
    fclose(fp);
}
