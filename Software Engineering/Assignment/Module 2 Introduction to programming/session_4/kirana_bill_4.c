#include <stdio.h>

#define GST_PERCENT 5

int main(void)
{
    const float DELIVERY_CHARGE = 20.50f;

    /* Customer details */
    int customer_id;
    float loyalty_points;
    char member_class;
    double discount_rate;

    /* Items: R = Rice, O = Oil, S = Salt */
    char item1_code = 'R';
    int quantity1;
    float rate1;

    char item2_code = 'O';
    int quantity2;
    float rate2;

    char item3_code = 'S';
    int quantity3;
    float rate3;

    /* The same target stored in two types */
    float target_float = 1234567.89;
    double target_double = 1234567.89;

    /* Input from the user */
    printf("Customer ID: ");
    scanf("%d", &customer_id);
    printf("Loyalty points: ");
    scanf("%f", &loyalty_points);
    printf("Member class (one letter): ");
    scanf(" %c", &member_class);
    printf("Discount rate (%%): ");
    scanf("%lf", &discount_rate);

    printf("Rice - quantity and rate: ");
    scanf("%d %f", &quantity1, &rate1);
    printf("Oil - quantity and rate: ");
    scanf("%d %f", &quantity2, &rate2);
    printf("Salt - quantity and rate: ");
    scanf("%d %f", &quantity3, &rate3);

    int cash;
    printf("Cash paid (Rs.): ");
    scanf("%d", &cash);
    printf("\n");

    /* Totals */
    float line_total1 = quantity1 * rate1;
    float line_total2 = quantity2 * rate2;
    float line_total3 = quantity3 * rate3;
    float subtotal = line_total1 + line_total2 + line_total3;
    float gst = subtotal * GST_PERCENT / 100.0;
    float grand_total = subtotal + gst;

    /* Change from cash, in whole rupees */
    int change = cash - (int)grand_total;
    int notes_100 = change / 100;
    int notes_50 = change % 100 / 50;
    int coins_10 = change % 100 % 50 / 10;
    int rupees_left = change % 10;

    /* Counters */
    int bill_no = 100;
    int stock1 = 20;

    printf("SHREE GANESH KIRANA STORE\n");
    printf("City: Ahmedabad\n");
    printf("Ph: 90********\n");
    printf("******************************\n");
    printf("TAX INVOICE\n");

    printf("Customer ID: %d\n", customer_id);
    printf("Loyalty Points: %.1f\n", loyalty_points);
    printf("Member Class: %c\n", member_class);
    printf("Discount Rate (%%): %.2f\n", discount_rate);
    printf("--------------------------------\n");

    printf("Item\tQty\tRate\tTotal\n");
    printf("%c\t%d\t%.2f\t%.2f\n", item1_code, quantity1, rate1, line_total1);
    printf("%c\t%d\t%.2f\t%.2f\n", item2_code, quantity2, rate2, line_total2);
    printf("%c\t%d\t%.2f\t%.2f\n", item3_code, quantity3, rate3, line_total3);
    printf("--------------------------------\n");
    printf("Subtotal:    Rs. %.2f\n", subtotal);
    printf("GST (%d%%):    Rs. %.2f\n", GST_PERCENT, gst);
    printf("Grand Total: Rs. %.2f\n", grand_total);
    printf("*************************************\n");

    printf("Cash: Rs. %d\n", cash);
    printf("Change: Rs. %d\n", change);
    printf("Rs.100 notes: %d\n", notes_100);
    printf("Rs.50 notes: %d\n", notes_50);
    printf("Rs.10 coins: %d\n", coins_10);
    printf("Rupees left over: %d\n", rupees_left);

    /* && is evaluated before || */
    printf("Free delivery: %d\n",
           subtotal > 250 || cash >= grand_total && quantity1 >= 3);
    printf("Free delivery (with parentheses): %d\n",
           (subtotal > 250 || cash >= grand_total) && quantity1 >= 3);

    printf("Bill no: %d\n", bill_no++);
    printf("Bill no: %d\n", ++bill_no);

    stock1 -= quantity1;
    printf("Stock after sale: %d\n", stock1);
    stock1--;
    printf("Stock after stock1--: %d\n", stock1);

    printf("--------------------------------\n");
    printf("Shop target (float):  %.2f\n", target_float);
    printf("Shop target (double): %.2f\n", target_double);
    printf("Bill settings: GST %d%%, Delivery Rs. %.2f, Type %c, Note: %s\n",
           GST_PERCENT, DELIVERY_CHARGE, 'R', "Thank you");

    printf("Thank you, visit again\n");
    return 0;
}
