#include <stdio.h>
#include <malloc.h>
#include <math.h>
#include <time.h>
#include <stdlib.h>
#include <windows.h>

void hello() {
	printf("Select an action:\n");
	printf("0. Exit\n");
	printf("1. Filling in the array\n");
	printf("2. Linear element search\n");
	printf("3. Binary element search\n");
	printf("4. Bubble Sort\n");
	printf("5. Choise Sort\n");
	printf("6. Insert Sort\n");
	printf("Your choice: ");
}

void arr(int* m, int n) {
	int a, b, buff;
	if (n <= 10 && n > 0) {
		for (int i = 0; i < n; i++) {
			printf("Input %d number: ", i + 1);
			scanf_s("%d", &m[i]);
		}
		printf("Your array: |");
		for (int i = 0; i < n; i++) {
			printf(" %d |", m[i]);
		}
		printf("\n");
	}
	else {
		printf("Enter the first face of the range: ");
		scanf_s("%d", &a);
		printf("Enter the second face of the range: ");
		scanf_s("%d", &b);
		if (a > b) {
			buff = a;
			a = b;
			b = buff;
		}
		for (int i = 0; i < n; i++) {
			m[i] = a + rand() % (b - a + 1);
		}
		printf("Your array: |");
		for (int i = 0; i < n; i++) {
			printf(" %d |", m[i]);
		}
		printf("\n");
	}
}

void arr2(int* m, int* mass, int n) {
	for (int i = 0; i < n; i++) {
		mass[i] = m[i];
	}
}

void linear(int* m, int n) {
	int num = 0, s = 0, f = 0;
	printf("Enter the item you want to find: ");
	scanf_s("%d", &num);
	for (int i = 0; i < n; i++) {
		s++;
		if (num == m[i]) {
			f = 1;
			printf("Number %d in position %d\n", num, i);
			break;
		}
	}
	if (f == 0) {
		printf("The element is not in the array\n");
	}
	printf("Number of operations: %d\n", s);
}

void binary(int* m, int n) {
	int first = 0, last = n - 1, mid = n / 2, el = 0, flag = 0;
	printf("Enter the item you want to find: ");
	scanf_s("%d", &el);
	while (first <= last) {
		if (m[mid] == el) {
			flag = 1;
			printf("Number %d in position %d\n", el, mid);
			break;
		}
		if (el < m[mid]) {
			last = mid - 1;
		}
		else {
			first = mid + 1;
		}
		mid = ((last + first) / 2);
	}
	if (flag == 0) {
		printf("There is no such number\n");
	}
}

void bubble(int* m, int *mass, int n) {
	LARGE_INTEGER start_time, end_time, frequency;
	double elapsed_ms;
	int buff, oper = 0, srav = 0;
	arr2(m, mass, n);
	QueryPerformanceFrequency(&frequency);
	QueryPerformanceCounter(&start_time);
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n - 1; j++) {
			if (mass[j] > mass[j + 1]) {
				srav++;
				buff = mass[j];
				mass[j] = mass[j + 1];
				mass[j + 1] = buff;
				oper++;
			}
		}
	}
	QueryPerformanceCounter(&end_time);
	elapsed_ms = (double)(end_time.QuadPart - start_time.QuadPart) * 1000.0;
	for (int i = 0; i < n; i++) {
		printf("| %d ", mass[i]);
	}
	printf("|\n");
	printf("Operation: %d\n", oper);
	printf("Comparisons: %d\n", srav);
	printf("Time: %.3f ns\n", elapsed_ms);
}

void choise(int* m, int*mass, int n) {
	int imin, srav = 0, oper = 0, buff;
	arr2(m, mass, n);
	for (int i = 0; i < n; i++) {
		imin = i;
		for (int j = i; j < n; j++) {
			if (mass[j] < mass[imin]) {
				imin = j;
				srav++;
			}
		}
		buff = mass[imin];
		mass[imin] = mass[i];
		mass[i] = buff;
		oper++;
	}
	for (int i = 0; i < n; i++) {
		printf("| %d ", mass[i]);
	}
	printf("|\n");
	printf("Operation: %d\n", oper);
	printf("Comparisons: %d\n", srav);
}

void inserts(int* m, int* mass, int n) {
	int pos, copy, oper = 0, srav = 0;
	arr2(m, mass, n);
	for (int i = 1; i < n; i++) {
		pos = i;
		for (int j = 0; j < i; j++) {
			if (mass[i] < mass[j]) {
				pos = j;
				srav++;
				break;
			}
		}
		copy = mass[i];
		for (int k = i - 1; k >= pos; k--) {
			mass[k + 1] = mass[k];
			oper++;
		}
		mass[pos] = copy;
	}
	for (int i = 0; i < n; i++) {
		printf("| %d ", mass[i]);
	}
	printf("|\n");
	printf("Operation: %d\n", oper);
	printf("Comparisons: %d\n", srav);
}

int main() {
	srand(time(0));
	int *m = nullptr, n, flag = 0, code, turn, * mass = nullptr;
	do {
		hello();
		turn = scanf_s("%d", &code);
		switch (code) {
			case 0: break;
			case 1: flag = 1; 	
				printf("Enter the size of the array: ");
				scanf_s("%d", &n);
				m = (int*)malloc(n * sizeof(int));
				arr(m, n);
				mass = (int*)malloc(n * sizeof(int));
				break;

			case 2: if (flag == 0) {
				printf("First fill in the array\n");
				break;
			}
				 linear(m, n); break;

			case 3: if (flag == 0) {
				printf("First fill in the array\n");
				break;
			}
				  binary(m, n); break;

			case 4: if (flag == 0) {
				printf("First fill in the array\n");
				break;
			}
				  bubble(m, mass, n); break;

			case 5: if (flag == 0) {
				printf("First fill in the array\n");
				break;
			}
				  choise(m, mass, n); break;

			case 6: if (flag == 0) {
				printf("First fill in the array\n");
				break;
			}
				  inserts(m, mass, n); break;

			default: if (turn == 0) {
				getchar();
				printf("Error");
				break;
			}
		}
	} while (code != 0);

	free(m);
	free(mass);
	return 0;
}