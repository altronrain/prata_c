/* flexmemb.c  -- член типа гибкого массива (C99) */
#include <stdio.h>
#include <stdlib.h>

struct flex {
	size_t count;
	double average;
	double scores[];	/* элемент типа гибкого массива */
};

void show_flex (const struct flex *p);

int main (void)
{
	struct flex *pf1, *pf2;
	int n = 5;
	int i;
	int tot = 0;

	pf1 = malloc (sizeof (struct flex) + n * sizeof (double));
	pf1->count = n;

	for (i = 0; i < n; i++) {
		pf1->scores[i] = 20.0 - i;
		tot += pf1->scores[i];
	}

	pf1->average = tot / n;
	show_flex (pf1);
	n = 9;

	pf2 = malloc (sizeof (struct flex) + n * sizeof (double));
	pf2->count = n;

	for (i = 0; i < n; i++) {
		pf2->scores[i] = 20.0 - i;
		tot += pf2->scores[i];
	}

	pf2->average = tot / n;
	show_flex (pf2);

	free (pf1);
	free (pf2);

	return 0;
}

void show_flex (const struct flex *p)
{
	int i;

	printf ("Raitings: ");

	for (i = 0; i < p->count; i++)
		printf ("%g ", p->scores[i]);

	printf ("\nAverage is: %g\n", p->average);
}
/*
$ ./flexmemb 
Raitings: 20 19 18 17 16 
Average is: 18
Raitings: 20 19 18 17 16 15 14 13 12 
Average is: 26
*/