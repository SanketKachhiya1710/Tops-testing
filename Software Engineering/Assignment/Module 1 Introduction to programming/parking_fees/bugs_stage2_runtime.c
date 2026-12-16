#include <stdio.h>

int main(void)
{
    char t = ' ';
    int h = 0, f = 0;

    printf("DEBUG: start\n");
    fflush(stdout);
    printf("Vehicle type (T/F): ");
    scanf(" %c", &t);
    printf("DEBUG: type = %c\n", t);
    printf("Hours parked: ");
    fflush(stdout);
    scanf("%d", h);

    printf("DEBUG: hours = %d\n", h);

    if (h < 1) {
        printf("Error: hours must be at least 1\n");
    } else if (t == 'T') {
        f = (h - 1) * 10;
        printf("Fee: Rs. %d\n", f);
    } else if (t == 'F') {
        f = h * 30;
        printf("Fee: Rs. %d\n", f);
    } else {
        printf("Error: type must be T or F\n");
    }

    return 0;
}
