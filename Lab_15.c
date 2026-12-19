#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>

#define N 7
#define MAX_ROWS 50
#define MAX_COLS 50

void def_1(double a[MAX_ROWS][MAX_COLS], int rows, int cols, int mode) {
    int i, j;

    printf("\n");
    for (j = 0; j < cols; j++) {
        printf("%8d", j);
    }
    printf("\n");

    for (i = 0; i < rows; i++) {
        printf("%3d  ", i);
        for (j = 0; j < cols; j++) {
            if (mode == 2) {
                int idx = j % 26;
                char ch = 'A' + idx;
                printf("   %c(%2d)", ch, j + 1);
            } else if (mode == 1 || mode == 6) {
                printf("%8.0f", a[i][j]);
            } else {
                printf("%8.2f", a[i][j]);
            }
        }
        printf("\n");
    }
}

void def_2(double a[MAX_ROWS][MAX_COLS], int rows, int cols, int mode) {
    int i, j;

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (mode == 1) {
                a[i][j] = i + j;
            } else if (mode == 2) {
                a[i][j] = (j % 26) + 1;
            } else if (mode == 3) {
                double frac = j;
                while (frac >= 1.0) {
                    frac = frac / 10.0;
                }
                a[i][j] = i + frac;
            } else if (mode == 4) {
                if (j == 0) {
                    a[i][j] = 0.0;
                } else {
                    a[i][j] = (j + 1.0) / j;
                }
            } else if (mode == 5) {
                double low = i + 1;
                double high = j + 2;
                double tmp;
                double r;

                if (low > high) {
                    tmp = low;
                    low = high;
                    high = tmp;
                }

                r = (double)rand() / RAND_MAX;
                a[i][j] = low + r * (high - low);
            } else if (mode == 6) {
                a[i][j] = j * 1000 + i;
            }
        }
    }
}

int def_3() {
    int a[7][7];
    int t[7][7];
    int i, j;

    for (i = 0; i < 7; i++) {
        for (j = 0; j < 7; j++) {
            a[i][j] = rand() % 21 - 10;
            t[j][i] = a[i][j];
        }
    }

    printf("Ис:\n");
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 7; j++) {
            printf("%4d", a[i][j]);
        }
        printf("\n");
    }

    printf("\nТ:\n");
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 7; j++) {
            printf("%4d", t[i][j]);
        }
        printf("\n");
    }

    int s1 = 0, s2 = 0, c3 = 0, c4 = 0, s5 = 0, c5 = 0, s6 = 0, c6 = 0, s7 = 0;

    for (i = 0; i < 7; i++) {
        if (a[i][1] > 10) s1 += a[i][1];
        if (a[i][1] < -5) c4++;
        if (a[i][2] % 2 == 0) {
            s5 += a[i][2];
            c5++;
        }
    }

    for (j = 0; j < 7; j++) {
        if (a[2][j] <= 25) s2 += a[2][j];
        if (a[0][j] != 0) c3++;
        if (a[3][j] % 3 == 0) {
            s6 += a[3][j];
            c6++;
        }
        if (a[4][j] < 0) s7 += a[4][j];
    }

    printf("\n1: %d\n", s1);
    printf("2: %d\n", s2);
    printf("3: %d\n", c3);
    printf("4: %d\n", c4);
    if (c5 > 0) printf("5: %.2f\n", (float)s5 / c5);
    if (c6 > 0) printf("6: %.2f\n", (float)s6 / c6);
    printf("7: %d\n", s7);

    int pr = 0, pc = 0;
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 6; j++) {
            if (a[i][j] == a[i][j + 1]) pr++;
        }
    }
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 7; j++) {
            if (a[i][j] == a[i + 1][j]) pc++;
        }
    }

    printf("\nстроки: %d\n", pr);
    printf("столбцы: %d\n", pc);
    printf("всего: %d\n", pr + pc);

    int max = a[0][0], mi = 0, mj = 0;
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 7; j++) {
            if (a[i][j] > max || (a[i][j] == max && j == mj && i > mi)) {
                max = a[i][j];
                mi = i;
                mj = j;
            }
        }
    }

    printf("\nmax=%d [%d][%d]\n", max, mi, mj);

    return 0;
}

int main() {
    setlocale(LC_ALL, ".UTF8");

    double a[MAX_ROWS][MAX_COLS];
    int rows, cols, mode;
    int i, j;

    printf("Введите количество строк (1..%d): ", MAX_ROWS);
    scanf("%d", &rows);

    printf("Введите количество столбцов (1..%d): ", MAX_COLS);
    scanf("%d", &cols);

    if (rows < 1 || rows > MAX_ROWS || cols < 1 || cols > MAX_COLS) {
        printf("Неверная размерность.\n");
        return 1;
    }

    printf("\nВыберите 1-6:\n");
    printf("1 - сумма индексов\n");
    printf("2 - буква по номеру столбца\n");
    printf("3 - целая часть = i, дробная = j\n");
    printf("4 - отношение порядкового номера в строке к номеру столбца\n");
    printf("5 - случайное вещественное в [строка; столбец+1]\n");
    printf("6 - единицы = номер строки, тысячи = номер столбца\n");
    printf("Выбор: ");
    scanf("%d", &mode);

    def_2(a, rows, cols, mode);
    def_1(a, rows, cols, mode);

    printf("\nП 3:\n");
    printf("1) Правый верхний угол: %.2f\n", a[0][cols - 1]);
    printf("2) Левый нижний угол: %.2f\n", a[rows - 1][0]);
    printf("3) Правый нижний угол: %.2f\n", a[rows - 1][cols - 1]);
    printf("4) Левый верхний угол: %.2f\n", a[0][0]);

    if (rows >= 2) {
        printf("5) Во второй строке: %.2f\n", a[1][0]);
    }
    if (cols >= 2) {
        printf("6) В предпоследнем столбце: %.2f\n", a[0][cols - 2]);
    }

    printf("\nП 4:\n");

    int target_row;
    printf("а) Номер строки для минимума: ");
    scanf("%d", &target_row);
    if (target_row >= 0 && target_row < rows) {
        double min_val = a[target_row][0];
        int min_col = 0;
        for (j = 1; j < cols; j++) {
            if (a[target_row][j] < min_val) {
                min_val = a[target_row][j];
                min_col = j;
            }
        }
        printf("Минимум: %.2f столбец %d\n", min_val, min_col);
    }

    int target_col;
    printf("б) Номер столбца для максимума: ");
    scanf("%d", &target_col);
    if (target_col >= 0 && target_col < cols) {
        double max_val = a[0][target_col];
        int max_row = 0;
        for (i = 1; i < rows; i++) {
            if (a[i][target_col] > max_val) {
                max_val = a[i][target_col];
                max_row = i;
            }
        }
        printf("Максимум: %.2f строка %d\n", max_val, max_row);
    }

    double target_val;
    printf("в) Значение для поиска на главной диагонали: ");
    scanf("%lf", &target_val);
    int diag_len = rows < cols ? rows : cols;
    int found = 0;
    for (i = 0; i < diag_len; i++) {
        if (fabs(a[i][i] - target_val) < 1e-6) {
            printf("Найдено в [%d][%d]: %.2f\n", i, i, a[i][i]);
            found = 1;
        }
    }
    if (!found) {
        printf("Не найдено.\n");
    }

    def_3();

    return 0;
}


