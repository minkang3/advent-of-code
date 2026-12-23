void print_forest(struct forest *forest)
{
	for (int row = 0; row < forest->max_row; ++row)
	{
		for (int col = 0; col < forest->max_col; ++col)
		{
			printf("%c", forest->arr[row][col]);
		}
		printf("\n");
	}
}

struct forest process_input(char *filename)
{
	FILE *f = fopen(filename, "r");
	char buf[256];

	int num_lines = 0;
	int num_col = 0;

	while (fgets(buf, sizeof(buf), f) != NULL)
	{
		if (num_col == 0)
			num_col = strlen(buf) - 1;
		
		num_lines++;
	}

	// printf("num col: %d, num lines: %d\n", num_col, num_lines);

	char **arr = malloc(num_lines * sizeof(*arr));
	for (int row = 0; row < num_lines; ++row)
	{
		arr[row] = malloc(num_col);
	}

	rewind(f);

	int i = 0;
	while (fgets(buf, sizeof(buf), f) != NULL)
	{
		memcpy(arr[i++], buf, num_col);
	}

	return (struct forest){ arr, num_lines, num_col };
}

