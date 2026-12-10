/* func_ptr.c -- использование указателей на функции */
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define LEN 81

char *s_gets (char *st, int n);
char showmenu (void);
void eatline (void);		/* читает до конца строки */
void show (void (*fp)(char *), char *str);
void ToUpper (char *);		/* преобразует строку в верхний регистр */
void ToLower (char *);		/* преобразует строку в нижний регистр */
void Transpose (char *);	/* меняет местами регистры */
void Dummy (char *);		/* оставляет строку неизменной */

int main (void)
{
	char line[LEN];
	char copy[LEN];
	char choice;
	void (*pfun)(char *);	/* указатель на функцию, принимающую char * и ничего не возвращающую */

	puts ("Enter the line (empty line results program exit):");

	while (s_gets (line, LEN) != NULL && line[0] != '\0') {
		while ((choice = showmenu ()) != 'n') {
			switch (choice) {	/* установка указателя на функцию */
				case 'u' : pfun = ToUpper; break;
				case 'l' : pfun = ToLower; break;
				case 't' : pfun = Transpose; break;
				case 'o' : pfun = Dummy; break;
			}
			strcpy (copy, line);	/* сделать копию для show() */
			show (pfun, copy);	/* использовать выбранную функцию */
		}

		puts ("Enter the line (empty line results program exit):");
	}

	puts ("The end of the program.");
	return 0;
}

char showmenu (void)
{
	char ans;

	puts ("Enter your choice:");
	puts ("u) upper case                l) lower case");
	puts ("t) swap cases                o) original case");
	puts ("n) next row");
	ans = getchar ();
	ans = tolower (ans);
	eatline ();

	while (strchr ("ulton", ans) == NULL) {		/* типичный паттерн проверки корректного ввода */
		puts ("Enter u, l, t, o or n:");
		ans = tolower (getchar ());
		eatline ();
	}

	return ans;
}

void eatline (void)
{
	while (getchar () != '\n')
		continue;
}

void ToUpper (char *str)
{
	while (*str) {
		*str = toupper (*str);
		str++;
	}
}

void ToLower (char *str)
{
	while (*str) {
		*str = tolower (*str);
		str++;
	}
}

void Transpose (char *str)
{
	while (*str) {
		if (islower (*str))
			*str = toupper (*str);
		else if (isupper (*str))
			*str = tolower (*str);
		str++;
	}
}

void Dummy (char *str)
{
	/* оставляет строку неизменной */
}

void show (void (*fp)(char *), char *str)
{
	(*fp) (str);	/* применение выбранной функции к str */
	puts (str);	/* отображение результата */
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
22:18 $ ./func_ptr 
Enter the line (empty line results program exit):
Does C make you feel loopy?
Enter your choice:
u) upper case                l) lower case
t) swap cases                o) original case
n) next row
t
dOES c MAKE YOU FEEL LOOPY?
Enter your choice:
u) upper case                l) lower case
t) swap cases                o) original case
n) next row
u
DOES C MAKE YOU FEEL LOOPY?
Enter your choice:
u) upper case                l) lower case
t) swap cases                o) original case
n) next row
l
does c make you feel loopy?
Enter your choice:
u) upper case                l) lower case
t) swap cases                o) original case
n) next row
o
Does C make you feel loopy?
Enter your choice:
u) upper case                l) lower case
t) swap cases                o) original case
n) next row
n
Enter the line (empty line results program exit):

The end of the program.
*/