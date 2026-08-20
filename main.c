#include <stdio.h>
#include <stdlib.h>

double total(const double values[], int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) sum += values[i];
    return sum;
}

double maximum(const double values[], int n) {
    double max = values[0];
    for (int i = 1; i < n; i++)
        if (values[i] > max) max = values[i];
    return max;
}

double minimum(const double values[], int n) {
    double min = values[0];
    for (int i = 1; i < n; i++)
        if (values[i] < min) min = values[i];
    return min;
}

int main(void) {
    int n;

    printf("Number of transactions (1-100): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 100) {
        fprintf(stderr, "Invalid transaction count.\n");
        return EXIT_FAILURE;
    }

    double values[100];

    for (int i = 0; i < n; i++) {
        printf("Transaction %d amount: ", i + 1);
        if (scanf("%lf", &values[i]) != 1 || values[i] < 0) {
            fprintf(stderr, "Invalid amount.\n");
            return EXIT_FAILURE;
        }
    }

    double sum = total(values, n);
    printf("\nTotal: %.2f\n", sum);
    printf("Average: %.2f\n", sum / n);
    printf("Minimum: %.2f\n", minimum(values, n));
    printf("Maximum: %.2f\n", maximum(values, n));

    int above = 0;
    for (int i = 0; i < n; i++)
        if (values[i] >= 100.0) above++;

    printf("Transactions >= 100: %d\n", above);
    return EXIT_SUCCESS;
}
