/*
 * Автор: Кочергин Савелий Витальевич, бИД-261.
 * Курсовой проект по дисциплине «Основы программирования и алгоритмизации».
 * Тема: «Разработка программы анализа функций».
 * Подзадачи 1–3, вариант 14. Вычисление, табулирование и анализ функций.
 * ПЗ3: поиск индексов элементов массива в заданном диапазоне.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>
#include <locale.h>
#include <ctype.h>
#include <string.h>
#include <errno.h>
#include <time.h>

#define MAX_POINTS 500
#define FIXED_COUNT 10
#define GRAPH_WIDTH 60
#define INPUT_SIZE 128
#define EPS 1e-9
#define ROUND_ULPS 4.0

/* Прототипы собственных функций. */
int read_number(const char *pprompt, double *pvalue);
double func_y(double x);
double func_v(double x);
int tabulate(double xmin, double xmax, double shag, int vid, double *px);
int calc_set(double (*pfunc)(double), const double *px, double *py, int kol);
double func_rand(double xmin, double xmax);
int find_indices(const double *py, int kol, double min, double max, int *pindices);

/* Организует диалог, выбирает функцию и выводит результаты. */
int main(void) {
	double (*pfunc)(double);                  /* выбранная функция */
	const char *pname;                        /* название функции */
	double choice, action;                    /* пункты меню */
	double count;                             /* введенное количество точек */
	double vid;                               /* вид промежутка */
	double x, y;                              /* аргумент и значение функции */
	double xmin, xmax, shag;                  /* границы и шаг табуляции */
	double mas_x[MAX_POINTS];                 /* аргументы */
	double mas_y[MAX_POINTS];                 /* значения функции */
	double ymin, ymax;                        /* границы значений на графике */
	double last_y[MAX_POINTS];                /* последний рассчитанный массив */
	const char *plast_name = NULL;            /* функция последнего расчета */
	double min, max;                          /* границы поиска */
	double source;                            /* источник массива для ПЗ3 */
	const double *pmas;                       /* массив для поиска */
	int indices[MAX_POINTS];                  /* найденные индексы */
	int last_kol = 0;                         /* размер сохраненного массива */
	int kol_ind;                              /* количество найденных индексов */
	int kol;                                  /* количество узлов */
	int kol_dop;                              /* количество допустимых узлов */
	int axis;                                 /* столбец нулевого значения */
	int tochka;                               /* столбец точки графика */
	int i, j;

#ifdef _WIN32
	system("chcp 65001 > nul");
#endif
	setlocale(LC_ALL, "");
	setlocale(LC_NUMERIC, "C");
	srand((unsigned)time(NULL));

	printf(" ********************************************************************\n");
	printf(" *                                                                  *\n");
	printf(" *                Курсовой проект по дисциплине ОПиА                *\n");
	printf(" *                                                                  *\n");
	printf(" * Тема: Разработка программы анализа функций                       *\n");
	printf(" *                                                                  *\n");
	printf(" * Выполнил: Кочергин Савелий Витальевич, бИД-261                   *\n");
	printf(" * Подзадачи 1–3. Вариант 14                                        *\n");
	printf(" *                                                                  *\n");
	printf(" * Задание:                                                         *\n");
	printf(" *                                                                  *\n");
	printf(" * Y(x) = ln(x + 1) * sin(x)                                        *\n");
	printf(" *                                                                  *\n");
	printf(" *        | sin(x^3) - sqrt(ln|sin(x)|), если 0 < x <= 5            *\n");
	printf(" * V(x) = | 3/4 * exp(x),              если 5 < x < 10              *\n");
	printf(" *        | 3 * sin^3(x) + cos(x),     если x >= 10                 *\n");
	printf(" *                                                                  *\n");
	printf(" * Вычисление значений, таблицы и графики.                          *\n");
	printf(" * Расчет для заданных и случайных аргументов.                      *\n");
	printf(" * Поиск индексов элементов по заданному диапазону.                 *\n");
	printf(" *                                                                  *\n");
	printf(" ********************************************************************\n\n");
	printf("Дробные числа вводите через точку, например: 0.5\n");

	for (;;) {
		printf("\nВыберите режим:\n");
		printf("1. Y(x)\n2. V(x)\n");
		printf("3. Поиск индексов элементов массива (ПЗ3)\n0. Выход\n");
		if (!read_number("Ваш выбор: ", &choice) || choice == 0)
			break;
		if (choice == 3) {
			printf("\nВыберите массив для поиска:\n");
			printf("1. Последний рассчитанный массив значений функции\n");
			printf("2. Ввести массив вручную\n");
			if (!read_number("Ваш выбор: ", &source))
				break;
			if (source == 1) {
				if (last_kol == 0) {
					printf("Сначала рассчитайте массив значений функции.\n");
					continue;
				}
				pmas = last_y;
				kol = last_kol;
				printf("Массив значений %s, количество элементов: %d\n",
					plast_name, kol);
			} else if (source == 2) {
				if (!read_number("Количество элементов: ", &count))
					break;
				if (count < 1 || count > MAX_POINTS || count != floor(count)) {
					printf("Введите целое количество от 1 до %d.\n", MAX_POINTS);
					continue;
				}
				kol = (int)count;
				for (i = 0; i < kol; i++) {
					printf("a[%d] = ", i);
					if (!read_number("", &mas_y[i]))
						break;
				}
				if (i < kol)
					break;
				pmas = mas_y;
			} else {
				printf("Нет такого пункта меню.\n");
				continue;
			}
			if (!read_number("Заданный минимум: ", &min) ||
				!read_number("Заданный максимум: ", &max))
				break;
			if (min > max) {
				printf("Минимум не должен быть больше максимума.\n");
				continue;
			}
			kol_ind = find_indices(pmas, kol, min, max, indices);
			if (kol_ind == 0) {
				printf("Элементов в заданном диапазоне нет.\n");
			} else {
				printf("\nИндексы элементов (нумерация с 0):\n");
				printf("+----------+--------------------------+\n");
				printf("| %8s | %24s |\n", "i", "a[i]");
				printf("+----------+--------------------------+\n");
				for (i = 0; i < kol_ind; i++)
					printf("| %8d | %24.17g |\n", indices[i], pmas[indices[i]]);
				printf("+----------+--------------------------+\n");
			}
			printf("Количество найденных элементов: %d\n", kol_ind);
			continue;
		}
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
		printf("4. Заданный набор аргументов\n");
		printf("5. Десять значений от xmin с шагом\n");
		printf("6. N случайных аргументов на интервале\n");
		if (!read_number("Ваш выбор: ", &action))
			break;
		if (action == 1) {
			if (!read_number("Введите x: ", &x))
				break;
			y = pfunc(x);
			if (isfinite(y))
				printf("%s = %.17g при x = %.17g\n", pname, y, x);
			else
				printf("Значение вне ОДЗ или диапазона вычислений.\n");
			continue;
		}
		if (action == 4 || action == 5 || action == 6) {
			if (action == 5) {
				if (!read_number("Начальное значение xmin: ", &xmin) ||
					!read_number("Шаг dx: ", &shag))
					break;
				if (shag <= 0) {
					printf("Шаг должен быть больше нуля.\n");
					continue;
				}
				kol = FIXED_COUNT;
			} else {
				if (!read_number(action == 4 ? "Количество аргументов: " :
					"Количество аргументов N: ", &count))
					break;
				if (count < 1 || count > MAX_POINTS || count != floor(count)) {
					printf("Введите целое количество от 1 до %d.\n", MAX_POINTS);
					continue;
				}
				kol = (int)count;
				if (action == 6) {
					if (!read_number("Начало интервала xmin: ", &xmin) ||
						!read_number("Конец интервала xmax: ", &xmax))
						break;
					if (xmin >= xmax || nextafter(xmin, xmax) >= xmax) {
						printf("Внутри интервала нет допустимых аргументов типа double.\n");
						continue;
					}
				}
			}

			/* Заполняет массив аргументов в выбранном режиме ПЗ2. */
			for (i = 0; i < kol; i++) {
				if (action == 4) {
					printf("x[%d] = ", i);
					if (!read_number("", &mas_x[i]))
						break;
				} else if (action == 5) {
					x = xmin + i * shag;
					if (!isfinite(x))
						x = fma(i, shag, xmin);
					if (!isfinite(x) || (i > 0 && x <= mas_x[i - 1]))
						break;
					mas_x[i] = x;
				} else {
					mas_x[i] = func_rand(xmin, xmax);
				}
			}
			if (i < kol) {
				if (action == 4)
					break;
				printf("Не удалось получить 10 различных конечных аргументов.\n");
				continue;
			}
		} else if (action == 2 || action == 3) {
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

			kol = tabulate(xmin, xmax, shag, (int)vid, mas_x);
			if (kol < 0) {
				printf("Слишком малый шаг или больше %d точек.\n", MAX_POINTS);
				continue;
			}
			if (kol == 0) {
				printf("На промежутке нет узлов табуляции.\n");
				continue;
			}
		} else {
			printf("Нет такого пункта меню.\n");
			continue;
		}

		kol = calc_set(pfunc, mas_x, mas_y, kol);

		/* Сохраняет массив для последующего поиска индексов. */
		for (i = 0; i < kol; i++)
			last_y[i] = mas_y[i];
		last_kol = kol;
		plast_name = pname;

		if (action != 3) {
			printf("\nТаблица значений %s\n", pname);
			printf("+--------------------------+--------------------------+\n");
			printf("| %24s | %24s |\n", "x", pname);
			printf("+--------------------------+--------------------------+\n");
			for (i = 0; i < kol; i++) {
				if (isfinite(mas_y[i]))
					printf("| %24.17g | %24.17g |\n", mas_x[i], mas_y[i]);
				else
					printf("| %24.17g | %24s |\n", mas_x[i], "---");
			}
			printf("+--------------------------+--------------------------+\n");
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
			axis = -1;
			if (ymin <= 0 && ymax >= 0) {
				if (ymin == ymax)
					axis = GRAPH_WIDTH / 2;
				else
					axis = (int)((-ymin) / (ymax - ymin) * (GRAPH_WIDTH - 1) + 0.5);
			}
			printf("x вниз, значения вправо: от %.17g до %.17g\n", ymin, ymax);
			printf("* — точка графика, | — нулевое значение.\n\n");
			for (i = 0; i < kol; i++) {
				printf("%24.17g : ", mas_x[i]);
				if (!isfinite(mas_y[i])) {
					printf("---\n");
					continue;
				}
				if (ymin == ymax)
					tochka = GRAPH_WIDTH / 2;
				else
					tochka = (int)((mas_y[i] - ymin) / (ymax - ymin) *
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
	}

	printf("Работа программы завершена.\n");
	return 0;
}

/* Вводит конечное вещественное число по приглашению pprompt.
 * Записывает его по адресу pvalue, возвращает 1; при конце ввода — 0.
 */
int read_number(const char *pprompt, double *pvalue) {
	char line[INPUT_SIZE];                    /* строка ввода */
	char *pend;                               /* конец числовой записи */
	double value;                             /* прочитанное число */
	int ch;                                   /* символ остатка строки */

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
	double a, b;                              /* множители */
	double result;                            /* значение функции */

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
	double half_pi;                           /* половина числа пи */
	double s;                                 /* синус аргумента */
	double pod_kornem;                        /* подкоренное выражение */
	double result;                            /* значение функции */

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

/* Заполняет px аргументами на промежутке xmin, xmax с шагом shag.
 * vid задает включение границ.
 * Возвращает число узлов или -1, если шаг слишком мал или массив полон.
 */
int tabulate(double xmin, double xmax, double shag, int vid, double *px) {
	double x, pred_x;                         /* текущий и предыдущий узлы */
	double tolerance;                         /* допуск сравнения правой границы */
	int kol = 0;                              /* число записанных узлов */
	int i;

	if (xmin == xmax && vid != 1)
		return 0;
	pred_x = xmin;
	/* Допуск зависит от правой границы, а не от удаленного xmin.
	 * Для нулевой границы абсолютный допуск ограничен.
	 */
	tolerance = fmin(shag * EPS,
		ROUND_ULPS * DBL_EPSILON * (xmax == 0.0 ? fmin(shag, 1.0) : fabs(xmax)));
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
		kol++;
		if (x == xmax)
			break;
	}
	return kol;
}

/* Вычисляет значения pfunc для kol аргументов из px.
 * Записывает результаты в py, вне ОДЗ сохраняет NAN.
 * Возвращает количество обработанных аргументов.
 */
int calc_set(double (*pfunc)(double), const double *px, double *py, int kol) {
	int i;

	for (i = 0; i < kol; i++)
		py[i] = pfunc(px[i]);
	return i;
}

/* Возвращает случайный аргумент внутри интервала (xmin; xmax).
 * Границы должны содержать хотя бы одно внутреннее число типа double.
 */
double func_rand(double xmin, double xmax) {
	double r, x;                              /* доля интервала и аргумент */

	r = (rand() + 0.5) / (RAND_MAX + 1.0);
	if (xmin < 0 && xmax > 0)
		x = (1.0 - r) * xmin + r * xmax;
	else
		x = xmin + (xmax - xmin) * r;
	if (x <= xmin)
		x = nextafter(xmin, xmax);
	else if (x >= xmax)
		x = nextafter(xmax, xmin);
	return x;
}

/* Просматривает kol элементов массива py в диапазоне [min; max].
 * Записывает в pindices индексы конечных подходящих элементов.
 * Возвращает их количество. Порядок массива не меняется.
 */
int find_indices(const double *py, int kol, double min, double max, int *pindices) {
	int i;
	int kol_ind = 0;                          /* число подходящих элементов */

	for (i = 0; i < kol; i++) {
		if (isfinite(py[i]) && py[i] >= min && py[i] <= max) {
			pindices[kol_ind] = i;
			kol_ind++;
		}
	}
	return kol_ind;
}
