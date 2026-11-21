/* 12pseudographics.c  -- интерпретация числового изображения в картинку

Создайте текстовый файл, состоящий из 20 строк по 30 целых чисел. Целые значения
должны входить в диапазон от 0 до 9 и отделяться друг от друга пробелами.
Файл является цифровым представлением изображения, при этом значения от 0 до 9
воспроизводят возрастающие уровни темноты.

Напишите программу, которая читает содержимое этого файла в массив элементов int
с размером 20 на 30. При грубом подходе к преобразованию такого цифрового представления
в изображенгие программа должна использовать значения из этого массива для инициализации
массива элементов char с размером 20 на 31. При этом 0 соответствует символу пробела,
1 -- символу точки и т.д.; большее значение представляется символом, занимающим больщую
площадь. Например, символ # может использоваться для представления 9. Последний символ
(31-й) в каждой строке должен быть нулевым, образуя в итоге массив из 20 строк. Программа
должна отобразить результирующее изображение (т.е. вывести строки) и также сохранить результат
в тестовом файле.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_source (FILE *fp, int arr[][30], int n)
{
	int i, j;

	for (i = 0; i < n; i++)
		for (j = 0; j < 30; j++)
			if (fscanf (fp, "%d", &arr[i][j]) != 1) {
				puts ("Incorrect input.");
				exit (EXIT_FAILURE);
			}
}

void convert (int nar[][30], char car[][31], int n)
{
	int i, j;

	for (i = 0; i < 20; i++)
		for (j = 0; j < 30; j++) {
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

			if (j == 29)
				car[i][j+1] = '\0';
		}
}

void write_target (FILE *fp, char arr[][31], int n)
{
	int i;

	for (i = 0; i < n; i++) {
		fputs (arr[i], fp);
		fprintf (fp, "\n");
	}
}

int main (void)
{
	const char *ifile = "12numerical";
	const char *ofile = "12graphical";
	FILE *fp;
	int   ar[20][30];
	char car[20][31];

	if ((fp = fopen (ifile, "r")) == NULL) {
		fprintf (stderr, "Cannot open file %s for reading.\n", ifile);
		exit (EXIT_FAILURE);
	}

	process_source (fp, ar, 20);
	fclose (fp);
	convert (ar, car, 20);


	if ((fp = fopen (ofile, "w")) == NULL) {
		fprintf (stderr, "Cannot open file %s for writing.\n", ofile);
		exit (EXIT_FAILURE);
	}

	write_target (fp, car, 20);
	fclose (fp);
	puts ("Done.");

	return 0;
}

/*
$ cat 12graphical 
  #         *%##%*'           
    #       *%##%**'          
            *%.#%*~*'         
    #       *%##%* ~*'        
  #         *%##%*  ~*'       
            *%#.%*   ~*'      
            *%##%*    ~*'     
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