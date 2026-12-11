# Домашняя работа 22      
# Варинат 6
# Условие: 
Реализовать функцию calculate (TFun prtf, double *x, int n), которая по заданной указателем prtf функции для значений массива х, размера n: Определяет максимальное значение функции

![](22.png)

# Код
```c
#include <stdio.h>
#include <math.h>

// 18

int calculate(TFun prtf, double* x, int n);
int homework();

int main() {
    setlocale(LC_ALL, "RUS");
    //task_1();
    homework();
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
```
        if (y < 0)
            neg = 1;
    }

    return pos && neg;
}
