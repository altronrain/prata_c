/* 14blur.c  -- интерпретация числового изображения в картинку с учетом соседних символов

Цифровые изображения, особенно передаваемые по радиоканалу космическим аппаратом, могут
содержать помехи. Добавьте в программу из упражения 12 функцию подавления помех. Она должна
сравнивать каждое значение с соседними значениями, расположенными слева и справа, снизу и
сверху. Если значение отличается более чем на 1 от своих соседей, оно должно быть заменено
средним значением всех соседних величин. Среднее значение должно быть округлено до ближайшего
целого. Обратите внимание, что точки, находящиеся на границах, имеют меньше четырех соседей,
поэтому они требуют специальной обработки.

NB: Отличается более чем на 1 ОТ ВСЕХ СОСЕДЕЙ.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define ROWS 20
#define COLS 30

void blur (int nar[][COLS], int n)
{
	int i, j, count;
	int val, sum;
	int is_noise;
	int temp[ROWS][COLS];

	for (i = 0; i < n; i++)
		for (j = 0; j < COLS; j++)
			temp[i][j] = nar[i][j];

	for (i = 0; i < n; i++) {
		for (j = 0; j < COLS; j++) {
			val = nar[i][j];
			sum = 0;
			count = 0;
			is_noise = 1;

			/* верхний сосед */
			if (i - 1 >= 0) {
				sum += nar[i - 1][j];
				count++;

				if (abs(val - nar[i - 1][j]) <= 1)
					is_noise = 0;
			}

			/* нижний сосед */
			if (i + 1 < n) {
				sum += nar[i + 1][j];
				count++;

				if (abs(val - nar[i + 1][j]) <= 1)
					is_noise = 0;
			}

			/* левый сосед */
			if (j - 1 >= 0) {
				sum += nar[i][j - 1];
				count++;

				if (abs(val - nar[i][j - 1]) <= 1)
					is_noise = 0;
			}

			/* правый сосед */
			if (j + 1 < COLS) {
				sum += nar[i][j + 1];
				count++;

				if (abs(val - nar[i][j + 1]) <= 1)
					is_noise = 0;
			}

			if (is_noise == 1 && count > 0)
				/* деление целых положительных с округлением до ближайшего целого */
				temp[i][j] = (sum + count / 2) / count;
		}
	}

	for (i = 0; i < n; i++)
		for (j = 0; j < COLS; j++)
			nar[i][j] = temp[i][j];
}

void process_source (FILE *fp, int arr[][COLS], int n)
{
	int i, j;

	for (i = 0; i < n; i++)
		for (j = 0; j < COLS; j++)
			if (fscanf (fp, "%d", &arr[i][j]) != 1) {
				puts ("Incorrect input.");
				exit (EXIT_FAILURE);
			}
}

void convert (int nar[][COLS], char car[][COLS + 1], int n)
{
	int i, j;

	for (i = 0; i < n; i++) {
		for (j = 0; j < COLS; j++) {
			switch (nar[i][j]) {
				case 0: car[i][j] = ' ';  break;
				case 1: car[i][j] = '.';  break;
				case 2: car[i][j] = '\''; break;
				case 3: car[i][j] = ':';  break;
				case 4: car[i][j] = '~';  break;
				case 5: car[i][j] = '*';  break;
				case 6: car[i][j] = '=';  break;
				case 7: car[i][j] = '@';  break;
				case 8: car[i][j] = '%';  break;
				case 9: car[i][j] = '#';  break;
				default: puts ("Incorrect input."); exit (EXIT_FAILURE);
			}
		}

		car[i][COLS] = '\0';
	}
}

void write_target (FILE *fp, char arr[][COLS + 1], int n)
{
	int i;

	for (i = 0; i < n; i++) {
		fputs (arr[i], fp);
		fprintf (fp, "\n");
	}
}

int main (void)
{
	const char *ifile = "14numerical";
	const char *ofile = "14graphical";
	FILE *fp;
	int   ar[ROWS][COLS];
	char car[ROWS][COLS + 1];

	if ((fp = fopen (ifile, "r")) == NULL) {
		fprintf (stderr, "Cannot open file %s for reading.\n", ifile);
		exit (EXIT_FAILURE);
	}

	process_source (fp, ar, ROWS);
	fclose (fp);
	blur (ar, ROWS);
	convert (ar, car, ROWS);


	if ((fp = fopen (ofile, "w")) == NULL) {
		fprintf (stderr, "Cannot open file %s for writing.\n", ofile);
		exit (EXIT_FAILURE);
	}

	write_target (fp, car, ROWS);
	fclose (fp);
	puts ("Done.");

	return 0;
}

/*
$ cat 14graphical 
            *%##%*:           
            *%##%**:          
            *%##%*~*:         
            *%##%* ~*:        
            *%##%*  ~*:       
            *%##%*   ~*:      
            *%##%*    ~*:     
*************%##%*************
%%%%%%%%%%%%*%##%*%%%%%%%%%%%%
##############################
%%%%%%%%%%%%*%##%*%%%%%%%%%%%%
*************%##%*************
            *%##%*            
            *%##%*    ==      
    ''      *%##%*  *=  =*    
    ::      *%##%* *=....=*   
    ~~      *%##%*  *=  =*    
    **      *%##%*    ==      
            *%##%*    ==      
            *%##%*    ==      
*/