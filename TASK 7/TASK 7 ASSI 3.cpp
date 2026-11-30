#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct
{
    int type;
    double x, y;
} Dot;

typedef struct
{
    int type;
    double x1, y1, x2, y2;
} Line;

// Sort points according to x and then y
int comparePoints(const void *p1, const void *p2)
{
    Dot *a = (Dot *)p1;
    Dot *b = (Dot *)p2;

    if (a->x < b->x)
        return -1;

    if (a->x > b->x)
        return 1;

    if (a->y < b->y)
        return -1;

    if (a->y > b->y)
        return 1;

    return 0;
}

// Check the direction of three points
double cross(Dot a, Dot b, Dot c)
{
    return (b.x - a.x) * (c.y - a.y)
         - (b.y - a.y) * (c.x - a.x);
}

// Calculate the length of a line
double lineLength(Line l)
{
    double dx = l.x2 - l.x1;
    double dy = l.y2 - l.y1;

    return sqrt(dx * dx + dy * dy);
}

// Create convex hull
Dot *computeConvexHull(Dot *points, int n, int *hullCount)
{
    if (n < 1)
    {
        *hullCount = 0;
        return NULL;
    }

    qsort(points, n, sizeof(Dot), comparePoints);

    // Remove duplicate points
    int unique = 0;

    for (int i = 0; i < n; i++)
    {
        if (unique == 0 ||
            points[i].x != points[unique - 1].x ||
            points[i].y != points[unique - 1].y)
        {
            points[unique++] = points[i];
        }
    }

    n = unique;

    if (n <= 2)
    {
Dot *hull = (Dot*)malloc(n * sizeof(Dot));

        for (int i = 0; i < n; i++)
            hull[i] = points[i];

        *hullCount = n;
        return hull;
    }

Dot *hull = (Dot*)malloc(2 * n * sizeof(Dot));

    if (hull == NULL)
        return NULL;

    int count = 0;

    // Build lower hull
    for (int i = 0; i < n; i++)
    {
        while (count >= 2 &&
               cross(hull[count - 2], hull[count - 1], points[i]) <= 0)
        {
            count--;
        }

        hull[count++] = points[i];
    }

    // Build upper hull
    int lowerCount = count;

    for (int i = n - 2; i >= 0; i--)
    {
        while (count > lowerCount &&
               cross(hull[count - 2], hull[count - 1], points[i]) <= 0)
        {
            count--;
        }

        hull[count++] = points[i];
    }

    // Remove repeated starting point
    count--;

    *hullCount = count;

    return hull;
}

int main()
{
    FILE *fp = fopen("points.txt", "r");

    if (fp == NULL)
    {
        printf("Could not open points.txt\n");
        return 1;
    }

    int n;

    fscanf(fp, "%d", &n);

    if (n < 1)
    {
        printf("Invalid number of points.\n");
        fclose(fp);
        return 1;
    }

Dot *points = (Dot*)malloc(n * sizeof(Dot));

    if (points == NULL)
    {
        printf("Memory allocation failed.\n");
        fclose(fp);
        return 1;
    }

    // Read points from the file
    for (int i = 0; i < n; i++)
    {
        fscanf(fp, "%lf,%lf", &points[i].x, &points[i].y);
        points[i].type = 0;
    }

    fclose(fp);

    int hullCount;

    Dot *hull = computeConvexHull(points, n, &hullCount);

    if (hull == NULL)
    {
        printf("Could not calculate hull.\n");
        free(points);
        return 1;
    }

    double perimeter = 0;

    printf("Convex Hull Edges:\n");

    // Print each hull edge
    for (int i = 0; i < hullCount; i++)
    {
        int next = (i + 1) % hullCount;

        Line edge;

        edge.type = 1;
        edge.x1 = hull[i].x;
        edge.y1 = hull[i].y;
        edge.x2 = hull[next].x;
        edge.y2 = hull[next].y;

        double length = lineLength(edge);

        perimeter += length;

        printf("(%.4f, %.4f) to (%.4f, %.4f) = %.4f\n",
               edge.x1, edge.y1,
               edge.x2, edge.y2,
               length);
    }

    printf("\nTotal Perimeter: %.4f\n", perimeter);

    free(points);
    free(hull);

    return 0;
}
