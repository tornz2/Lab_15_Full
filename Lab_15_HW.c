#include <stdio.h>
#include <stdlib.h>
#include <locale.h>


int main() {
    setlocale(LC_ALL, ".UTF8");

    int a[5][8];
    int i, j, course, sum = 0;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 8; j++) {
            a[i][j] = rand() % 16 + 15;
        }
    }

    for (i = 0; i < 5; i++) {
        printf("Курс %d: ", i + 1);
        for (j = 0; j < 8; j++) {
            printf("%4d", a[i][j]);
        }
        printf("\n");
    }

    printf("\nНомер курса: ");
    scanf("%d", &course);

    if (course < 1 || course > 5) {
        printf("Не\n");
        return 1;
    }

    for (j = 0; j < 8; j++) {
        sum += a[course - 1][j];
    }

    printf("Всего студентов на %d курсе: %d\n", course, sum);

    return 0;
}