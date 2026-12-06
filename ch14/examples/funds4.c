/* funds4.c  -- передача функции массива структур */
#include <stdio.h>

#define FUNDLEN 50
#define N 2

struct funds {
	char banks[FUNDLEN];
	double bankfund;
	char save[FUNDLEN];
	double savefund;
};

double sum (const struct funds money[], int n);

int main (void)
{
	struct funds jones[N] = {
		{
			"Garlic-Melon Bank",
			4032.27,
			"Lucky's Savings and Loan",
			8543.94
		},
		{
			"Honest Jack's Bank",
			3620.88,
			"Party Time Savings",
			3802.91
		}
	};

	printf ("All Jones family funds is $%.2f.\n", sum (jones, N));	/* &jones[0] тоже сработает, тот же адрес */

	return 0;
}

double sum (const struct funds money[], int n)	/* суммирование чисел типа double */
{
	double total;
	int i;

	for (i = 0, total = 0; i < n; i++)
		total += money[i].bankfund + money[i].savefund;

	return total;
}
/*
$ ./funds4 
All Jones family funds is $20000.00.
*/
