/* book.c  -- каталог для одной книги */
#include <stdio.h>
#include <string.h>

#define MAXTITL 41	/* максимальная длина названия + 1 */
#define MAXAUTL 31	/* максимальная длина имени автора + 1 */

char *s_gets (char *st, int n);

struct book {		/* шаблон структуры: дескриптором (именем/меткой) самой структуры является book */
	char title[MAXTITL];	/* а именем получившегося типа -- struct book */
	char author[MAXAUTL];
	float value;
};			/* конец шаблона структуры */

int main (void)
{
	struct book library;	/* объявление library в качестве переменной типа book */

	printf ("Enter the name of the book.\n");
	s_gets (library.title, MAXTITL);	/* запись значения в поле структуры */
	printf ("Enter the author's name.\n");
	s_gets (library.author, MAXAUTL);
	printf ("Enter the book's price.\n");
	scanf  ("%f", &library.value);

	printf ("%s authered by %s: $%.2f\n", library.title,
		library.author, library.value);
	printf ("%s: \"%s\" ($%.2f)\n", library.author,
		library.title, library.value);
	printf ("Done.\n");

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
$ ./book 
Enter the name of the book.
Alice in Wonderland
Enter the author's name.
Lewis Carrol
Enter the book's price.
9.99
Alice in Wonderland authered by Lewis Carrol: $9.99
Lewis Carrol: "Alice in Wonderland" ($9.99)
Done.
*/