/* names1.c  -- передача структуры по адресу */
#include <stdio.h>
#include <string.h>

#define NLEN 30

struct namect {
	char fname[NLEN];
	char lname[NLEN];
	int letters;
};

void getinfo  (struct namect *);
void makeinfo (struct namect *);
void showinfo (const struct namect *);
char *s_gets  (char *st, int n);

int main (void)
{
	struct namect person;

	getinfo  (&person);
	makeinfo (&person);
	showinfo (&person);

	return 0;
}

void getinfo (struct namect *pst)
{
	printf ("Enter your first name.\n");
	s_gets (pst->fname, NLEN);
	printf ("Enter your last name.\n");
	s_gets (pst->lname, NLEN);
}

void makeinfo (struct namect *pst)
{
	pst->letters = strlen (pst->fname) + strlen (pst->lname);
}

void showinfo (const struct namect *pst)
{
	printf ("%s %s, your full name consists of %d letters.\n",
		pst->fname, pst->lname, pst->letters);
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
$ ./names1
Enter your first name.
Kirill
Enter your last name.
Komarov
Kirill Komarov, your full name consists of 13 letters.
*/