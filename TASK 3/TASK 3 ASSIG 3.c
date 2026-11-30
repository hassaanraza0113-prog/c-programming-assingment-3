#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct
{
    int type;
    float x, y;
} Dot;

typedef struct
{
    int type;
    float x1, y1, x2, y2;
} Line;

typedef struct
{
    int type;
    float x1, y1, x2, y2, x3, y3;
} Triangle;

typedef struct
{
    int type;
    float side;
} Square;

typedef struct
{
    int type;
    float width, height;
} Rectangle;

// Property 1 = length or perimeter
// Property 2 = area
// Property 3 = distance from origin (for dot)

float calculateProperty(void *shapePtr, int propertyType)
{
    int type = *(int *)shapePtr;

    switch (type)
    {
        case 0:
        {
            Dot *d = (Dot *)shapePtr;

            if (propertyType == 3)
                return sqrt(d->x * d->x + d->y * d->y);

            break;
        }

        case 1:
        {
            Line *l = (Line *)shapePtr;

            float dx = l->x2 - l->x1;
            float dy = l->y2 - l->y1;

            if (propertyType == 1)
                return sqrt(dx * dx + dy * dy);

            break;
        }

        case 2:
        {
            Triangle *t = (Triangle *)shapePtr;

            float a = sqrt(pow(t->x2 - t->x1, 2) +
                           pow(t->y2 - t->y1, 2));

            float b = sqrt(pow(t->x3 - t->x2, 2) +
                           pow(t->y3 - t->y2, 2));

            float c = sqrt(pow(t->x1 - t->x3, 2) +
                           pow(t->y1 - t->y3, 2));

            if (propertyType == 1)
                return a + b + c;

            if (propertyType == 2)
            {
                float s = (a + b + c) / 2;

                return sqrt(s * (s - a) * (s - b) * (s - c));
            }

            break;
        }

        case 3:
        {
            Square *s = (Square *)shapePtr;

            if (propertyType == 1)
                return 4 * s->side;

            if (propertyType == 2)
                return s->side * s->side;

            break;
        }

        case 4:
        {
            Rectangle *r = (Rectangle *)shapePtr;

            if (propertyType == 1)
                return 2 * (r->width + r->height);

            if (propertyType == 2)
                return r->width * r->height;

            break;
        }
    }

    return -1;
}

int main()
{
    void *shapes[5];

    // Dynamically create the shapes
    Dot *d = malloc(sizeof(Dot));
    Line *l = malloc(sizeof(Line));
    Triangle *t = malloc(sizeof(Triangle));
    Square *s = malloc(sizeof(Square));
    Rectangle *r = malloc(sizeof(Rectangle));

    d->type = 0;
    d->x = 3;
    d->y = 4;

    l->type = 1;
    l->x1 = 0;
    l->y1 = 0;
    l->x2 = 3;
    l->y2 = 4;

    t->type = 2;
    t->x1 = 0;
    t->y1 = 0;
    t->x2 = 4;
    t->y2 = 0;
    t->x3 = 0;
    t->y3 = 3;

    s->type = 3;
    s->side = 5;

    r->type = 4;
    r->width = 4;
    r->height = 6;

    shapes[0] = d;
    shapes[1] = l;
    shapes[2] = t;
    shapes[3] = s;
    shapes[4] = r;

    printf("Dot distance: %.2f\n",
           calculateProperty(shapes[0], 3));

    printf("Line length: %.2f\n",
           calculateProperty(shapes[1], 1));

    printf("Triangle perimeter: %.2f\n",
           calculateProperty(shapes[2], 1));

    printf("Triangle area: %.2f\n",
           calculateProperty(shapes[2], 2));

    printf("Square area: %.2f\n",
           calculateProperty(shapes[3], 2));

    printf("Rectangle area: %.2f\n",
           calculateProperty(shapes[4], 2));

    // Free memory
    free(d);
    free(l);
    free(t);
    free(s);
    free(r);

    return 0;
}
