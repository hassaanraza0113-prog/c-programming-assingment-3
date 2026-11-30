#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s input.txt\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");

    if (fp == NULL)
    {
        printf("File could not be opened.\n");
        return 1;
    }

    int n, generations;

    fscanf(fp, "%d", &n);
    fscanf(fp, "%d", &generations);

   // Allocate two grids dynamically
int **curr_grid = (int **)malloc(n * sizeof(int *));
int **next_grid = (int **)malloc(n * sizeof(int *));

for (int i = 0; i < n; i++)
{
    curr_grid[i] = (int *)malloc(n * sizeof(int));
    next_grid[i] = (int *)malloc(n * sizeof(int));
}

    // Read the initial grid
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            fscanf(fp, "%d", &curr_grid[i][j]);
        }
    }

    fclose(fp);
    printf("Initial Grid:\n");

for (int i = 0; i < n; i++)
{
    for (int j = 0; j < n; j++)
    {
        printf("%d ", curr_grid[i][j]);
    }
    printf("\n");
}

    for (int gen = 1; gen <= generations; gen++)
    {
        // Calculate the next generation
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                int neighbours = 0;

                // Check all 8 neighbouring cells
                for (int r = i - 1; r <= i + 1; r++)
                {
                    for (int c = j - 1; c <= j + 1; c++)
                    {
                        if (r >= 0 && r < n && c >= 0 && c < n)
                        {
                            if (r != i || c != j)
                            {
                                neighbours += curr_grid[r][c];
                            }
                        }
                    }
                }

                // Apply Game of Life rules
                if (curr_grid[i][j] == 1)
                {
                    if (neighbours == 2 || neighbours == 3)
                        next_grid[i][j] = 1;
                    else
                        next_grid[i][j] = 0;
                }
                else
                {
                    if (neighbours == 3)
                        next_grid[i][j] = 1;
                    else
                        next_grid[i][j] = 0;
                }
            }
        }

        // Copy next grid into current grid
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                curr_grid[i][j] = next_grid[i][j];
            }
        }

        printf("\nGeneration %d:\n", gen);

        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                printf("%d ", curr_grid[i][j]);
            }
            printf("\n");
        }
    }

    // Free the memory
    for (int i = 0; i < n; i++)
    {
        free(curr_grid[i]);
        free(next_grid[i]);
    }

    free(curr_grid);
    free(next_grid);

    return 0;
}
