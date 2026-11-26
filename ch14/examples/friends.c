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
	struct guy fellow[2] = {
		{
			{ "Billy", "Bones" },
			"baked lobsters",
			"personal coach",
			68112.00
		},
		{
			{ "Jim", "Hawkins" },
			"fish fricassee",
			"tabloids editor",
			232400.00
		},
	};
	struct guy *him;	/* указатель на стрктуру */

	printf ("address #1: %p #2: %p\n", &fellow[0], &fellow[1]);
	him = &fellow[0];	/* укеазатель указывает на первый элемент структуры fellow */
	printf ("pointer #1: %p #2: %p\n", him, him + 1);
	printf ("him->income is $%.2f; (*him).income is $%.2f\n",
		him->income, (*him).income);
	him++;
	printf ("him->favfood is %s; him->handle.last is %s\n",
		him->favfood, him->handle.last);

	return 0;
}

/*
$ ./friends
address #1: 0x7ffe8a1ac810 #2: 0x7ffe8a1ac864
pointer #1: 0x7ffe8a1ac810 #2: 0x7ffe8a1ac864
him->income is $68112.00; (*him).income is $68112.00
him->favfood is fish fricassee; him->handle.last is Hawkins
*/