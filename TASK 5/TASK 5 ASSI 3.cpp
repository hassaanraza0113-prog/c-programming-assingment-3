#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265

// Draw a line between two points
void drawLine(char **grid, int x1, int y1, int x2, int y2)
{
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);

    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;

    int error = dx - dy;

    while (1)
    {
        grid[y1][x1] = '*';

        if (x1 == x2 && y1 == y2)
            break;

        int e = 2 * error;

        if (e > -dy)
        {
            error -= dy;
            x1 += sx;
        }

        if (e < dx)
        {
            error += dx;
            y1 += sy;
        }
    }
}

// Draw a five-point star
void drawStar(char **grid, int centerX, int centerY, int radius)
{
    int x[5], y[5];

    // Find the five outer points
    for (int i = 0; i < 5; i++)
    {
        double angle = -PI / 2 + (2 * PI * i / 5);

        x[i] = centerX + (int)(radius * cos(angle));
        y[i] = centerY + (int)(radius * sin(angle));
    }

    // Connect every second point
    for (int i = 0; i < 5; i++)
    {
        int next = (i + 2) % 5;

        drawLine(grid, x[i], y[i], x[next], y[next]);
    }
}

int main()
{
    int N;

    printf("Enter an odd value of N: ");
    scanf("%d", &N);

    // Check input
    if (N < 3 || N % 2 == 0)
    {
        printf("Please enter an odd number greater than 2.");
        return 0;
    }

    // Set grid size
    int width = 6 * N + 1;
    int height = 8 * N + 1;

    // Allocate memory for the pattern
char **grid = (char **)malloc(height * sizeof(char *));

if (grid == NULL)
{
    printf("Memory allocation failed.");
    return 1;
}

for (int i = 0; i < height; i++)
{
    grid[i] = (char *)malloc(width * sizeof(char));

    if (grid[i] == NULL)
    {
        printf("Memory allocation failed.");
        return 1;
    }
}

    // Fill the grid with spaces
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            grid[i][j] = ' ';
        }
    }

    int centerX = 3 * N;

    // Draw the small upper star
    drawStar(grid, centerX, 2 * N, N);

    // Draw the bigger lower star
    drawStar(grid, centerX, 5 * N, 2 * N);

    // Print the complete pattern
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            printf("%c ", grid[i][j]);
        }

        printf("\n");
    }

    // Free allocated memory
    for (int i = 0; i < height; i++)
    {
        free(grid[i]);
    }

    free(grid);

    return 0;
}
