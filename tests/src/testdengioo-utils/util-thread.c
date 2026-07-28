#include <dengioo-utils/thread.h>
#include <dengioo-utils/logging.h>
#include <dengioo-utils/timer.h>
#include <stdint.h> 
#include <stdio.h> //scanf
typedef struct
{
    int a;
    float b;
    char c;
}somedata;

int run = 1;

void* startthr(void* arg)
{
    somedata* data = arg;
    dengiooutils_logging_log("INFO::thread start %d %f %c",
                             data->a,
                             data->b,
                             data->c);

    dengiooutils_timer_update();

    /* we just need tame seconds precision, we'll have to 
     * account for lost of precison by getting the last 
     * time we interrupted so we dont interupt multiple times in a second*/
    static double elapsed = 0;
    uint32_t lastint = 0;
    while(elapsed < 10000.0)
    {
        dengiooutils_timer_update();
        elapsed += dengiooutils_timer_get_delta();
        if((uint32_t)elapsed % 1000 == 0 && lastint != (uint32_t)elapsed / 1000){
            dengiooutils_logging_log("INFO::I WILL NOW INTERRUPT! %u", (uint32_t)elapsed / 1000);
            lastint = (uint32_t)elapsed / 1000;
        }
    }
    dengiooutils_logging_log("WARNING::press enter to get your input!");
    run = 0;
    return NULL;
}

int main(int argc, char *argv[])
{
    Thread thr;
    somedata data = {33, 33.3, '3'};
    char buf[256];
    dengiooutils_thread_create(startthr, &data, &thr);
    dengiooutils_logging_log("INFO::Enter some text. A thread will interrupt you every second!");
    dengiooutils_thread_wait(&thr);
    scanf("%256s", buf);
    dengiooutils_logging_log("TODO::you entered: %s\n", buf);

    return 0;
}
