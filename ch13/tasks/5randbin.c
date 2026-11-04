/* 5randbin.c  -- произвольный доступ, двоичный ввод-вывод

Модифицируйте программу в листинге 13.6, чтобы вместо интерактивного
интерфейса она использовала интерфейс командной строки.
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdlib.h>
#define ARSIZE 1000

int main (int argc, char **argv)
{
	double numbers[ARSIZE];
	double value;
	const char *file = "numbers.dat";
	int i, arg;
	long pos;
	FILE *iofile;

	if (argc < 2) {
		printf ("Not enough arguments.\n");
		printf ("Usage: %s index1 ... where indexes are 0-9999\n", argv[0]);
		exit (EXIT_FAILURE);
	}

	for (i = 0; i < ARSIZE; i++)	/* заполнение массива double */
		numbers[i] = 100.0 * i + 1.0 / (i + 1);

	if ((iofile = fopen (file, "wb")) == NULL) {
		fprintf (stderr, "Cannot open file %s for writing.\n", file);
		exit (EXIT_FAILURE);
	}

	fwrite (numbers, sizeof (double), ARSIZE, iofile);
	fclose (iofile);

	if ((iofile = fopen (file, "rb")) == NULL) {
		fprintf (stderr, "Cannot open file %s for reading.\n", file);
		exit (EXIT_FAILURE);
	}

	for (arg = 1; arg < argc; arg++) {
		if ((i = atoi (argv[arg])) < 1 || i < 0 || i > 9999) {
			printf ("Supplied value is incorrect. Ignoring.\n");
			continue;
		}

		pos = (long) i* sizeof (double);	/* вычисление смещения */
		fseek (iofile, pos, SEEK_SET);		/* переход в указанную позицию */
		fread (&value, sizeof (double), 1, iofile);
		printf ("The index %d contains value %f.\n", i, value);
	}

	fclose (iofile);
	puts ("Done.");

	return 0;
}

/*
$ ./5randbin 
Not enough arguments.
Usage: ./5randbin index1 ... where indexes are 0-9999

$ ./5randbin -1 222
Supplied value is incorrect. Ignoring.
The index 222 contains value 22200.004484.
Done.

$ ./5randbin 222 555 999
The index 222 contains value 22200.004484.
The index 555 contains value 55500.001799.
The index 999 contains value 99900.001000.
Done.
*/