/**
 * @file main.c
 * @brief Модульна контрольна робота. Варіант №2.
 * @details Реалізація завдань 1–12 мовою C.
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>
#include <stdlib.h>
#include <time.h>

#define N 2
#define M 4
#define SIZE 8
#define ARRAY_SIZE 10
#define MIN_VALUE 100
#define MAX_VALUE 200

/* Прототип функції для виконання завдання 12. */
double calculate(double x);

int main(void)
{
    int i, j, bit;

    /* Завдання 1. Обробка двовимірного масиву. */
    int arr[N][M] = {{1, 2, 3, 4}, {5, 6, 7, 8}};
    int res = 0;

    /* Змінюємо елементи залежно від парності суми індексів. */
    for (i = 0; i < N; i++)
        for (j = 0; j < M; j++)
            if ((i + j) % 2 == 0)
                arr[i][j] += 2 * (i + j);
            else
                arr[i][j] -= 2 * (i + j);

    /* Визначаємо останній ненульовий елемент масиву. */
    for (i = 0; i < N; i++)
        for (j = 0; j < M; j++)
            if (arr[i][j] != 0)
                res = arr[i][j];

    printf("Task 1: res=%d\n", res);

    /* Завдання 2. Аналіз вкладених умовних операторів. */
    int a = 6, b = 1;

    /* Оператор else належить найближчому оператору if. */
    if (a < 10 && a > 5)
    {
        if (a > 3)
            b = 2;
        else
            b = 3;
    }

    printf("Task 2: b=%d\n", b);

    /* Завдання 3. Аналіз оператора множинного вибору. */
    a = 3;
    int x = 0;

    /* Вираз a + 1 дорівнює 4, відповідна гілка відсутня. */
    switch (a + 1)
    {
        case 1: x = 1; /* Навмисний перехід. */
        case 2: x = 2; /* Навмисний перехід. */
        case 3: x = 3;
    }

    printf("Task 3: x=%d\n", x);

    /* Завдання 4. Обробка одновимірного масиву. */
    int A[SIZE], y = 0;

    /* Ініціалізуємо масив послідовними цілими числами. */
    for (i = 0; i < SIZE; i++)
        A[i] = i + 1;

    /* Змінюємо елементи першої половини масиву. */
    for (i = SIZE - 1; i >= 0; i--)
        if (i < SIZE / 2)
            A[i] = SIZE - i;

    /* Остаточне значення y дорівнює останньому елементу. */
    for (i = 0; i < SIZE; i++)
        y = A[i];

    printf("Task 4: y=%d\n", y);

    /* Завдання 5. Перетворення десяткового числа у двійкове. */
    int8_t decimal = 43;

    /* Виводимо вісім бітів однобайтного знакового числа. */
    printf("Task 5: ");
    for (bit = 7; bit >= 0; bit--)
        printf("%d", ((uint8_t)decimal >> bit) & 1);
    printf("\n");

    /* Завдання 6. Перетворення двійкового числа у десяткове. */
    const char binary[] = "00110101";
    uint8_t decimalResult = 0;

    /* Накопичуємо результат за позиційними вагами бітів. */
    for (i = 0; binary[i] != '\0'; i++)
        decimalResult = decimalResult * 2 + binary[i] - '0';

    printf("Task 6: %u\n", (unsigned int)decimalResult);

    /* Завдання 7. Перетворення двійкового числа у вісімкове. */
    const char binaryOctal[] = "011111010001011000101";

    /* Перетворюємо трійки бітів за вагами 4, 2 та 1. */
    printf("Task 7: ");
    for (i = 0; binaryOctal[i] != '\0'; i += 3)
    {
        int digit = (binaryOctal[i] - '0') * 4
                  + (binaryOctal[i + 1] - '0') * 2
                  + (binaryOctal[i + 2] - '0');

        printf("%d", digit);
    }
    printf("\n");

    /* Завдання 8. Представлення числа у форматі IEEE 754. */
    float number = 37.125f;
    uint32_t representation = 0;

    /*
     * Нормалізована форма: 1.00101001 * 2^5.
     * Знак: 0, зміщений порядок: 127 + 5 = 132.
     * Мантиса: 00101001000000000000000.
     */

    /* Перевіряємо відповідність розмірів типів даних. */
    if (sizeof(number) != sizeof(representation))
        return 1;

    /* Копіюємо бітове представлення числа без перетворення. */
    memcpy(&representation, &number, sizeof(representation));

    printf("Task 8:\nDecimal: %.3f\nBinary: ", number);

    /* Виводимо знак, порядок та мантису числа. */
    for (bit = 31; bit >= 0; bit--)
    {
        printf("%u", (unsigned int)((representation >> bit) & 1U));
        if (bit == 31 || bit == 23)
            printf(" ");
    }

    printf("\nHexadecimal: %08" PRIX32 "\n", representation);

    /*
     * Завдання 9. Призначення прототипу функції.
     * Прототип визначає ім'я функції, тип результату,
     * кількість і типи параметрів та дозволяє компілятору
     * перевіряти правильність виклику функції.
     */
    printf("Task 9: See the explanation in source code.\n");

    /* Завдання 10. Пошук суми екстремальних елементів. */
    static int values[ARRAY_SIZE];
    int minValue, maxValue;

    /* Ініціалізуємо генератор псевдовипадкових чисел. */
    srand((unsigned int)time(NULL));

    /* Заповнюємо масив числами від 100 до 200 включно. */
    printf("\nTask 10:\nArray: ");
    for (i = 0; i < ARRAY_SIZE; i++)
    {
        values[i] = MIN_VALUE + rand() % (MAX_VALUE - MIN_VALUE + 1);
        printf("%d ", values[i]);
    }

    /* Встановлюємо початкові значення мінімуму та максимуму. */
    minValue = maxValue = values[0];

    /* Знаходимо мінімальний і максимальний елементи за один прохід. */
    for (i = 1; i < ARRAY_SIZE; i++)
    {
        if (values[i] < minValue)
            minValue = values[i];

        if (values[i] > maxValue)
            maxValue = values[i];
    }

    /* Виводимо знайдені екстремальні значення та їхню суму. */
    printf("\nMinimum: %d\n", minValue);
    printf("Maximum: %d\n", maxValue);
    printf("Sum: %d\n", minValue + maxValue);

    /* Завдання 11. Пошук найбільшого з трьох дійсних чисел. */
    float first, second, third, maximum;

    /* Зчитуємо три числа типу float та перевіряємо введення. */
    printf("\nTask 11:\nEnter three numbers: ");

    if (scanf("%f %f %f", &first, &second, &third) != 3)
    {
        printf("Invalid input.\n");
        return 1;
    }

    /* Приймаємо перше число за початковий максимум. */
    maximum = first;

    /* Послідовно порівнюємо числа з поточним максимумом. */
    if (second > maximum)
        maximum = second;

    if (third > maximum)
        maximum = third;

    /* Виводимо найбільше з трьох введених чисел. */
    printf("Maximum: %g\n", maximum);

    /* Завдання 12. Обчислення кусково заданої функції. */

    /*
     * Перевіряємо функцію для трьох діапазонів аргументу.
     * Кожне тестове значення відповідає окремій умові.
     */
    printf("\nTask 12:\n");
    printf("f(15) = %.5f\n", calculate(15.0));
    printf("f(-25) = %.5f\n", calculate(-25.0));
    printf("f(5) = %.5f\n", calculate(5.0));

    /* Успішне завершення виконання програми. */
    return 0;
}

/**
 * @brief Обчислює значення кусково заданої функції.
 * @param x Вхідний аргумент типу double.
 * @return Значення функції відповідно до заданих умов.
 */
double calculate(double x)
{
    /* Якщо аргумент перевищує 10.5, збільшуємо його на 2. */
    if (x > 10.5)
        return x + 2.0;

    /* Якщо аргумент менший за -20.3, повертаємо його без змін. */
    if (x < -20.3)
        return x;

    /* Для решти значень повертаємо задану константу. */
    return 3.14159;
}
