#include <stdio.h>
#include <string.h>

int color_to_index(char c)
{
	switch(c)
	{
	case 'r':
		return 0;
	case 'o':
		return 1;
	case 'y':
		return 2;
	case 'g':
		return 3;
	case 'b':
		return 4;
	case 'v':
		return 5;
	}
}

int main()
{
	FILE *f = fopen("input.txt", "r");
	char buf[1024];
	char *ret;
	int len;

	ret = fgets(buf, sizeof(buf), f);

	if (ret != buf) {
		printf("Failed to read input\n");
		return 1;
	}


	len = strlen(buf);
	buf[len-- - 1] = '\0'; // strip new line
	/* printf("len: %d\n", len); */

	/* printf("%s\n", buf); */

	// roygbv roygbv
	// 012345
	// cur = 0
	// input = g = 3
	// total += 3 - 0
	// cur = 3
	// input = o = 1
	// total += input + (6 - cur)

	int total = 0;
	int cur_pos = 0;

	for (int i = 0; i < len; ++i)
	{
		// printf("%3d: curr: %d input: %c, total: %d\n", i, cur_pos, buf[i], total);
		int input = color_to_index(buf[i]);
		if (input <= cur_pos)
			total += input + (6 - cur_pos);
		else
			total += input - cur_pos;

		cur_pos = input;
	}

	printf("Answer 1: %d\n", total);

	int counts[6] = {0};
	for (int i = 0; i < len; ++i)
	{
		counts[color_to_index(buf[i])]++;
	}
	/* for (int i = 0; i < 6; ++i) */
	/* { */
	/* 	printf("%d: %d\n", i, counts[i]); */
	/* } */

	int total2 = 0;

	int r = counts[0];
	int o = counts[1];
	int y = counts[2];
	int g = counts[3];
	int b = counts[4];
	int v = counts[5];

	total2 = r * 6 +
		(v > 0) * ((v - 1) * 6 + 5) +
		(b > 0) * ((b - 1) * 6 + (v > 0 ? 5 : 4)) +
		(g > 0) * ((g - 1) * 6 + (b > 0 ? 5 : v > 0 ? 4 : 3)) +
		(y > 0) * ((y - 1) * 6 + (g > 0 ? 5 : b > 0 ? 4 : v > 0 ? 3 : 2)) +
		(o > 0) * ((o - 1) * 6 + (y > 0 ? 5 : g > 0 ? 4 : b > 0 ? 3 : v > 0 ? 2 : 1));

	printf("Answer 2: %d\n", total2);
		
	return 0;
}
