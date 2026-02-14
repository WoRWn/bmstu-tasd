#include "prime.h"
#include <math.h>

static int is_prime(int num);

int get_next_prime(int num)
{
    num++;
    while ((num > 2) && !is_prime(num))
    num++;
    return num;
}

static int is_prime(int num)
{
    if (num <= 1)
        return 0;
    if (num % 2 == 0 && num > 2)
        return 0;
    
    for (int i = 3; i <= floor(sqrt(num)); i += 2)
        if (num % i == 0)
            return 0;
    return 1;
}
