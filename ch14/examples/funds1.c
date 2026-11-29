/* funds1.c  -- передача членов структуры в качестве аргументов */
#include <stdio.h>

#define FUNDLEN 50

struct funds {
	char banks[FUNDLEN];
	double bankfund;
	char save[FUNDLEN];
	double savefund;
};

double sum (double, double);

int main (void)
{
	struct funds stan = {
		"Garlic-Melon Bank",
		4032.27,
		"Lucky's Savings and Loan",
		8543.94
	};

	printf ("All Stan funds is $%.2f.\n", sum (stan.bankfund, stan.savefund));

	return 0;
}

double sum (double x, double y)	/* суммирование чисел типа double */
{
	return (x + y);
}
/*
$ ./funds1 
All Stan funds is $12576.21.
*/