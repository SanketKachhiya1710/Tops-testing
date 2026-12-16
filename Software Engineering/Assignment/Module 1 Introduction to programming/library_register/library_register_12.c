#include <stdio.h>
#include <string.h>

#define BOOKS 8
#define LEN 30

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
void swap_ints(int *a, int *b);
void find_most_overdue(int *days, int count, int *position);

int main(void)
{
    struct Book book;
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
    int fine_days[BOOKS] = {3, 0, 7, 12, 1, 5, 0, 9};
    int *p, *ptr;
    int books_issued, total_fine, position;
    int i, choice, id, found;

    /* One Book variable, filled completely */
    book.id = 100;
    strcpy(book.title, "Sample_Book");
    strcpy(book.member, "Asha");
    book.issue_date.day = 12;
    book.issue_date.month = 10;
    book.issue_date.year = 2026;

    printf("Id: %d\n", book.id);
    printf("Title: %s\n", book.title);
    printf("Member: %s\n", book.member);
    printf("Issued: %02d/%02d/%d\n", book.issue_date.day,
           book.issue_date.month, book.issue_date.year);

    printf("\nRegister\n");
    for (i = 0; i < BOOKS; i++) {
        print_book(books[i]);
    }

    do {
        printf("\n1. Issue a book\n");
        printf("2. Return a book\n");
        printf("3. Show register\n");
        printf("4. Exit\n");
        printf("5. Fine report\n");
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

                    printf("Member name: ");
                    scanf("%29s", member);
                    strcpy(books[found].member, member);
                    printf("Issue date (dd mm yyyy): ");
                    scanf("%d %d %d", &books[found].issue_date.day,
                          &books[found].issue_date.month,
                          &books[found].issue_date.year);
                    printf("Issued: %d, %s, %02d/%02d/%d\n",
                           books[found].id, books[found].member,
                           books[found].issue_date.day,
                           books[found].issue_date.month,
                           books[found].issue_date.year);
                }
            } else {
                if (strlen(books[found].member) == 0) {
                    printf("This book was not issued\n");
                } else {
                    strcpy(books[found].member, "");
                    books[found].issue_date.day = 0;
                    books[found].issue_date.month = 0;
                    books[found].issue_date.year = 0;
                    printf("Returned %s\n", books[found].title);
                }
            }
        }

        if (choice == 2 || choice == 3) {
            printf("\nRegister\n");
            for (i = 0; i < BOOKS; i++) {
                print_book(books[i]);
            }
        } else if (choice == 5) {
            /* Fines, using pointer arithmetic */
            p = fine_days;
            total_fine = 0;
            printf("\nOverdue days\n");
            for (i = 0; i < BOOKS; i++) {
                printf("%s: %d\n", books[i].title, *(p + i));
                total_fine += *(p + i) * 2;
            }
            printf("Total fine: Rs. %d\n", total_fine);

            /* Change a variable through a pointer */
            books_issued = 5;
            ptr = &books_issued;
            printf("\nbooks_issued: %d\n", books_issued);
            printf("Address: %p\n", (void *)ptr);
            printf("Value through pointer: %d\n", *ptr);
            *ptr = 6;
            printf("books_issued now: %d\n", books_issued);

            /* Swap the first and last values */
            printf("\nBefore swap:");
            for (i = 0; i < BOOKS; i++) {
                printf(" %d", *(p + i));
            }
            swap_ints(&fine_days[0], &fine_days[BOOKS - 1]);
            printf("\nAfter swap: ");
            for (i = 0; i < BOOKS; i++) {
                printf(" %d", *(p + i));
            }
            /* Swap back so each book keeps its own days */
            swap_ints(&fine_days[0], &fine_days[BOOKS - 1]);

            find_most_overdue(fine_days, BOOKS, &position);
            printf("\n\nMost overdue: %s (%d days)\n",
                   books[position].title, fine_days[position]);
        } else if (choice != 1 && choice != 4) {
            printf("Try again\n");
        }
    } while (choice != 4);

    return 0;
}

/* b is a copy, so the original book cannot change here */
void print_book(struct Book b)
{
    if (strlen(b.member) == 0) {
        printf("%d  %-25s Available\n", b.id, b.title);
    } else {
        printf("%d  %-25s %s (%02d/%02d/%d)\n", b.id, b.title, b.member,
               b.issue_date.day, b.issue_date.month, b.issue_date.year);
    }
}

void swap_ints(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void find_most_overdue(int *days, int count, int *position)
{
    int i;

    *position = 0;
    for (i = 1; i < count; i++) {
        if (*(days + i) > *(days + *position)) {
            *position = i;
        }
    }
}
