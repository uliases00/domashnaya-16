#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

void printArray(double* arr, int n);
double* createArray(int n);
double* createD(double* a, int n, double* b, int m, double* c, int l, int* sizeD);

int main() {
	setlocale(LC_CTYPE, ".UTF-8");

	int n, m, l, sizeD;
	double *a, *b, *c, *d;

	srand(time(NULL));

	n = 10 + rand() % 41;
	m = 10 + rand() % 41;
	l = 10 + rand() % 41;

	a = createArray(n);
	b = createArray(m);
	c = createArray(l);

	if (a == NULL || b == NULL || c == NULL) {
		printf("Ошибка выделения памяти\n");
		free(a);
		free(b);
		free(c);
		return 1;
	}
	printf("Массив А (%d элементов):\n", n);
	printArray(a, n);

	printf("Массив B (%d элементов):\n", m);
	printArray(b, m);

	printf("Массив C (%d элементов):\n", l);
	printArray(c, l);

	d = createD(a, n, b, m, c, l, &sizeD);

	if (d == NULL) {
		printf("Ошибка создания массива D\n");
		free(a);
		free(b);
		free(c);
		return 1;
	}
	printf("\nМассив D (%d элементов):\n", sizeD);
	printArray(d, sizeD);

	free(a);
	free(b);
	free(c);
	free(d);

	return 0;
}

void printArray(double* arr, int n) {
	int i;

	for (i = 0;i < n;i++) {
		printf("%.2lf", arr[i]);
	}
	printf("\n");
}

double* createArray(int n) {
	int i;
	double* arr = malloc(n * sizeof(double));

	if (arr == NULL)
		return NULL;

	for (i = 0;i < n;i++) {
		arr[i] = -100.0 + 200.0 * rand() / RAND_MAX;
	}
	return arr;
}

double* createD(double* a, int n, double* b, int m, double* c, int l, int* sizeD) {
	int i;
	int k = m;

	if (m < k)
		k = m;
	if (l < k)
		k = l;
	
	*sizeD = 2 * k;

	double* d = malloc((*sizeD) * sizeof(double));

	if (d == NULL)
		return NULL;

	for (i = 0; i < k; i++) {
		double max = a[i];
		double min = a[i];

		if (b[i] > max)
			max = b[1];
		if (c[i] > max)
			max = c[1];

		if (b[i] < min)
			min = b[1];
		if (c[i] > min)
			min = c[1];

		d[2 * i] = max;
		d[2 * i + 1] = min;
	}
	return d;
}