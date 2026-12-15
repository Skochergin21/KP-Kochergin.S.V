/*
 * Кочергин Савелий Витальевич, вариант 14.
 * Табулирование функций, график и поиск индексов в массиве.
 */
#include <ctype.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 61
#define HEIGHT 15
#define COUNT 10

double calc_y(double x);
double calc_v(double x);
int in_domain(double (*pfunc)(double), double x);
double masshtab_setki(double left, double shag);
double grid_x(double start, double shag, size_t i, double masshtab);
size_t tabulate(double (*pfunc)(double), double left, double right,
		double shag, int interval_type);
int print_values(double (*pfunc)(double), double *pargs, int kolvo);
int print_indices(double *pnumbers, int kolvo, double min_value, double max_value);
void draw_graph(double *pvalues, int *pvalid, size_t kolvo, double left, double right);

/* Ведёт диалог и запускает расчёт. Ноль означает штатное завершение. */
int main(void)
{
	int mode, function_choice, interval_type, input_result, kolvo, i;
	int param_count;            /* Количество чисел в запросе параметров. */
	int matches, symbol, bad_input;
	size_t calculated;
	double params[3];           /* Вещественные параметры выбранного режима. */
	double left, right, shag, masshtab, fraction, middle;
	double *pnumbers;          /* Аргументы ПЗ 2 или элементы ПЗ 3. */
	double (*pfunc)(double);   /* Выбранная функция Y или V. */

	srand((unsigned)time(NULL));
	bad_input = 0;
	puts("Курсовой проект. Вариант 14.");
	puts("Расчёт функций Y(x) и V(x), график и поиск индексов в массиве.");
	puts("Дробные числа вводите через точку.");

	while (1) {
		if (bad_input) {
			puts("Ошибка ввода. Проверьте числа и разделители.");
			if (symbol != '\n') {
				scanf("%*[^\n]");
			}
			bad_input = 0;
		}
		puts("\n1. Табулирование и график (ПЗ 1)");
		puts("2. Значение в одной точке (ПЗ 1)");
		puts("3. Заданный набор аргументов (ПЗ 2)");
		printf("4. %d значений с заданным шагом (ПЗ 2)\n", COUNT);
		puts("5. Случайные аргументы (ПЗ 2)");
		puts("6. Индексы элементов по минимуму и максимуму (ПЗ 3)");
		puts("0. Выход");
		printf("Выберите режим: ");
		input_result = scanf("%d", &mode);
		if (input_result < 0) {
			break;
		}
		symbol = getchar();
		if (input_result != 1 || (symbol >= 0 && !isspace(symbol))) {
			bad_input = 1;
			continue;
		}
		if (mode == 0) {
			break;
		}
		if (mode < 1 || mode > 6) {
			puts("Выберите пункт меню от 0 до 6.");
			continue;
		}
		if (mode != 6) {
			puts("\n1. Y(x) = ln(x + 1) * sin(x), x > -1");
			puts("2. V(x):");
			puts("   sin(x^3) - sqrt(ln(|sin(x)|)), 0 < x <= 5");
			puts("   (3/4) * exp(x),                  5 < x < 10");
			puts("   3 * sin(x)^3 + cos(x),            x >= 10");
			puts("   Аргументы sin и cos задаются в радианах.");
			puts("   В первой ветви допустимы только пи/2 и 3пи/2.");
			printf("   Эти точки: %.17g и %.17g\n", acos(-1.0) / 2, 3 * acos(-1.0) / 2);
			printf("Выберите функцию: ");
			input_result = scanf("%d", &function_choice);
			symbol = getchar();
			if (input_result != 1 || (symbol >= 0 && !isspace(symbol))) {
				bad_input = 1;
				continue;
			}
			if (function_choice == 1) {
				pfunc = calc_y;
			} else if (function_choice == 2) {
				pfunc = calc_v;
			} else {
				puts("Выберите функцию 1 или 2.");
				continue;
			}
		}

		/* Сначала запрашиваем параметры выбранного режима. */
		if (mode == 1) {
			puts("Виды интервалов: 1 — [a; b], 2 — (a; b),");
			puts("                 3 — [a; b), 4 — (a; b].");
			printf("Введите вид интервала: ");
			input_result = scanf("%d", &interval_type);
			symbol = getchar();
			if (input_result != 1 || (symbol >= 0 && !isspace(symbol))) {
				bad_input = 1;
				continue;
			}
			if (interval_type < 1 || interval_type > 4) {
				puts("Выберите вид интервала от 1 до 4.");
				if (symbol != '\n') {
					scanf("%*[^\n]");
				}
				continue;
			}
			printf("Введите a, b и шаг: ");
			param_count = 3;
		} else if (mode == 2) {
			printf("Введите x: ");
			param_count = 1;
		} else if (mode == 4) {
			printf("Введите начальный x и шаг: ");
			param_count = 2;
		} else if (mode == 5) {
			printf("Введите левую и правую границы и количество аргументов: ");
			param_count = 3;
		} else {
			printf("Введите количество элементов: ");
			param_count = 1;
		}

		/* После каждого числа проверяем разделитель. */
		for (i = 0; i < param_count; i++) {
			if (mode == 3 || mode == 6 || (mode == 5 && i == 2)) {
				input_result = scanf("%d", &kolvo);
			} else {
				input_result = scanf("%lf", &params[i]);
			}
			symbol = getchar();
			if (input_result != 1 || (symbol >= 0 && !isspace(symbol))) {
				bad_input = 1;
				break;
			}
		}
		if (bad_input) {
			continue;
		}

		if (mode == 1) {
			calculated = tabulate(pfunc, params[0], params[1], params[2], interval_type);
		} else if (mode == 2) {
			calculated = print_values(pfunc, params, 1);
		} else {
			if (mode == 4) {
				kolvo = COUNT;
				left = params[0];
				shag = params[1];
				if (shag <= 0) {
					puts("Шаг должен быть положительным.");
					continue;
				}
				masshtab = masshtab_setki(left, shag);
			} else if (mode == 5) {
				left = params[0];
				right = params[1];
				if (left >= right || kolvo <= 0) {
					puts("Левая граница должна быть меньше правой, а количество — больше нуля.");
					continue;
				}
				middle = left / 2 + right / 2;
				if (middle <= left || middle >= right) {
					puts("Между границами нет представимых чисел.");
					continue;
				}
			} else if (kolvo <= 0) {
				puts("Количество должно быть положительным.");
				continue;
			}

			pnumbers = calloc(kolvo, sizeof(double));
			if (pnumbers == NULL) {
				puts("Не удалось выделить память под массив.");
				continue;
			}
			if (mode == 3 || mode == 6) {
				puts("Введите элементы через пробел или с новой строки:");
			}
			for (i = 0; i < kolvo; i++) {
				if (mode == 4) {
					pnumbers[i] = grid_x(left, shag, i, masshtab);
					if (i > 0 && pnumbers[i] <= pnumbers[i - 1]) {
						puts("Шаг слишком мал, чтобы получить следующую точку.");
						break;
					}
				} else if (mode == 5) {
					/* Доля строго между 0 и 1, обе границы открыты. */
					fraction = (rand() + 1.0) / (RAND_MAX + 2.0);
					pnumbers[i] = left * (1 - fraction) + right * fraction;
					if (pnumbers[i] <= left || pnumbers[i] >= right) {
						pnumbers[i] = middle;
					}
				} else {
					input_result = scanf("%lf", &pnumbers[i]);
					symbol = getchar();
					if (input_result != 1 || (symbol >= 0 && !isspace(symbol))) {
						bad_input = 1;
						break;
					}
				}
			}
			if (i < kolvo) {
				free(pnumbers);
				continue;
			}
			if (mode == 6) {
				printf("Введите минимум и максимум: ");
				for (i = 0; i < 2; i++) {
					input_result = scanf("%lf", &params[i]);
					symbol = getchar();
					if (input_result != 1 || (symbol >= 0 && !isspace(symbol))) {
						bad_input = 1;
						break;
					}
				}
				if (!bad_input) {
					matches = print_indices(pnumbers, kolvo, params[0], params[1]);
					if (matches > 0) {
						printf("Найдено элементов: %d\n", matches);
					}
				}
				free(pnumbers);
				continue;
			}
			calculated = print_values(pfunc, pnumbers, kolvo);
			free(pnumbers);
		}
		if (calculated > 0) {
			printf("Вычислено значений: %zu\n", calculated);
		}
	}

	return 0;
}

/* Вычисляет Y(x) для аргумента из ОДЗ. */
double calc_y(double x)
{
	/* log1p(x) вычисляет ln(1 + x) и для очень малых x. */
	return log1p(x) * sin(x);
}

/* Выбирает ветвь V(x) для аргумента из ОДЗ. */
double calc_v(double x)
{
	double sine;

	if (x <= 5.0) {
		/* В обеих допустимых точках ln(|sin(x)|) = ln(1) = 0. */
		return sin(x * x * x);
	} else if (x < 10.0) {
		return 3.0 / 4.0 * exp(x);
	} else {
		sine = sin(x);
		return 3.0 * sine * sine * sine + cos(x);
	}
}

/* Возвращает 1, если аргумент x входит в ОДЗ выбранной функции. */
int in_domain(double (*pfunc)(double), double x)
{
	double pi;

	if (pfunc == calc_y) {
		return x > -1.0;
	}
	if (x > 5.0) {
		return 1;
	}
	/* Корень определён только при |sin(x)| = 1. */
	pi = acos(-1.0);
	return x == pi / 2 || x == 3 * pi / 2;
}

/*
 * Для начала и шага подбирает степень 10, например 10 для 0.1.
 * Возвращает 0, если точку нужно считать в исходном масштабе.
 */
double masshtab_setki(double left, double shag)
{
	double masshtab, largest;

	largest = fmax(fabs(left), shag);
	masshtab = 1.0;
	/* Если единица теряется, целые доли уже нельзя различить. */
	while (largest * masshtab + 1 > largest * masshtab) {
		if (round(left * masshtab) / masshtab == left &&
				round(shag * masshtab) / masshtab == shag) {
			return masshtab;
		}
		masshtab *= 10;
	}
	return 0;
}

/* Считаем по номеру точки, чтобы не накапливать ошибку сложения. */
double grid_x(double start, double shag, size_t i, double masshtab)
{
	if (masshtab == 0) {
		return start + i * shag;
	}
	return (round(start * masshtab) + i * round(shag * masshtab)) / masshtab;
}

/* Печатает таблицу и график. Возвращает число вычисленных значений. */
size_t tabulate(double (*pfunc)(double), double left, double right,
		double shag, int interval_type)
{
	double masshtab, x, prev_x, first_x;
	double *pvalues;        /* Значения для таблицы и графика. */
	size_t first_index, index, kolvo, i, calculated;
	int include_right;      /* Учитывать правую границу при попадании на неё. */
	int *pvalid;            /* Единица отмечает точку из ОДЗ. */

	if (left > right || shag <= 0.0) {
		puts("Проверьте вид интервала, порядок границ и положительность шага.");
		return 0;
	}
	first_index = (interval_type == 2 || interval_type == 4);
	include_right = (interval_type == 1 || interval_type == 4);
	masshtab = masshtab_setki(left, shag);

	/* Сначала считаем точки. Значения функции нужны только во втором цикле. */
	kolvo = 0;
	prev_x = left;
	first_x = grid_x(left, shag, first_index, masshtab);
	for (index = first_index; ; index++) {
		x = grid_x(left, shag, index, masshtab);
		if (!(x < right || (include_right && x == right))) {
			break;
		}
		if (index > 0 && x <= prev_x) {
			puts("Шаг слишком мал, чтобы получить следующую точку.");
			return 0;
		}
		prev_x = x;
		kolvo++;
		if (x == right) {
			break;
		}
	}
	if (kolvo == 0) {
		puts("При таком шаге в интервале нет точек.");
		return 0;
	}
	pvalues = calloc(kolvo, sizeof(double));
	pvalid = calloc(kolvo, sizeof(int));
	if (pvalues == NULL || pvalid == NULL) {
		puts("Не удалось выделить память под значения.");
		free(pvalues);
		free(pvalid);
		return 0;
	}

	puts("\n                       x |                   f(x)");
	calculated = 0;
	for (i = 0; i < kolvo; i++) {
		x = grid_x(left, shag, first_index + i, masshtab);
		pvalid[i] = in_domain(pfunc, x);
		if (pvalid[i]) {
			pvalues[i] = pfunc(x);
			printf("%24.17g | %22.12g\n", x, pvalues[i]);
			calculated++;
		} else {
			printf("%24.17g | вне ОДЗ\n", x);
		}
	}
	draw_graph(pvalues, pvalid, kolvo, first_x, prev_x);
	free(pvalid);
	free(pvalues);
	return calculated;
}

/* Печатает таблицу для массива аргументов. Возвращает число вычислений. */
int print_values(double (*pfunc)(double), double *pargs, int kolvo)
{
	int i, calculated;

	puts("\n                       x |                   f(x)");
	calculated = 0;
	for (i = 0; i < kolvo; i++) {
		if (in_domain(pfunc, pargs[i])) {
			printf("%24.17g | %22.12g\n", pargs[i], pfunc(pargs[i]));
			calculated++;
		} else {
			printf("%24.17g | вне ОДЗ\n", pargs[i]);
		}
	}
	return calculated;
}

/* Печатает индексы элементов из [min_value; max_value] и возвращает их число. */
int print_indices(double *pnumbers, int kolvo, double min_value, double max_value)
{
	int i, match_count;

	if (min_value > max_value) {
		puts("Минимум должен быть не больше максимума.");
		return 0;
	}
	match_count = 0;
	printf("Индексы (с нуля):");
	for (i = 0; i < kolvo; i++) {
		if (pnumbers[i] >= min_value && pnumbers[i] <= max_value) {
			printf(" %d", i);
			match_count++;
		}
	}
	if (match_count == 0) {
		printf(" нет подходящих элементов");
	}
	putchar('\n');
	return match_count;
}

/*
 * Рисует kolvo точек от left до right по готовым значениям pvalues.
 * Пропускает точки, для которых pvalid[i] равно нулю.
 */
void draw_graph(double *pvalues, int *pvalid, size_t kolvo, double left, double right)
{
	double min_y, max_y, y;
	size_t i;
	int column, row, x_axis_row, y_axis_col;
	int cells[HEIGHT][WIDTH] = {0};  /* Единица обозначает точку графика. */

	i = 0;
	while (i < kolvo && !pvalid[i]) {
		i++;
	}
	if (i == kolvo) {
		puts("\nГрафик пуст: все точки вне ОДЗ.");
		return;
	}
	min_y = pvalues[i];
	max_y = pvalues[i];
	for (; i < kolvo; i++) {
		if (!pvalid[i]) {
			continue;
		}
		y = pvalues[i];
		if (y < min_y) {
			min_y = y;
		}
		if (y > max_y) {
			max_y = y;
		}
	}

	/* Оси показываем, когда ноль попадает в видимую часть графика. */
	y_axis_col = -1;
	x_axis_row = -1;
	if (left <= 0.0 && right >= 0.0 && left < right) {
		y_axis_col = (int)round((-left / (right - left)) * (WIDTH - 1));
	}
	if (min_y <= 0.0 && max_y >= 0.0 && min_y < max_y) {
		x_axis_row = (int)round(max_y / (max_y - min_y) * (HEIGHT - 1));
	}
	for (i = 0; i < kolvo; i++) {
		if (!pvalid[i]) {
			continue;
		}
		y = pvalues[i];
		column = WIDTH / 2;
		row = HEIGHT / 2;
		if (kolvo > 1) {
			column = (int)round((double)i / (kolvo - 1) * (WIDTH - 1));
		}
		if (min_y < max_y) {
			row = (int)round((max_y - y) / (max_y - min_y) * (HEIGHT - 1));
		}
		cells[row][column] = 1;
	}

	printf("\nГрафик f(x), диапазон x от %.17g до %.17g\n", left, right);
	printf("Верхняя граница f(x): %.12g\n", max_y);
	for (row = 0; row < HEIGHT; row++) {
		for (column = 0; column < WIDTH; column++) {
			if (cells[row][column]) {
				putchar('*');
			} else if (row == x_axis_row && column == y_axis_col) {
				putchar('+');
			} else if (row == x_axis_row) {
				putchar('-');
			} else if (column == y_axis_col) {
				putchar('|');
			} else {
				putchar(' ');
			}
		}
		putchar('\n');
	}
	printf("Нижняя граница f(x): %.12g\n", min_y);
}
