#include <stdio.h>
int ten(int);
int main()
{
    signed int n;
    scanf("%d", &n);
    if (n < 0)
        printf("-");
    if (n < 0)
        n = -n;
    int d[100];
    int m = n;
    int length = 0;
    for (int i = 0; i < 9; i++)
    {
        d[i] = (n % ten(i + 1)) / ten(i);
        m = m / 10;
        if (m != 0 && m / 10 == 0)
            length = i + 2;
    }
    for (int t = 0; t <= length - 1; t++)
    {
        printf("%d", d[t]);
    }
    printf("\n");
    return 0;
}
int ten(int j)
{
    int s = 1;
    for (int k = 0; k < j; k++)
    {
        s *= 10;
    }
    return s;
}