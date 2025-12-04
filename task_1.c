#include <stdio.h>
#include <math.h>

double calculateRepayment(double loan, double rate, int years, double annualPayment) {
    printf("Year %d: Processing loan of %.2f with payment %.2f\n", years, loan, annualPayment);
    if (years <= 0 || loan <= 0) {
        if (loan <= 0) {
            printf("The loan is fully paid off.\n");
        } else {
            printf("End of term. Final balance: %.2f\n", loan);
        }
        return loan;
    }

    double interest = loan * (rate / 100.0);
    double remaining = loan + interest - annualPayment;

    if (remaining < 0) {
        remaining = 0;
    }

    return calculateRepayment(remaining, rate, years - 1, annualPayment);
}

void traceExample() {
    double principal = 100000;
    double interestRate = 5.0;
    int term = 3;
    double payment = 40000;
    printf("Tracing loan of %.2f at %.1f%% over %d years with %.2f annual payment.\n\n", principal, interestRate, term, payment);
    calculateRepayment(principal, interestRate, term, payment);
}

int main() {
    traceExample();
    return 0;
}

