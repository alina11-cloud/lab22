#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>

typedef double (*TFun)(double);

double y_x(double);
double v_x(double);
double s_x(double);
void t_rez(TFun, double, double, double);
void write_file(TFun, double, double, double);
int task_1();
int calculate(TFun prtf, double* x, int n);
int homework();

int main() {
    setlocale(LC_ALL, "RUS");
    task_1();
    homework();
    return 0;
}

double y_x(double x) {
    if (x > 0)
        return log(sqrt(pow(x, 3)));
    else
        return 0.0;
}
double v_x(double x) {
    if (x > 1) {
        return sqrt(tan(x * x - 1));
    }
    else if (x >= 0 && x <= 1) {
        return -2 * x;
    }
    else {
        return exp(cos(x));
    }
}

double s_x(double x) {
    if (x == -1)
        return 0.0;
    double t = (x - 1) / (x + 1);
    return t + pow(t, 3) / 3.0 + pow(t, 5) / 5.0 + pow(t, 7) / 7.0;
}

void t_rez(TFun f, double xn, double xk, double h) {
    printf("%-15s %-15s\n", "x", "y");
    printf("-----------------------------\n");

    for (double x = xn; x <= xk; x += h)
        printf("x = %8.2lf, y = %10.4lf\n", x, f(x));
}

void write_file(TFun f, double a, double b, double h) {
    FILE* file = fopen("dat.txt", "w");

    if (file == NULL) {
        printf("Ошибка открытия файла\n");
        return;
    }
    for (double x = a; x <= b; x += h) {
        fprintf(file, "%.2lf, %.4lf\n", x, f(x));
    }
    fclose(file);
    printf("Данные успешно записаны в dat.txt\n");
}

int task_1(void) {
    double a, b, h;
    int choice1, choice2;

    do {
        puts("\n-------- меню --------");
        puts("1 - вычислить значение функции");
        puts("2 - табулировать функцию");
        puts("3 - выполнить операцию");
        puts("4 - выход");
        puts("выберите действие:");

        scanf("%d", &choice1);

        if (choice1 == 4)
            break;

        if (choice1 < 1 || choice1 > 4) {
            puts("неверный выбор");
            continue;
        }

        puts("\nвыберите функцию:");
        puts("1 - Y(x)");
        puts("2 - V(x)");
        puts("3 - S(x)");

        scanf("%d", &choice2);

        TFun f;

        switch (choice2) {
        case 1:
            f = y_x;
            break;
        case 2:
            f = v_x;
            break;
        case 3:
            f = s_x;
            break;
        default:
            puts("Неверный выбор функции");
            continue;
        }

        if (choice1 == 1) {
            printf("Введите значение x: ");
            scanf("%lf", &a);
            printf("Результат: %.4lf\n", f(a));
        }
        else {
            printf("Введите a, b, h: ");
            scanf("%lf%lf%lf", &a, &b, &h);

            if (a > b || h <= 0) {
                puts("Некорректные границы или шаг");
                continue;
            }

            if (choice1 == 2)
                t_rez(f, a, b, h);
            else if (choice1 == 3)
                write_file(f, a, b, h);
        }

    } while (choice1 != 4);

    return 0;
}

int homework(void) {
    double x[100];
    int n, choice;
    TFun f;

    puts("Выберите функцию:");
    puts("1 - Y(x)");
    puts("2 - V(x)");
    puts("3 - S(x)");
    printf("Ваш выбор: ");
    if (scanf("%d", &choice) != 1)
        return 1;

    switch (choice) {
    case 1:
        f = y_x;
        break;
    case 2:
        f = v_x;
        break;
    case 3:
        f = s_x;
        break;
    default:
        puts("Неверный выбор функции.");
        return 1;
    }

    printf("Введите количество элементов массива: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 100) {
        puts("Некорректный размер массива.");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("x[%d] = ", i);
        if (scanf("%lf", &x[i]) != 1)
            return 1;
    }

    calculate(f, x, n);
    return 0;
}


int calculate(TFun prtf, double* x, int n) {
    int pos = 0, neg = 0;
    double y;

    for (int i = 0; i < n; i++) {
        y = prtf(x[i]);

        if (y > 0)
            pos = 1;

        if (y < 0)
            neg = 1;
    }

    return pos && neg;
}