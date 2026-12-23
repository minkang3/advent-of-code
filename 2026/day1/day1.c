#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

int main()
{
	FILE *f = NULL;
	char buf[256];
	uint32_t counts[1024];

	f = fopen("input.txt", "r");
	
	memset(counts, 0, sizeof(counts));

	int i = 1;
	while (fgets(buf, sizeof(buf), f) != NULL)
	{
		char *endptr = NULL;
		int x = strtol(buf, &endptr, 10);
		if (buf == endptr)
		{
			printf("Failed to parse number on line %d: %s\n", i, buf);
			return 1;
		}
		counts[x]++;
		i++;
	}

	fclose(f);

	int first1 = 0, second1 = 0, third1 = 0;
	for (i = 0; i < 1024; ++i)
	{
		if (counts[i] > counts[first1]) {
			third1 = second1;
			second1 = first1;
			first1 = i;
		} else if (counts[i] > counts[second1]) {
			third1 = second1;
			second1 = i;
		} else if (counts[i] > counts[third1]) {
			third1 = i;
		}
	}

	int answer1 = first1 * second1 * third1;

	printf("Answer 1: %d\n", answer1);

	int first2 = 0, second2 = 0, third2 = 0;
	counts[0] = 100;
	for (i = 100; i < 1000; ++i)
	{
		if (counts[i] <= 0)
			continue;
		if (counts[i] < counts[first2]) {
			third2 = second2;
			second2 = first2;
			first2 = i;
		} else if (counts[i] < counts[second2]) {
			third2 = second2;
			second2 = i;
		} else if (counts[i] < counts[third2]) {
			third2 = i;
		}
	}

	printf("%d: %d\n", first2, counts[first2]);
	printf("%d: %d\n", second2, counts[second2]);
	printf("%d: %d\n", third2, counts[third2]);

	int answer2 = first2 * second2 * third2;

	printf("Answer 2: %d\n", answer2);
	
	return 0;
}
