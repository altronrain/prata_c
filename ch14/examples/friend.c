/* friend.c  -- пример вложенной стркутуры */
#include <stdio.h>

#define LEN 20

const char *msgs[5] = {
	" Thank you for this lovely evening, ",
	"You've demostrated that ",
	"marks the special kind of man. We should meet",
	"on a wonderful supper with ",
	" and have a good time"
};

struct names {			/* первая структура */
	char first[LEN];
	char last[LEN];
};

struct guy {			/* вторая структура */
	struct names handle;	/* вложенная структура */
	char favfood[LEN];
	char job[LEN];
	float income;
};

int main (void)
{
	struct guy fellow = {
		{ "Billy", "Bones" },
		"baked lobsters",
		"personal coach",
		68112.00
	};

	printf ("Dear %s, \n\n",    fellow.handle.first);
	printf ("%s%s.\n", msgs[0], fellow.handle.first);
	printf ("%s%s\n",  msgs[1], fellow.job);
	printf ("%s\n",    msgs[2]);
	printf ("%s%s%s",  msgs[3], fellow.favfood, msgs[4]);

	if (fellow.income > 150000.0)
		puts ("!!");
	else if (fellow.income > 75000.0)
		puts ("!");
	else
		puts (".");

	printf ("\n%40s%s\n ", " ", "See you soon, ");
	printf ("%40s%s\n",    " ", "Sheila");

	return 0;
}

/*
$ ./friend 
Dear Billy, 

 Thank you for this lovely evening, Billy.
You've demostrated that personal coach
marks the special kind of man. We should meet
on a wonderful supper with baked lobsters and have a good time.

                                        See you soon, 
                                         Sheila
*/