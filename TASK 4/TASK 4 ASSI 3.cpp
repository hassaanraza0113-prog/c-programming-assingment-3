
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define PI 3.14159265

int main()
{
    int n;

    printf("Enter an odd value of N: ");
    scanf("%d", &n);

    // Check whether N is positive and odd
    if (n < 3 || n % 2 == 0)
    {
        printf("Please enter an odd number greater than or equal to 3.");
        return 0;
    }

    // Size of the drawing area
    int width = 4 * n + 5;
    int height = 5 * n + 5;

    char pattern[150][150];

    // Fill the complete pattern with spaces
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            pattern[i][j] = ' ';
        }
    }

    /*
       Draw a pentagon by joining its five vertices.
       The same function is used for both pentagons.
    */

    int centerX = width / 2;

    // Draw two pentagons with different sizes
    for (int p = 0; p < 2; p++)
    {
        double radius;

        if (p == 0)
            radius = n * 0.65;
        else
            radius = n * 1.35;

        double centerY;

        if (p == 0)
            centerY = n + 1;
        else
            centerY = 3 * n + 2;

        int x[5], y[5];

        // Calculate the five corner points
        for (int i = 0; i < 5; i++)
        {
            double angle = -PI / 2 + i * 2 * PI / 5;

            x[i] = centerX +
                   (int)round(radius * cos(angle));

            y[i] = (int)round(centerY +
                   radius * sin(angle));
        }

        // Join each corner with the next corner
        for (int i = 0; i < 5; i++)
        {
            int next = (i + 1) % 5;

            int dx = x[next] - x[i];
            int dy = y[next] - y[i];

            int steps = abs(dx);

            if (abs(dy) > steps)
                steps = abs(dy);

            if (steps == 0)
                steps = 1;

            for (int j = 0; j <= steps; j++)
            {
                int px = x[i] + dx * j / steps;
                int py = y[i] + dy * j / steps;

                if (px >= 0 && px < width &&
                    py >= 0 && py < height)
                {
                    pattern[py][px] = '*';
                }
            }
        }
    }

    // Display the complete pattern
    printf("\n");

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            printf("%c", pattern[i][j]);
        }

        printf("\n");
    }

    return 0;
}
