/* 12pseudographics.c  -- интерпретация числового изображения в картинку

Выполните упражнение 12, используя массивы переменной длины вместо стандартных массивов
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_source (FILE *fp, int n, int k, int arr[n][k])
{
	int i, j;

	for (i = 0; i < n; i++)
		for (j = 0; j < k; j++)
			if (fscanf (fp, "%d", &arr[i][j]) != 1) {
				puts ("Incorrect input.");
				exit (EXIT_FAILURE);
			}
}

void convert (int n, int k, int nar[n][k], char car[n][k+1])
{
	int i, j;

	for (i = 0; i < n; i++) {
		for (j = 0; j < k; j++) {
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

		car[i][k] = '\0';
	}
}

void write_target (FILE *fp, int n, int k, char arr[n][k+1])
{
	int i;

	for (i = 0; i < n; i++) {
		fputs (arr[i], fp);
		fprintf (fp, "\n");
	}
}

int main (void)
{
	const char *ifile = "13numerical";
	const char *ofile = "13graphical";
	FILE *fp;
	int i = 20, j = 30;
	int   ar[i][j];
	char car[i][j + 1];

	if ((fp = fopen (ifile, "r")) == NULL) {
		fprintf (stderr, "Cannot open file %s for reading.\n", ifile);
		exit (EXIT_FAILURE);
	}

	process_source (fp, i, j, ar);
	fclose (fp);
	convert (i, j, ar, car);


	if ((fp = fopen (ofile, "w")) == NULL) {
		fprintf (stderr, "Cannot open file %s for writing.\n", ofile);
		exit (EXIT_FAILURE);
	}

	write_target (fp, i, j, car);
	fclose (fp);
	puts ("Done.");

	return 0;
}

/*
$ cat 13graphical 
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