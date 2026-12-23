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

int in_range(struct forest *forest, int row, int col)
{
	return row >= 0 && col >= 0 && row < forest->max_row && col < forest->max_col;
}

int _search2(struct forest *forest, int row, int col, int drow, int dcol)
{
	return forest->arr[row][col] == '#' &&
		in_range(forest, row + drow, col + dcol) &&
		forest->arr[row + drow][col + dcol] == '#' &&
		in_range(forest, row + drow + dcol, col + dcol - drow) &&
		forest->arr[row + drow + dcol][col + dcol - drow] == '#' &&
		in_range(forest, row + dcol, col - drow) &&
		forest->arr[row + dcol][col - drow] == '#';
}

int search2(struct forest *forest, int row, int col)
{
	int total = 0;
	for (int drow = 0; drow < forest->max_row - row; ++drow) {
		for (int dcol = 1; dcol < forest->max_col - col; ++dcol) {
			if (drow == 0 && dcol == 0)
				continue;
			total += _search2(forest, row, col, drow, dcol);
		}
	}
	return total;
}

int main()
{
	struct forest forest = process_input("input.txt");
	// print_forest(&forest);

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

	for (int row = 0; row < forest.max_row; ++row)
	{
		for (int col = 0; col < forest.max_col; ++col)
		{
			if (forest.arr[row][col] == '#')
			{
				total += search2(&forest, row, col);
			}
		}
	}
	printf("Answer 2: %d\n", total);

	return 0;
}
