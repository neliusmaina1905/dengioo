#include <dengioo-utils/rng.h>
#include <dengioo-utils/logging.h>

void tenrandomnumbersnow()
{
    int r;
    for(int i = 0; i < 10; i++)
    {
        r = dengiooutils_rng_int(10);
        dengiooutils_logging_log("%d", r);
    }
    dengiooutils_logging_log("INFO::generated 10 random numbers");
}

int main()
{
    tenrandomnumbersnow();
    //Oh no!, Why are they all the same?

    //let's try a seed
    dengiooutils_rng_set_seed(123);
    tenrandomnumbersnow();

    //still the same?
    //seed with time!
    dengiooutils_rng_set_seedwithtime();
    tenrandomnumbersnow();

    return 0;
}
