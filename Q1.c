//Haris Jawaid 25K-3005 BSE-1B
//Question 1

#include <stdio.h>

float calculateRepayment(float loan, float interestRate, int years) {
    static int year = 1;

    if (loan <= 0 || years == 0) {
        year = 1; 
        return 0;
    }

    float installment = loan / years;

    float interest = loan * (interestRate / 100.0);
    
    float payment = installment + interest;

    loan -= installment;

    printf("Year %d: Remaining loan = %.2f\n", year, loan);
    year++;
    // Recursive call for remaining years
    return payment + calculateRepayment(loan, interestRate, years - 1);
}


float calculateRepaymentExtra(float loan, float interestRate, int years, float extraPayment) {
    static int year = 1;

    if (loan <= 0 || years == 0) {
        year = 1;
        return 0;
    }

    float installment = loan / years;
    float totalPrincipal = installment + extraPayment;

    if (totalPrincipal > loan)
        totalPrincipal = loan;

    float interest = loan * (interestRate / 100.0);
    float payment = totalPrincipal + interest;

    loan -= totalPrincipal;

    printf("Year %d: Remaining loan = %.2f (Extra Payment = %.2f)\n",
           year, loan, extraPayment);
    year++;

    return payment + calculateRepaymentExtra(loan, interestRate, years - 1, extraPayment);
}


int main() {
 
    float loan, rate;
    int years;
    printf("Enter loan amount: ");
    scanf("%f", &loan);
    printf("Enter annual interest rate (in percentage): ");
    scanf("%f", &rate);
    printf("Enter number of years to repay: ");
    scanf("%d", &years);

    printf("=== Normal Recursive Repayment (As Question Requires) ===\n");
    float total = calculateRepayment(loan, rate, years);
    printf("\nTotal repayment over %d years = %.2f\n\n", years, total);

    printf("\n=== Extended Recursive Repayment (With Extra Yearly Payment) ===\n");
    float extra;
    printf("Enter extra yearly payment amount: ");
    scanf("%f", &extra);
    float extendedTotal = calculateRepaymentExtra(loan, rate, years, extra);
    printf("\nTotal repayment with extra payments = %.2f\n", extendedTotal);

    return 0;
}
