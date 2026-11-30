#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    unsigned long long sum;
    unsigned long long a;
    unsigned long long b;
} CubePair;

int compare(const void *p1, const void *p2)
{
    CubePair *x = (CubePair *)p1;
    CubePair *y = (CubePair *)p2;

    if (x->sum < y->sum)
        return -1;

    if (x->sum > y->sum)
        return 1;

    return 0;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s N\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);

    if (n < 1)
    {
        printf("N must be greater than 0.\n");
        return 1;
    }

    unsigned long long limit = 1000;
    int found = 0;

    while (found < n)
    {
        int capacity = 0;

        // Count how many cube pairs are possible
        for (unsigned long long a = 1; a * a * a <= limit; a++)
        {
            for (unsigned long long b = a;
                 a * a * a + b * b * b <= limit;
                 b++)
            {
                capacity++;
            }
        }

      CubePair *pairs = (CubePair *)malloc(capacity * sizeof(CubePair));

        if (pairs == NULL)
        {
            printf("Memory allocation failed.\n");
            return 1;
        }

        int index = 0;

        // Generate cube sums
        for (unsigned long long a = 1; a * a * a <= limit; a++)
        {
            for (unsigned long long b = a;
                 a * a * a + b * b * b <= limit;
                 b++)
            {
                pairs[index].sum = a * a * a + b * b * b;
                pairs[index].a = a;
                pairs[index].b = b;
                index++;
            }
        }

        qsort(pairs, index, sizeof(CubePair), compare);

        found = 0;

        // Check repeated sums
        for (int i = 0; i < index - 1; )
        {
            int j = i + 1;

            while (j < index && pairs[j].sum == pairs[i].sum)
                j++;

            // Two or more different pairs for the same sum
            if (j - i >= 2)
            {
                found++;

                printf("%d. %llu = ", found, pairs[i].sum);

                for (int k = i; k < j; k++)
                {
                    printf("%llu^3 + %llu^3",
                           pairs[k].a, pairs[k].b);

                    if (k < j - 1)
                        printf(" = ");
                }

                printf("\n");

                if (found == n)
                    break;
            }

            i = j;
        }

        free(pairs);

        // Expand the search limit
        if (found < n)
            limit *= 2;
    }

    return 0;
}
