#include <stdint.h>
#include <dengioo-utils/timer.h>
#include <dengioo-utils/logging.h>
int main()
{
    /* only need second precision */
    double count = 6000.0, elapsed = 0.0;
    dengiooutils_logging_log("INFO::timer start %d secs", (uint32_t)(count / 1000));
    //quick init
    dengiooutils_timer_update();

    while(elapsed < count)
    {
        dengiooutils_timer_update();
        elapsed += dengiooutils_timer_get_delta();

        if((uint32_t)elapsed % 1000 == 0)
        {
            dengiooutils_logging_log("%u", (uint32_t)((count - elapsed + 1000.0) / 1000.0));
        }
    }

    dengiooutils_logging_log("INFO::timer done");
}
