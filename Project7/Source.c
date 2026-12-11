#define _CRT_SECURE_NO_DEPRECATE
#define _USE_MATH_NO_DEFINES
#include <math.h>
#include <stdio.h>
#include <locale.h>
#define p_min 0.5
#define p_max 2.0
#define max_delt_p 5.0

double function(double x); // Функция для рассчёта q
int control(double q1, double q2); // Функция для контроля состояния
double readfile() { return 0.0; } // Фунуция для чтения файлов.




int main(void)
{
	setlocale(LC_ALL, "RUS");
	double x, q, q1, n = 40;
	printf("Здравствуйте, пользователь. Программа рассчитывает количество теплоты Q по заданному давлению X и контролирует состояние реактора.\n");
	printf("Введите давление(в бар) для определения колличества теплоты >> ");
	scanf("%lf", &x);
	if (x >= 0) {
		double q = function(x);
		printf("Q=%lf\n", q);
		printf("Введите последнее полученное значение Q >> ");
		scanf("%lf", &q1);
		if (control(q, q1)) printf("Состояние: нормально");
		else printf("Состояние: тревога");
	}
	else { printf("Ввод отрицательных значений недопустим!"); }
	
}







int control(double q1, double q2) {
	if (fabs(q1 - q2) <= max_delt_p) { return 1; } // Состояние: нормально
	else { return 0; } // Состояние: тревога
}


double function(double x) {
	if (x < p_min) { return pow(x - 0.5, 2) + 8; } //Эквивалентно q= pow(x-0.5, 2)/1 + 8
	if (x >= p_min && x <= p_max) { return 2 * pow(x + 0.75, 0.5) + 42; }//Эквивалентно q= 2 * pow(x-1.25+2, 0.5) + 42
	if (x > p_max) { return 3 * x + 54; } //Эквивалентно q= 3*(x-2) + 60
}
