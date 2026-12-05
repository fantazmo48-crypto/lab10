#include <stdio.h>
#include <locale.h>
#include <math.h>
#define PI 3.14159265358979323846

int main()
{
    setlocale(LC_ALL, ".UTF-8");
    FunctionWork1();
    FunctionWorkVar2();
    FunctionAdditionWork2();
    Homework();
    return 0;
}

//Определение функции F1(x) [обозначена как fa]
double fa(double x) {
    double y;
    if (x <= 3) {
        y = x * x - 3 * x + 9;
    }
    else {
        y = 1.0 / (pow(x, 3) + 3);
    }
    return y;
}

//Определение функции F2(x) [обозначена как fb]
double fb(double x) {
    double y;
    y = x * exp(sin(x * x));
    return y;
}

int FunctionWork1() 
{
    double x;
    int choice;
    puts("Задание 1\n");
    printf_s("Введите значение x: ");
    if (scanf_s("%lf", &x) != 1) {
        printf_s("Ошибка ввода числа!\n");
        return 1;
    }

    //Вычисление значений функций
    double a = fa(x);
    double b = fb(x);

    printf_s("\n*** МЕНЮ ***\n");
    printf_s("1. Расчет функции fa(x)\n");
    printf_s("2. Расчет функции fb(x)\n");
    printf_s("3. Произведение fa(x) * fb(x)\n");
    printf_s("4. Разность квадратов fa(x)^2 - fb(x)^2\n");
    printf_s("5. Удвоенная сумма 2 * (fa(x) + fb(x))\n");
    printf_s("6. Показать все результаты одновременно\n");
    printf_s("Выберите пункт меню (1-6): ");
    scanf_s("%d", &choice);

    printf_s("\n*** РЕЗУЛЬТАТЫ ***\n");

    switch (choice) {
    case 1:
        //Вывод fa(x)
        printf_s("fa(x) = %lf\n\n\n\n", a);
        break;

    case 2:
        //Вывод fb(x)
        printf_s("fb(x) = %lf\n\n\n\n", b);
        break;

    case 3:
        //Произведение
        printf_s("Произведение = %lf\n\n\n\n", a * b);
        break;

    case 4:
        //Разность квадратов: a^2 - b^2
        printf_s("Разность квадратов = %lf\n\n\n\n", (a * a) - (b * b));
        break;

    case 5:
        //Удвоенная сумма: 2 * (a + b)
        printf_s("Удвоенная сумма = %lf\n\n\n\n", 2 * (a + b));
        break;

    case 6:
        //Вывод значений обеих функций
        printf_s("fa(x)=%lf\nfb(x)=%lf\n", a, b);

        //Вывод всех операций с пояснениями
        printf_s("Произведение: %lf\nРазность квадратов: %lf\nУдвоенная сумма: %lf\n\n\n\n",
            a * b, (a * a) - (b * b), 2 * (a + b));
        break;

    default:
        printf_s("Неверный выбор пункта меню!\n\n\n\n");
        break;
    }

    return 0;
}

//Функция вычисления синуса по числу членов ряда N
double sin_n(double x, int N) {
    double sum = 0.0;
    double term = x; // Первое слагаемое ряда (при k=1: x^1 / 1!)

    for (int k = 1; k <= N; k++) {
        sum += term;
        // Рекуррентная формула для следующего члена ряда для экономии вычислений:
        // term_{k} = - term_{k-1} * x^2 / ((2*k) * (2*k + 1))
        term *= -1.0 * x * x / ((2 * k) * (2 * k + 1));
    }
    return sum;
}

//Функция вычисления синуса с заданной точностью eps (ряд Маклорена)
double sin_eps(double x, double eps) {
    double sum = 0.0;
    double term = x;
    int k = 1;

    // Суммируем, пока модуль очередного слагаемого больше заданной точности
    while (fabs(term) > eps) {
        sum += term;
        term *= -1.0 * x * x / ((2 * k) * (2 * k + 1));
        k++;
    }
    return sum;
}

int FunctionWorkVar2() 
{
    double x, eps;
    int N;
    puts("Задание 2\n");
    printf_s("Введите значение x (в радианах): ");
    if (scanf_s("%lf", &x) != 1) return 1;

    printf_s("Введите количество членов ряда N: ");
    if (scanf_s("%d", &N) != 1 || N <= 0) return 1;

    printf_s("Введите точность eps (например, 0.000001): ");
    if (scanf_s("%lf", &eps) != 1 || eps <= 0) return 1;

    //Стандартная функция
    double std_result = sin(x);

    //Функция по количеству членов N
    double n_result = sin_n(x, N);

    //Функция по точности eps
    double eps_result = sin_eps(x, eps);

    printf_s("\n*** СРАВНЕНИЕ РЕЗУЛЬТАТОВ ***\n");
    printf_s("1. Стандартная sin(x)         = %.10lf\n", std_result);
    printf_s("2. Через ряд sin_n (N = %d)    = %.10lf (отклонение: %.2e)\n",
        N, n_result, fabs(std_result - n_result));
    printf_s("3. С точностью sin_eps (%.1e)  = %.10lf (отклонение: %.2e)\n\n\n\n",
        eps, eps_result, fabs(std_result - eps_result));

    return 0;
}

//Стандартная реализация (в Си нет функции acot, используем формулу через atan)
double acot_std(double x) {
    return (PI / 2.0) - atan(x);
}

//Функция расчета через N членов ряда
double acot_n(double x, int N) {
    double sum = PI / 2.0;
    double term = -x; // Первый член ряда при n=0: (-1)^1 * x^1 / 1

    for (int n = 0; n < N; n++) {
        sum += term;
        // Рекуррентная формула для следующего члена:
        // Умножаем на -x^2 и корректируем знаменатель (2n+1)/(2n+3)
        term = term * (-x * x) * (2 * n + 1) / (2 * n + 3);
    }
    return sum;
}

//Функция расчета с точностью eps
double acot_eps(double x, double eps) {
    double sum = PI / 2.0;
    double term = -x;
    int n = 0;

    while (fabs(term) > eps) {
        sum += term;
        term = term * (-x * x) * (2 * n + 1) / (2 * n + 3);
        n++;
    }
    return sum;
}

int FunctionAdditionWork2() 
{

    double x, eps;
    int N;
    puts("Задание 2.1\n");
    printf_s("Расчет arcctg(x) по ряду Маклорена (для |x| <= 1)\n");
    printf_s("Введите x (-1 <= x <= 1): ");
    scanf_s("%lf", &x);

    // Проверка условия сходимости ряда
    if (fabs(x) > 1) {
        printf_s("Ошибка: ряд сходится только при |x| <= 1\n");
        return 1;
    }

    printf_s("Введите количество членов ряда N: ");
    scanf_s("%d", &N);

    printf_s("Введите точность eps (например, 0.0001): ");
    scanf_s("%lf", &eps);

    double res1 = acot_std(x);
    double res2 = acot_n(x, N);
    double res3 = acot_eps(x, eps);

    printf_s("\n*** РЕЗУЛЬТАТЫ ***\n");
    printf_s("1. Библиотечная функция:  %.10lf\n", res1);
    printf_s("2. Ряд (N членов):        %.10lf (разница: %.2e)\n", res2, fabs(res1 - res2));
    printf_s("3. Ряд (точность eps):    %.10lf (разница: %.2e)\n\n\n\n", res3, fabs(res1 - res3));

    return 0;
}

// 1. Функция расчета площади (тип float, как в задании)
float area_square(float a) {
    return a * a;
}

// 2. Функция рисования (принимает размеры и вид символа, как в задании)
void draw_square(int side, char sym) {
    printf_s("\nРисунок фигуры символом '%c':\n\n", sym);
    for (int i = 0; i < side; i++) {
        for (int j = 0; j < side; j++) {
            printf_s("%c ", sym);
        }
        printf_s("\n");
    }
}

// 3. Функция для вывода параметров (аналог get_radius, возвращает значение)
int get_fixed_size() {
    // Возвращает некий стандартный размер или константу для примера
    return 5;
}

// 4. Функция сравнения двух фигур по площади (аналог compare_round)
// Возвращает разницу между площадями двух квадратов
float compare_squares(float side1, float side2) {
    float s1 = area_square(side1);
    float s2 = area_square(side2);
    return (float)fabs(s1 - s2);
}

// Функция с определением
void print_definition() {
    printf_s("\nОпределение: Квадрат — это правильный четырехугольник со всеми равными сторонами.\n\n\n");
}

int Homework() 
{
    int choice;
    float a, b;
    char user_sym;
    puts("Домашняя работа\n");
    do {
        printf_s("\n*** МЕНЮ ***\n");
        printf_s("1. Рассчитать площадь квадрата\n");
        printf_s("2. Вывести определение фигуры\n");
        printf_s("3. Нарисовать фигуру выбранным символом\n");
        printf_s("4. Сравнить два квадрата (по площади)\n");
        printf_s("5. Вывести стандартный параметр (get_size)\n");
        printf_s("6. Выход\n");
        printf_s("Выберите действие: ");
        scanf_s("%d", &choice);
        puts("\n");

        switch (choice) {
        case 1:
            printf_s("Введите сторону квадрата: ");
            scanf_s("%f", &a);
            printf_s("Площадь: %.2f\n\n\n", area_square(a));
            break;
        case 2:
            print_definition();
            break;
        case 3:
            printf_s("Введите целую длину стороны для отрисовки: ");
            scanf_s("%d", &choice); // используем временную переменную
            printf_s("Введите символ для рисования: ");
            scanf_s(" %c", &user_sym);
            draw_square(choice, user_sym);
            break;
        case 4:
            printf_s("Введите сторону 1-го квадрата: ");
            scanf_s("%f", &a);
            printf_s("Введите сторону 2-го квадрата: ");
            scanf_s("%f", &b);
            printf_s("Разница площадей: %.2f\n\n\n", compare_squares(a, b));
            break;
        case 5:
            printf_s("Результат get_fixed_size(): %d\n\n\n", get_fixed_size());
            break;
        }
    } while (choice != 6);

    return 0;
}