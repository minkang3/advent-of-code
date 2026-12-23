#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MIN(a, b) (((a) < (b) ? (a) : (b)))

struct forest
{
	char **arr;
	int max_row;
	int max_col;
};

#include "helper.c"

int _search(struct forest *forest, int row, int col, int size)
{
	return forest->arr[row][col] == '#' &&
		forest->arr[row][col + size] == '#' &&
		forest->arr[row + size][col] == '#' &&
		forest->arr[row + size][col + size] == '#';
}

int search(struct forest *forest, int row, int col)
{
	int total = 0;
	for (int size = 1; size < MIN((forest->max_row - row), (forest->max_col - col)); ++size) {
		total += _search(forest, row, col, size);
	}
	return total;
}

int main()
{
	struct forest forest = process_input("input.txt");
	print_forest(&forest);

	int total = 0;
	for (int row = 0; row < forest.max_row; ++row)
	{
		for (int col = 0; col < forest.max_col; ++col)
		{
			if (forest.arr[row][col] == '#')
			{
				total += search(&forest, row, col);
			}
		}
	}

	printf("Answer 1: %d\n", total);

	return 0;
}
