/* enum.c -- использование перечислимого типа */
#include <stdio.h>
#include <string.h>		/* для strcmp, strchr */
#include <stdbool.h>		/* typedef булева типа C99 */

#define LEN 30

char *s_gets (char *st, int n);

enum spectrum {red, orange, yellow, green, blue, violet};
const char *colors[] = {"red", "orange", "yellow", "green", "blue", "violet"};

int main (void)
{
	char choice[LEN];
	enum spectrum color;
	bool color_is_found = false;

	puts ("Enter the color (or empty row to exit):");

	while (s_gets (choice, LEN) != NULL && choice[0] != '\0') {
		for (color = red;color <= violet; color++)
			if (strcmp (choice, colors[color]) == 0) {
				color_is_found = true;
				break;
			}

		if (color_is_found)
		switch (color) {
		case red    : puts ("Roses are red."); break;
		case orange : puts ("Poppies are orange."); break;
		case yellow : puts ("Sunflowers are yellow."); break;
		case green  : puts ("Grass is green."); break;
		case blue   : puts ("Bell flowers are blue."); break;
		case violet : puts ("Violets are violet."); break;
		}
		else
			printf ("The color %s is unknown.\n", choice);

		color_is_found = false;
		puts ("Enter the next color (or empty row to exit):");
	}

	puts ("End of the program.");

	return 0;
}

char *s_gets (char *st, int n)		/* предотвращение попадания пустых символов и '\n' в имена файлов */
{
	char *ret_val;
	char *find;

	ret_val = fgets (st, n, stdin);

	if (ret_val) {
		find = strchr (st, '\n');	/* поиск символа новой строки */

		if (find)			/* если нашелся */
			*find = '\0';		/* помеситить по указанному адресу нулевой символ */
		else				/* st[i] = '\0'; сброс остального буфера */
			while (getchar () != '\n')
				continue;
	}

	return ret_val;
}
/*
$ ./enum 
Enter the color (or empty row to exit):
purple
The color purple is unknown.
Enter the next color (or empty row to exit):
yellow
Sunflowers are yellow.
Enter the next color (or empty row to exit):

End of the program.
*/