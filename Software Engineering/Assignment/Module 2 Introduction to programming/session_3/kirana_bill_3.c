#include <stdio.h>

#define GST_PERCENT 5

int main(void)
{
    const float DELIVERY_CHARGE = 20.50f;

    /* Customer details */
    int customer_id = 101;
    float loyalty_points = 250.5f;
    char member_class = 'G';
    double discount_rate = 2.5;

    /* Items: A = Atta, S = Sugar, T = Tea */
    char atta_code = 'A';
    int atta_qty = 2;
    float atta_rate = 245.00f;

    char sugar_code = 'S';
    int sugar_qty = 3;
    float sugar_rate = 46.50f;

    char tea_code = 'T';
    int tea_qty = 1;
    float tea_rate = 140.00f;

    /* The same target stored in two types */
    float target_float = 1234567.89;
    double target_double = 1234567.89;

    printf("SHREE GANESH KIRANA STORE\n");
    printf("City: Ahmedabad\n");
    printf("Ph: 90********\n");
    printf("--------------------------------\n");
    printf("TAX INVOICE\n");

    printf("Customer ID: %d\n", customer_id);
    printf("Loyalty Points: %.1f\n", loyalty_points);
    printf("Member Class: %c\n", member_class);
    printf("Discount Rate (%%): %.2f\n", discount_rate);
    printf("--------------------------------\n");

    printf("Item\tQty\tRate (Rs.)\n");
    printf("%c\t%d\t%.2f\n", atta_code, atta_qty, atta_rate);
    printf("%c\t%d\t%.2f\n", sugar_code, sugar_qty, sugar_rate);
    printf("%c\t%d\t%.2f\n", tea_code, tea_qty, tea_rate);
    printf("--------------------------------\n");

    printf("Shop target (float):  %.2f\n", target_float);
    printf("Shop target (double): %.2f\n", target_double);
    printf("Bill settings: GST %d%%, Delivery Rs. %.2f, Type %c, Note: %s\n",
           GST_PERCENT, DELIVERY_CHARGE, 'R', "Thank you");

    printf("Thank you, visit again\n");
    return 0;
}
