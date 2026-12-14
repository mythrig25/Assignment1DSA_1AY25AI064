#include <stdio.h>

typedef struct {
    int degree;
    float coef[101];
} Polynomial;

Polynomial addPolynomials(Polynomial first, Polynomial second) {
    Polynomial result;
    int i;

    result.degree = first.degree > second.degree ? first.degree : second.degree;

    for (i = 0; i <= result.degree; i++) {
        int power = result.degree - i;
        float value1 = power <= first.degree ? first.coef[first.degree - power] : 0;
        float value2 = power <= second.degree ? second.coef[second.degree - power] : 0;
        result.coef[i] = value1 + value2;
    }

    return result;
}

void printPolynomial(Polynomial p) {
    int i, isFirst = 1;

    for (i = 0; i <= p.degree; i++) {
        float value = p.coef[i];
        int power = p.degree - i;

        if (value == 0)
            continue;

        if (!isFirst && value > 0)
            printf(" + ");
        else if (value < 0)
            printf(isFirst ? "-" : " - ");

        if (value < 0)
            value = -value;

        if (power == 0)
            printf("%g", value);
        else if (power == 1)
            printf("%gx", value);
        else
            printf("%gx^%d", value, power);

        isFirst = 0;
    }

    if (isFirst)
        printf("0");

    printf("\\n");
}

Polynomial inputPolynomial(void) {
    Polynomial p;
    int i;

    printf("Enter degree: ");
    if (scanf("%d", &p.degree) != 1 || p.degree < 0 || p.degree > 100) {
        printf("Invalid degree.\\n");
        p.degree = -1;
        return p;
    }

    printf("Enter coefficients from highest degree to constant:\\n");
    for (i = 0; i <= p.degree; i++) {
        if (scanf("%f", &p.coef[i]) != 1) {
            p.degree = -1;
            return p;
        }
    }

    return p;
}

int main(void) {
    Polynomial poly1, poly2, sum;

    printf("First polynomial:\\n");
    poly1 = inputPolynomial();
    if (poly1.degree < 0)
        return 1;

    printf("Second polynomial:\\n");
    poly2 = inputPolynomial();
    if (poly2.degree < 0)
        return 1;

    sum = addPolynomials(poly1, poly2);

    printf("A(x) = ");
    printPolynomial(poly1);

    printf("B(x) = ");
    printPolynomial(poly2);

    printf("A(x) + B(x) = ");
    printPolynomial(sum);

    return 0;
}
