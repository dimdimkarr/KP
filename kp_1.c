#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <float.h>

#define EPS 1e-9
#define GRAPH_WIDTH 60
#define MAX_POINTS 500
#define SUM_LIMIT 9

double func_y(double x);
double func_v(double x);
int is_defined(int choice, double x);
double func_value(int choice, double x);
int count_points(double xmin, double xmax, double dx);
int in_interval(double x, double xmin, double xmax, int type);
void print_table(int choice, double xmin, double xmax, double dx, int type, int points_count);
void print_graph(int choice, double xmin, double xmax, double dx, int type, int points_count);
void clear_input(void);

int main(void)
{
    int choice = -1;
    int action, type;
    int points_count;
    double x, y;
    double xmin, xmax, dx;

    setlocale(LC_ALL, "Russian");

    while (1)
    {
        printf("\n========== МЕНЮ ==========\n");
        printf("1 - Функция Y(x)\n");
        printf("2 - Функция V(x)\n");
        printf("0 - Выход\n");
        printf("Ваш выбор: ");

        if (scanf("%d", &choice) != 1)
        {
            if (feof(stdin))
            {
                break;
            }

            printf("Ошибка ввода.\n");
            clear_input();
            continue;
        }

        clear_input();

        if (choice == 0)
        {
            break;
        }

        if (choice != 1 && choice != 2)
        {
            printf("Нет такого пункта меню.\n");
            continue;
        }

        printf("\n1 - Вычислить значение в точке\n");
        printf("2 - Таблица значений\n");
        printf("3 - График функции\n");
        printf("Ваш выбор: ");

        if (scanf("%d", &action) != 1)
        {
            if (feof(stdin))
            {
                break;
            }

            printf("Ошибка ввода.\n");
            clear_input();
            continue;
        }

        clear_input();

        if (action < 1 || action > 3)
        {
            printf("Нет такого действия.\n");
            continue;
        }

        if (action == 1)
        {
            printf("Введите x: ");

            if (scanf("%lf", &x) != 1)
            {
                if (feof(stdin))
                {
                    break;
                }

                printf("Ошибка ввода.\n");
                clear_input();
                continue;
            }

            clear_input();

            if (!isfinite(x))
            {
                printf("Введите конечное число.\n");
                continue;
            }

            if (!is_defined(choice, x))
            {
                printf("Функция не определена в данной точке.\n");
                continue;
            }

            y = func_value(choice, x);

            if (!isfinite(y))
            {
                printf("Результат выходит за пределы типа double.\n");
            }
            else
            {
                printf("Результат: %.6f\n", y);
            }

            continue;
        }

        printf("\nТип промежутка:\n");
        printf("1 - [xmin; xmax]\n");
        printf("2 - (xmin; xmax)\n");
        printf("3 - [xmin; xmax)\n");
        printf("4 - (xmin; xmax]\n");
        printf("Ваш выбор: ");

        if (scanf("%d", &type) != 1)
        {
            if (feof(stdin))
            {
                break;
            }

            printf("Ошибка ввода.\n");
            clear_input();
            continue;
        }

        clear_input();

        if (type < 1 || type > 4)
        {
            printf("Нет такого типа промежутка.\n");
            continue;
        }

        printf("Введите xmin и xmax: ");

        if (scanf("%lf %lf", &xmin, &xmax) != 2)
        {
            if (feof(stdin))
            {
                break;
            }

            printf("Ошибка ввода.\n");
            clear_input();
            continue;
        }

        clear_input();

        if (!isfinite(xmin) || !isfinite(xmax) || xmin >= xmax)
        {
            printf("Некорректные границы промежутка.\n");
            continue;
        }

        printf("Введите шаг dx: ");
        if (scanf("%lf", &dx) != 1)

        {
            if (feof(stdin))
            {
                break;
            }
            printf("Ошибка ввода.\n");
            clear_input();
            continue;
        }

        clear_input();
        if (!isfinite(dx) || dx <= 0.0)
        {
            printf("Шаг должен быть положительным числом.\n");
            continue;
        }

        points_count = count_points(xmin, xmax, dx);
        if (points_count <= 0 || points_count > MAX_POINTS)

        {
            printf("Слишком много точек. Максимум: %d.\n", MAX_POINTS);
            continue;
        }

        if (action == 2)
        {
            print_table(choice, xmin, xmax, dx, type, points_count);
        }

        else
        {
            print_graph(choice, xmin, xmax, dx, type, points_count);
        }

    }

    printf("\nПрограмма завершена.\n");
    return 0;
}
// Вычисление функции Y(x)
double func_y(double x)
{
    return sin(x + 1.0) * exp(-(x * x - 2.0));
}

// Вычисление функции V(x)
double func_v(double x)
{
    double result = 0.0;
    int k;
    if (x > 0.0)
    {
        result = log(fabs(cbrt(x)));
    }

    else if (x > 0.0)
    {
        for (k = 1; k <= SUM_LIMIT; k++)
        {
            result += pow((double)k, x * x);
        }
    }

    else
    {
        return NAN;
    }
    return result;
}

// Проверка области определения функции
int is_defined(int choice, double x)
{
    if (choice == 1)
    {
        return 1;
    }
    return x > 0.0;
}

// Вычисление выбранной функции
double func_value(int choice, double x)
{
    if (choice == 1)
    {
        return func_y(x);
    }
    return func_v(x);
}

// Подсчет количества точек
int count_points(double xmin, double xmax, double dx)
{
    double interval;
    double steps;
    double tolerance;
    interval = xmax - xmin;
    if (!isfinite(interval))
    {
        return MAX_POINTS + 1;
    }
    steps = interval / dx;
    if (!isfinite(steps) || steps >= MAX_POINTS)
    {
        return MAX_POINTS + 1;
    }
    tolerance = EPS * fmax(1.0, fabs(steps));
    return (int)floor(steps + tolerance) + 1;
}

// Проверка принадлежности точки промежутку
int in_interval(double x, double xmin, double xmax, int type)
{
    double tolerance;
    tolerance = EPS * fmax(1.0, fmax(fabs(xmin), fabs(xmax)));
    if (x < xmin - tolerance || x > xmax + tolerance)
    {
        return 0;
    }

    if ((type == 2 || type == 4) && fabs(x - xmin) <= tolerance)
    {
        return 0;
    }

    if ((type == 2 || type == 3) && fabs(x - xmax) <= tolerance)
    {
        return 0;
    }
    return 1;
}

// Вывод таблицы значений
void print_table(int choice, double xmin, double xmax, double dx, int type, int points_count)
{
    int i;
    double x, y;
    printf("\nТаблица значений функции %s\n",
        (choice == 1) ? "Y(x)" : "V(x)");

    printf("+------------+-----------------+\n");

    printf("|     x      |     Значение    |\n");

    printf("+------------+-----------------+\n");

    for (i = 0; i < points_count; i++)
    {
        x = xmin + i * dx;
        if (!in_interval(x, xmin, xmax, type))
        {
            continue;
        }

        if (!is_defined(choice, x))
        {
            printf("| %10.4f | %15s |\n", x, "не определена");
            continue;
        }

        y = func_value(choice, x);
        if (!isfinite(y))
        {
            printf("| %10.4f | %15s |\n", x, "переполнение");
        }

        else
        {
            printf("| %10.4f | %15.6f |\n", x, y);
        }

    }
    printf("+------------+-----------------+\n");
}

// Построение графика функции
void print_graph(int choice, double xmin, double xmax, double dx, int type, int points_count)

{
    int i, j;
    int found = 0;
    int point_col;
    int axis_col = -1;
    double x, y;
    double ymin = DBL_MAX;
    double ymax = -DBL_MAX;
    double range;

    // Поиск минимального и максимального значений

    for (i = 0; i < points_count; i++)
    {
        x = xmin + i * dx;
        if (!in_interval(x, xmin, xmax, type))
        {
            continue;
        }

        if (!is_defined(choice, x))
        {
            continue;
        }

        y = func_value(choice, x);
        if (isfinite(y))

        {
            if (y < ymin)
            {
                ymin = y;
            }

            if (y > ymax)
            {
                ymax = y;
            }

            found = 1;
        }
    }

    if (!found)
    {
        printf("Нет значений для построения графика.\n");
        return;
    }

    range = ymax - ymin;
    if (!isfinite(range))
    {
        printf("Слишком большой диапазон значений.\n");
        return;
    }

    // Определение положения оси Y
    if (ymin <= 0.0 && ymax >= 0.0)
    {
        if (fabs(range) < EPS)
        {
            axis_col = GRAPH_WIDTH / 2;
        }

        else
        {
            axis_col = (int)((0.0 - ymin) / range * (GRAPH_WIDTH - 1));
        }

    }
    printf("\nГрафик функции %s\n", (choice == 1) ? "Y(x)" : "V(x)");
    printf("Значения Y: от %.4f до %.4f\n\n", ymin, ymax);

    for (i = 0; i < points_count; i++)
    {
        x = xmin + i * dx;
        if (!in_interval(x, xmin, xmax, type))
        {
            continue;
        }
        printf("%10.4f : ", x);

        if (!is_defined(choice, x))
        {
            printf("функция не определена\n");
            continue;
        }

        y = func_value(choice, x);

        if (!isfinite(y))
        {
            printf("переполнение\n");
            continue;
        }

        if (fabs(range) < EPS)
        {
            point_col = GRAPH_WIDTH / 2;
        }

        else
        {
            point_col = (int)((y - ymin) / range * (GRAPH_WIDTH - 1));
        }

        if (point_col < 0)
        {
            point_col = 0;
        }

        if (point_col >= GRAPH_WIDTH)
        {
            point_col = GRAPH_WIDTH - 1;
        }

        for (j = 0; j < GRAPH_WIDTH; j++)
        {
            if (j == point_col)
            {
                putchar('*');
            }

            else if (j == axis_col)
            {
                putchar('|');
            }

            else
            {
                putchar(' ');
            }

        }
        printf("\n");
    }
}

// Очистка буфера ввода
void clear_input(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {

    }
}
