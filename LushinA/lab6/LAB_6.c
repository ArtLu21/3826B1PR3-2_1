#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>

double fact(int n) {
    double res = 1.0;
    int i = 1;
    while (i<=n) {
        res*=i;
        i++;
    }
    return res;
}

double Tpow(double x, int p) {
    double res = 1.0;
    int i = 0;
    while (i<p) {
        res *= x;
        i++;
    }
    return res;
}

double Tsin(double x, double eps, int max_n, int* used_n) {
    double sum = 0.0;
    int n = 1;
    int sign = 1;
    int p = 2*(n-1) +1;
    double term =sign*Tpow(x, p)/fact(p);

    while (n <= max_n && fabs(term) >= eps && p <= 170) {
        sum = term+sum;
        n++;
        sign = -sign;
        p = 2 *(n-1) + 1;
        term = sign * Tpow(x, p)/fact(p);
    }

    *used_n =n -1;
    return sum;
}

double Tcos(double x, double eps, int max_n, int* used_n) {
    double sum = 0.0;
    int n = 1;
    int sign = 1;
    int p = 2 * (n - 1);
    double term = sign * Tpow(x, p) / fact(p);

    while (n <= max_n && fabs(term) >= eps && p <= 170) {
        sum += term;
        n++;
        sign = -sign;
        p = 2 * (n - 1);
        term = sign * Tpow(x, p) / fact(p);
    }

    *used_n = n - 1;
    return sum;
}

double Texp(double x, double eps, int max_n, int* used_n) {
    double sum = 0.0;
    int n = 1;
    int p = n - 1;
    double term = Tpow(x, p) / fact(p);

    while (n <= max_n && fabs(term) >= eps && p <= 170) {
        sum += term;
        n++;
        p = n - 1;
        term = Tpow(x, p) / fact(p);
    }

    *used_n = n - 1;
    return sum;
}

void clear_input() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void mode_single(double (*f)(double, double, int, int*), double (*std_f)(double)) {
    double x,eps;
    int max_n,used_n = 0;

    printf("Enter x: ");
    while (scanf("%lf", &x) != 1) {
        clear_input();
        printf("Wrong input! Enter x: ");
    }

    printf("Enter accuracy > 0.000001: ");
    while (scanf("%lf", &eps) != 1 || eps < 0.000001) {
        clear_input();
        printf("Wrong input! Enter accuracy > 0.000001: ");
    }

    printf("Enter max number of terms 1 to 1000: ");
    while (scanf("%d", &max_n) != 1 || max_n < 1 || max_n > 1000) {
        clear_input();
        printf("Enter number from 1 to 1000: ");
    }

    double exact = std_f(x);
    double approx = f(x,eps,max_n, &used_n);
    double diff =fabs(exact-approx);

    printf("\nReference value: %.6lf\n",exact);
    printf("Calculated value: %.6lf\n",approx);
    printf("Difference: %.6lf\n", diff);
    printf("Terms calculated: %d\n", used_n);
}

void mode_series(double (*f)(double,double,int, int*), double (*std_f)(double)) {
    double x;
    int n_max,temp_n = 0;

    printf("Enter x: ");
    while (scanf("%lf", &x) != 1) {
        clear_input();
        printf("Enter x : ");
    }

    printf("Enter number of 1 to 25: ");
    while (scanf("%d", &n_max) != 1 || n_max < 1 || n_max > 25) {
        clear_input();
        printf("Enter number from 1 to 25: ");
    }

    double exact = std_f(x);
    printf("\nReference value: %.6lf\n\n", exact);
    printf("Terms   Calculated    Difference\n");

    for (int i = 1; i <= n_max; i++) {
        double approx = f(x, 0.0, i,&temp_n);
        double diff = fabs(exact - approx);
        printf("%d  %.6lf   %.6lf\n", i,approx,diff);
    }
}

int main() {
    int mode, func_choice, again = 1;
    double (*my_func)(double, double, int, int*) = NULL;
    double (*std_func)(double)=NULL;

    while (again == 1) {
        printf("\nMode:\n");
        printf("1) Single calculation\n");
        printf("2) Series experiment\n");
        printf("Choice: ");
        while (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2)) {
            clear_input();
            printf("Error! Enter 1 or 2: ");
        }

        printf("\nSelect function:\n");
        printf("1) sin(x)\n");
        printf("2) cos(x)\n");
        printf("3) exp(x)\n");
        printf("Choice: ");
        while (scanf("%d", &func_choice) != 1 ||func_choice<1 || func_choice>3) {
            clear_input();
            printf("Error! Enter 1, 2 or 3: ");
        }

        switch (func_choice) {
        case 1:
            my_func=Tsin;
            std_func=sin;
            break;
        case 2:
            my_func=Tcos;
            std_func=cos;
            break;
        case 3:
            my_func=Texp;
            std_func=exp;
            break;
        }

        if (mode==1) {
            mode_single(my_func,std_func);
        }
        else {
            mode_series(my_func,std_func);
        }

        printf("\nDo you want to continue? (1- Yes, 2- No): ");
        while (scanf("%d", &again)!= 1 || (again!=1 && again!=2)) {
            clear_input();
            printf("Error! Enter 1 or 2: ");
        }
    }

    return 0;
}
