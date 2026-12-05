# Домашние задания к работе 10 (Вариант 2) #
## Условие задачи ##

<img width="1000" height="750" alt="image" src="img/Homework.png" />

Создать программу, с помощью которой по индивидуальному варианту можно совершать несколько операций над фигурой
## 1. Алгоритм и блок-схема ##

### Алгоритм ###
Алгоритм программы заключается в выводе меню операций, с последующим выбором пользователем и вводом данных(если необходимо)
1. **Начало**

2. перед началом работы вводим следующие директивы для последующей работы с кодом:
```c
#include <stdio.h> //для операций ввода-вывода
```
```c
#include <locale.h> //для настройки локали, в частности, функции setlocale
```
```c
#include <math.h> //для математических функций
```
   
3. Реализуем функции за телом цикла, чтобы в последствии ссылаться на них при выборе нужного контейнера и операции в нём:

**Функция расчёта площади квадрата**
```c
float area_square(float a)
{
    return a * a;
}
```

**Функция рисования**
```c
void draw_square(int side, char sym)
{
    printf_s("\nРисунок фигуры символом '%c':\n\n", sym);
    for (int i = 0; i < side; i++)
    {
        for (int j = 0; j < side; j++)
        {
            printf_s("%c ", sym);
        }
        printf_s("\n");
    }
}
```

**Функция для вывода параметра**
```c
int get_fixed_size()
{
    // Возвращает некий стандартный размер или константу для примера
    return 5;
}
```

**Функция сравнения двух фигур**
```c
float compare_squares(float side1, float side2)
{
    float s1 = area_square(side1);
    float s2 = area_square(side2);
    return (float)fabs(s1 - s2);
}
```

**Функция с определением фигуры**
```c
void print_definition()
{
    printf_s("Определение: Квадрат — это правильный четырехугольник со всеми равными сторонами.");
}
```

4. Объявляем переменные через которые пользователь сможет выбрать пункт меню с нужной ему операцией, также переменные для сторон квадратов, и переменная для символа рисования:

```c
int choice;
float a, b;
char user_sym;
```

5. Создаём цикл do...while внутри которого содержатся "Меню", состоящее из 6 пунктов, ниже соответственно контейнеры, каждому из которых присуждается свой номер, что позволяет пользователю выбрать нужное действие:

```c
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
```
**После ввода пользователем числа осуществляется проверка `choice`, если число удовлетворят условию пользователю выведется контейнер с нужным ему индексом, в противном случае цикл завершается, работа программы завершается кодом 0** <br>
**В случае выбора 1 контейнера у пользователя запрашивается сторона квадрата** <br>
**В случае выбора 2 контейнера пользователю выводится определение квадрата** <br>
**В случае выбора 3 контейнера у пользователя запрашивается длина стороны квадрата, а также символ которым он будет нарисован** <br>
**В случае выбора 4 контейнера у пользователя запрашиваются стороны 1-го и 2-го квадратов** <br>
**В случае выбора 5 контейнера пользователю выводится параметр** <br>
**Во всех остальных случаях программа завершается** <br>

6. **Конец**

---

## Блок-схема ##

<img width="1200" height="1500" alt="image" src="img/SchemaHW.png" />

[Блок-схема алгоритма программы, созданной в draw.io](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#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)

---

## 2. Код программы ##

Ниже приведён код для Задания, сделанный на языке С(си).

```c
//Функция расчета площади (тип float, как в задании)
float area_square(float a) {
    return a * a;
}

//Функция рисования (принимает размеры и вид символа, как в задании)
void draw_square(int side, char sym) {
    printf_s("\nРисунок фигуры символом '%c':\n\n", sym);
    for (int i = 0; i < side; i++) {
        for (int j = 0; j < side; j++) {
            printf_s("%c ", sym);
        }
        printf_s("\n");
    }
}

//Функция для вывода параметров (аналог get_radius, возвращает значение)
int get_fixed_size() {
    // Возвращает некий стандартный размер или константу для примера
    return 5;
}

//Функция сравнения двух фигур по площади (аналог compare_round)
//Возвращает разницу между площадями двух квадратов
float compare_squares(float side1, float side2) {
    float s1 = area_square(side1);
    float s2 = area_square(side2);
    return (float)fabs(s1 - s2);
}

//Функция с определением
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
```

---

## 3. Результаты работы программы ##
**Выбран первый пункт**
<img width="500" height="250" alt="image" src="img/ConsoleVar1.png" />

**Выбран второй пункт**
<img width="500" height="250" alt="image" src="img/ConsoleVar2.png" />

**Выбран третий пункт**
<img width="500" height="250" alt="image" src="img/ConsoleVar3.png" />

**Выбран четвёртый пункт**
<img width="500" height="250" alt="image" src="img/ConsoleVar4.png" />

**Выбран пятый пункт**
<img width="500" height="250" alt="image" src="img/ConsoleVar5.png" />

**Выбран шестой пункт**
<img width="500" height="250" alt="image" src="img/ConsoleVar6.png" />

---

## 4. Информация о разработчике ##
**Четверня Данил, БТИИ-262**
