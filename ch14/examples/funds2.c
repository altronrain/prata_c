/* funds2.c  -- передача указателя на структуру */
#include <stdio.h>

#define FUNDLEN 50

struct funds {
	char banks[FUNDLEN];
	double bankfund;
	char save[FUNDLEN];
	double savefund;
};

double sum (const struct funds *);

int main (void)
{
	struct funds stan = {
		"Garlic-Melon Bank",
		4032.27,
		"Lucky's Savings and Loan",
		8543.94
	};

	printf ("All Stan funds is $%.2f.\n", sum (&stan));

	return 0;
}

double sum (const struct funds *money)	/* суммирование чисел типа double */
{
	return (money->bankfund + money->savefund);
}
/*
$ ./funds2 
All Stan funds is $12576.21.
*/