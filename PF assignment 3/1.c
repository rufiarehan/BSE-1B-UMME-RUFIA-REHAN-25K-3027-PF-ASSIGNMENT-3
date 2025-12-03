#include <stdio.h>

float calculateRepayment(float loan, float rate, int years, float installment, int year)
{
   
    if (loan <= 0 || years == 0)
        return 0;

   
    loan = loan + (loan * rate / 100);

   
    loan = loan - installment;
    if (loan < 0)
        loan = 0;

    printf("Year %d: Remaining loan = %.2f\n", year, loan);

   
    return installment + calculateRepayment(loan, rate, years - 1, installment, year + 1);
}

int main()
{
    float loan = 100000;
    float rate = 5;
    int years = 3;

    float installment = loan / years;

    float total = calculateRepayment(loan, rate, years, installment, 1);

    printf("\nTotal repayment = %.2f\n", total);

    return 0;
}

