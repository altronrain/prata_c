/* 10posprint.c  -- вывод строки файла с указанной позиции

Напишите программу, открывающую текстовый файл, имя которого получается интеркативно.
Организуйте цикл, который предлагает пользователю ввести позицию в файле. Затем программа
должна вывести часть файла, начиная с этой позиции и заканчивая следующим символом новой
строки. Цикл ввода должен завершаться при вводе отрицательного или нечислового значения.
*/
#include <stdio.h>
#include <stdlib.h>
#define MAX 51

int main (void)
{
	char file[MAX];
	int i;
	int ch;
	long pos, fsize;
	FILE *fp;

	printf ("Enter a filename: ");
	scanf ("%50s", file);

	if ((fp = fopen (file, "rb")) == NULL) {
		fprintf (stderr, "Cannot open file %s for reading.\n", file);
		exit (EXIT_FAILURE);
	}

	fseek (fp, 0L, SEEK_END);
	fsize = ftell (fp);

	puts   ("Enter a position to start with.");
	puts   ("The program will print text from specified position till new line.");
	puts   ("Enter non-number or negative to exit.");
	printf ("Enter position: ");

	while (scanf ("%d", &i) == 1 && i >= 0) {
		pos = (long) i* sizeof (char);

		if (fseek (fp, pos, SEEK_SET) == -1) {	/* переход в указанную позицию */
			puts ("Something went wrong while traversing the file.");
			continue;
		}

		if (pos >= fsize) {
			puts ("Position is out of bounds. Try again: ");
			continue;
		}

		while ((ch = fgetc (fp)) != EOF && ch != '\n')
			fputc (ch, stdout);
		
		printf ("\n");
		puts ("Enter next position or non-number or negative to exit: ");
	}

	fclose (fp);
	puts ("Done.");

	return 0;
}

/*
$ ./10posprint 
Enter a filename: 10testfile.txt
Enter a position to start with.
The program will print text from specified position till new line.
Enter non-number or negative to exit.
Enter position: 400
Position is out of bounds. Try again: 
22
ur DLC to 4X strategy game Age of Wonders 4!
Enter next position or non-number or negative to exit: 
220
st talented Jedy in history!
Enter next position or non-number or negative to exit: 
100
ame Endless Legend 2.
Enter next position or non-number or negative to exit: 
130
is moon and star we are welcome you outlander (Filthy N'wah).
Enter next position or non-number or negative to exit: 
-1  
Done.
*/