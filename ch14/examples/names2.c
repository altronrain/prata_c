/* names2.c  -- передача структуры по значению */
#include <stdio.h>
#include <string.h>

#define NLEN 30

struct namect {
	char fname[NLEN];
	char lname[NLEN];
	int letters;
};

struct namect getinfo  (void);
struct namect makeinfo (struct namect);
void showinfo (const struct namect);
char *s_gets  (char *st, int n);

int main (void)
{
	struct namect person;

	person = getinfo  ();
	person = makeinfo (person);
	showinfo (person);

	return 0;
}

struct namect getinfo (void)
{
	struct namect temp;

	printf ("Enter your first name.\n");
	s_gets (temp.fname, NLEN);
	printf ("Enter your last name.\n");
	s_gets (temp.lname, NLEN);

	return temp;
}

struct namect makeinfo (struct namect info)
{
	info.letters = strlen (info.fname) + strlen (info.lname);

	return info;
}

void showinfo (const struct namect info)
{
	printf ("%s %s, your full name consists of %d letters.\n",
		info.fname, info.lname, info.letters);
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
$ ./names2
Enter your first name.
Kirill
Enter your last name.
Komarov
Kirill Komarov, your full name consists of 13 letters.
*/