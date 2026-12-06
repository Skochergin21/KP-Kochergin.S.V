/*
 * Автор: Кочергин Савелий Витальевич, бИД-261.
 * Курсовой проект по дисциплине «Основы программирования и алгоритмизация».
 * Тема: «Разработка программы анализа функций».
 * Подзадача 1, вариант 14. Вычисление, табулирование и построение графика.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>
#include <locale.h>
#include <ctype.h>
#include <string.h>
#include <errno.h>

#define MAX_POINTS 500
#define GRAPH_WIDTH 60
#define INPUT_SIZE 128
#define EPS 1e-9
#define ROUND_ULPS 4.0

/* Прототипы собственных функций. */
int read_number(const char *pprompt, double *pvalue);
double func_y(double x);
double func_v(double x);
int tabulate(double (*pfunc)(double), double xmin, double xmax,
	double shag, int vid, double *px, double *py);
void print_graph(const double *px, const double *py, int kol,
	double ymin, double ymax);

/* Организует диалог, выбирает функцию и выводит результаты. */
int main(void) {
	double (*pfunc)(double);                /* выбранная функция */
	const char *pname;                      /* название функции */
	double choice, action;                  /* пункты меню */
	double vid;                            /* вид промежутка */
	double x, y;                            /* аргумент и значение функции */
	double xmin, xmax, shag;                /* границы и шаг табуляции */
	double mas_x[MAX_POINTS];               /* аргументы */
	double mas_y[MAX_POINTS];               /* значения функции */
	double ymin, ymax;                      /* границы значений на графике */
	int kol;                                  /* количество узлов */
	int kol_dop;                              /* количество допустимых узлов */
	int i;

#ifdef _WIN32
	system("chcp 65001 > nul");
#endif
	setlocale(LC_ALL, "");
	setlocale(LC_NUMERIC, "C");

	printf(" ********************************************************************\n");
	printf(" *                                                                  *\n");
	printf(" *                Курсовой проект по дисциплине ОПиА                *\n");
	printf(" *                                                                  *\n");
	printf(" * Тема: Разработка программы анализа функций                       *\n");
	printf(" *                                                                  *\n");
	printf(" * Выполнил: Кочергин Савелий Витальевич, бИД-261                   *\n");
	printf(" * Подзадача 1. Вариант 14                                          *\n");
	printf(" *                                                                  *\n");
	printf(" * Задание:                                                         *\n");
	printf(" *                                                                  *\n");
	printf(" * Y(x) = ln(x + 1) * sin(x)                                        *\n");
	printf(" *                                                                  *\n");
	printf(" *        | sin(x^3) - sqrt(ln|sin(x)|),             если 0 < x <= 5*\n");
	printf(" * V(x) = | 3/4 * exp(x),                            если 5 < x < 10*\n");
	printf(" *        | 3 * sin^3(x) + cos(x),                   если x >= 10   *\n");
	printf(" *                                                                  *\n");
	printf(" * Вычисление значений, табулирование и построение графика.         *\n");
	printf(" *                                                                  *\n");
	printf(" ********************************************************************\n\n");
	printf("Дробные числа вводите через точку, например: 0.5\n");

	for (;;) {
		printf("\nВыберите функцию:\n");
		printf("1. Y(x)\n2. V(x)\n0. Выход\n");
		if (!read_number("Ваш выбор: ", &choice) || choice == 0)
			break;
		if (choice == 1) {
			pfunc = func_y;
			pname = "Y(x)";
		} else if (choice == 2) {
			pfunc = func_v;
			pname = "V(x)";
		} else {
			printf("Нет такого пункта меню.\n");
			continue;
		}

		printf("\n1. Значение в точке\n2. Таблица\n3. График\n");
		if (!read_number("Ваш выбор: ", &action))
			break;
		if (action == 1) {
			if (!read_number("Введите x: ", &x))
				break;
			y = pfunc(x);
			if (isfinite(y))
				printf("%s = %.10g при x = %.10g\n", pname, y, x);
			else
				printf("Значение вне ОДЗ или диапазона вычислений.\n");
			continue;
		}
		if (action != 2 && action != 3) {
			printf("Нет такого пункта меню.\n");
			continue;
		}

		printf("\nВид промежутка:\n");
		printf("1. [xmin; xmax]\n2. (xmin; xmax)\n");
		printf("3. [xmin; xmax)\n4. (xmin; xmax]\n");
		if (!read_number("Ваш выбор: ", &vid))
			break;
		if (vid != 1 && vid != 2 && vid != 3 && vid != 4) {
			printf("Неверный вид промежутка.\n");
			continue;
		}
		if (!read_number("Начало промежутка: ", &xmin) ||
			!read_number("Конец промежутка: ", &xmax) ||
			!read_number("Шаг табуляции: ", &shag))
			break;
		if (xmin > xmax || shag <= 0) {
			printf("Проверьте границы промежутка и шаг.\n");
			continue;
		}

		kol = tabulate(pfunc, xmin, xmax, shag, (int)vid, mas_x, mas_y);
		if (kol < 0) {
			printf("Слишком малый шаг или больше %d точек.\n", MAX_POINTS);
			continue;
		}
		if (kol == 0) {
			printf("На промежутке нет узлов табуляции.\n");
			continue;
		}

		if (action == 2) {
			printf("\nТаблица значений %s\n", pname);
			printf("+------------------+------------------+\n");
			printf("| %16s | %16s |\n", "x", pname);
			printf("+------------------+------------------+\n");
			for (i = 0; i < kol; i++) {
				if (isfinite(mas_y[i]))
					printf("| %16.10g | %16.10g |\n", mas_x[i], mas_y[i]);
				else
					printf("| %16.10g | %16s |\n", mas_x[i], "---");
			}
			printf("+------------------+------------------+\n");
			printf("--- : вне ОДЗ или диапазона вычислений.\n");
		} else {
			ymin = DBL_MAX;
			ymax = -DBL_MAX;
			kol_dop = 0;
			for (i = 0; i < kol; i++) {
				y = mas_y[i];
				if (!isfinite(y))
					continue;
				if (y < ymin)
					ymin = y;
				if (y > ymax)
					ymax = y;
				kol_dop++;
			}
			if (kol_dop == 0) {
				printf("Нет допустимых точек для графика.\n");
				continue;
			}
			printf("\nГрафик функции %s\n", pname);
			print_graph(mas_x, mas_y, kol, ymin, ymax);
		}
	}

	printf("Работа программы завершена.\n");
	return 0;
}

/* Вводит конечное вещественное число по приглашению pprompt.
 * Записывает его по адресу pvalue, возвращает 1; при конце ввода — 0.
 */
int read_number(const char *pprompt, double *pvalue) {
	char line[INPUT_SIZE];                  /* строка ввода */
	char *pend;                             /* конец числовой записи */
	double value;                           /* прочитанное число */
	int ch;                                 /* символ остатка строки */

	for (;;) {
		printf("%s", pprompt);
		if (fgets(line, sizeof(line), stdin) == NULL)
			return 0;
		if (strchr(line, '\n') == NULL && !feof(stdin)) {
			do {
				ch = getchar();
			} while (ch != '\n' && ch != EOF);
		} else {
			errno = 0;
			value = strtod(line, &pend);
			if (pend != line) {
				while (isspace((unsigned char)*pend))
					pend++;
				if (*pend == '\0' && errno != ERANGE && isfinite(value)) {
					*pvalue = value;
					return 1;
				}
			}
		}
		printf("Ошибка ввода. Введите конечное число.\n");
	}
}

/* Вычисляет Y(x) для x > -1. Возвращает NAN вне ОДЗ.
 * Ненулевые результаты меньше DBL_MIN по модулю не вычисляются.
 */
double func_y(double x) {
	double a, b;                            /* множители */
	double result;                          /* значение функции */

	if (!isfinite(x) || x <= -1.0)
		return NAN;
	a = log1p(x);
	b = sin(x);
	if (a != 0 && b != 0 && fabs(a) < DBL_MIN / fabs(b))
		return NAN;
	result = a * b;
	return result;
}

/* Вычисляет кусочную V(x) для аргумента x.
 * Возвращает значение функции или NAN вне ОДЗ.
 */
double func_v(double x) {
	double half_pi;                         /* половина числа пи */
	double s;                               /* синус аргумента */
	double pod_kornem;                        /* подкоренное выражение */
	double result;                          /* значение функции */

	if (!isfinite(x) || x <= 0)
		return NAN;
	if (x <= 5) {
		half_pi = acos(0.0);
		/* ln|sin(x)| >= 0 только при |sin(x)| = 1.
		 * Допуск учитывает округление самих аргументов типа double.
		 */
		if (fabs(x - half_pi) > ROUND_ULPS * DBL_EPSILON * half_pi &&
			fabs(x - 3 * half_pi) > ROUND_ULPS * DBL_EPSILON * 3 * half_pi)
			return NAN;
		pod_kornem = log(fabs(sin(x)));
		if (pod_kornem < 0.0)
			pod_kornem = 0.0; /* округление в допустимых точках */
		result = sin(x * x * x) - sqrt(pod_kornem);
	} else if (x < 10) {
		result = 3.0 / 4.0 * exp(x);
	} else {
		s = sin(x);
		result = 3.0 * s * s * s + cos(x);
	}
	return result;
}

/* Заполняет px и py значениями на промежутке xmin, xmax с шагом shag.
 * vid задает включение границ, pfunc — указатель на функцию.
 * Возвращает число узлов или -1, если шаг слишком мал или массив полон.
 */
int tabulate(double (*pfunc)(double), double xmin, double xmax,
	double shag, int vid, double *px, double *py) {
	double x, pred_x;                     /* текущий и предыдущий узлы */
	double tolerance;                       /* допуск сравнения правой границы */
	int kol = 0;                              /* число записанных узлов */
	int i;

	if (xmin == xmax && vid != 1)
		return 0;
	pred_x = xmin;
	tolerance = fmin(shag * EPS,
		ROUND_ULPS * DBL_EPSILON * fmax(fabs(xmin), fabs(xmax)));
	for (i = 0; ; i++) {
		x = xmin + i * shag;
		if (!isfinite(x))
			x = fma(i, shag, xmin);
		if (!isfinite(x))
			break;
		if (i > 0 && x <= pred_x)
			return -1;
		pred_x = x;
		if (i > 0 && fabs(x - xmax) <= tolerance)
			x = xmax;
		if (x > xmax || (x == xmax && (vid == 2 || vid == 3)))
			break;
		if (i == 0 && (vid == 2 || vid == 4))
			continue;
		if (kol == MAX_POINTS)
			return -1;
		px[kol] = x;
		py[kol] = pfunc(x);
		kol++;
		if (x == xmax)
			break;
	}
	return kol;
}

/* Выводит график kol узлов из массивов px и py в диапазоне ymin, ymax.
 * Ось x направлена вниз, ось значений — вправо; NAN не отображается.
 */
void print_graph(const double *px, const double *py, int kol,
	double ymin, double ymax) {
	int axis = -1;                          /* столбец нулевого значения */
	int tochka;                              /* столбец точки графика */
	int i, j;

	if (ymin <= 0 && ymax >= 0) {
		if (ymin == ymax)
			axis = GRAPH_WIDTH / 2;
		else
			axis = (int)((-ymin) / (ymax - ymin) * (GRAPH_WIDTH - 1) + 0.5);
	}
	printf("x вниз, значения вправо: от %.10g до %.10g\n", ymin, ymax);
	printf("* — точка графика, | — нулевое значение.\n\n");
	for (i = 0; i < kol; i++) {
		printf("%16.10g : ", px[i]);
		if (!isfinite(py[i])) {
			printf("---\n");
			continue;
		}
		if (ymin == ymax)
			tochka = GRAPH_WIDTH / 2;
		else
			tochka = (int)((py[i] - ymin) / (ymax - ymin) *
				(GRAPH_WIDTH - 1) + 0.5);
		for (j = 0; j < GRAPH_WIDTH; j++) {
			if (j == tochka)
				putchar('*');
			else if (j == axis)
				putchar('|');
			else
				putchar(' ');
		}
		putchar('\n');
	}
}
