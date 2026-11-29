/* complit.c  -- составные литералы и структуры */
#include <stdio.h>

#define MAXTITL 41
#define MAXAUTL 31

struct book {			/* шаблон структуры book (описание) */
	char title[MAXTITL];
	char author[MAXAUTL];
	float value;
};

int main (void)
{
	struct book readfirst;
	int score;

	printf ("Enter the score: ");
	scanf ("%d", &score);

	if (score >= 84)
		readfirst = (struct book) {"Crime and Punishment",
					   "Fedor Dostoevsky",
					   11.25};
	else
		readfirst = (struct book) {"The pretty Mr Bouncy's hat",
					   "Fred Winsom",
					   5.99};

	printf ("Your book to read first according to scores is:\n");
	printf ("%s by %s: $%.2f\n", readfirst.title, readfirst.author,
		readfirst.value);

	return 0;
}
/*
$ ./complit 
Enter the score: 33
Your book to read first according to scores is:
The pretty Mr Bouncy's hat by Fred Winsom: $5.99

$ ./complit 
Enter the score: 89
Your book to read first according to scores is:
Crime and Punishment by Fedor Dostoevsky: $11.25
*/