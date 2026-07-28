#include "dengioo-utils/debug.h"

#include "dengioo-utils/logging.h"
#include "dengioo-utils/timer.h"
#include "dengioo-utils/filesys.h"
#include "dengioo-utils/macros.h" /* arysz */

#include "dengioo_config.h"

#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h> //ctime

#include <signal.h>

void _dengiooutils_debug_hand_termandexit(int sig);

char** trace = NULL;
char* fmt=NULL;
uint32_t traceptr=0;

struct _sigstr
{
    int sig;
    const char* str;
};

static const struct _sigstr _sigtable_exit[] =
{
    {SIGSEGV, "Segmentation fault"},
    {SIGABRT, "Abnormal execution"},
};

void dengiooutils_debug_init()
{
    trace=malloc(sizeof(char*)*DENGIOO_DEBUG_TRACESIZE);
    for (int i = 0; i < DENGIOO_DEBUG_TRACESIZE; i++) {
        trace[i]=malloc(DENGIOO_DEBUG_TRACESTRLN);
        snprintf(trace[i],DENGIOO_DEBUG_TRACESTRLN,"...");
    }
    fmt=malloc(DENGIOO_DEBUG_TRACESTRLN);

    for(size_t i = 0; i < DENGIOO_ARY_SZ(_sigtable_exit); i++)
    {
        signal(_sigtable_exit[i].sig,_dengiooutils_debug_hand_termandexit);
    }
}

void dengiooutils_debug_terminate()
{
    if(!trace)
        return;

    for (int i = 0; i < DENGIOO_DEBUG_TRACESIZE; i++) {
        if(trace[i])
            free(trace[i]);
    }
    free(trace);
    free(fmt);
    traceptr=0;
}

void dengiooutils_debug_trace_push(const char* str)
{
#ifndef DENGIOO_DEBUG
    return;
#endif

    if(traceptr==DENGIOO_DEBUG_TRACESIZE)
        traceptr=0;

    snprintf(trace[traceptr],DENGIOO_DEBUG_TRACESTRLN,"%s",str);
    traceptr++;

}

void dengiooutils_debug_trace_dump()
{
    if(!trace)
        return;

    const char* tracefile = DENGIOO_DEBUG_TRACEFILE;
    char buf[2048];
    if(dengiooutils_filesys_isinit())
    {
        snprintf(buf, sizeof(buf), "%s/logs/%s", dengiooutils_filesys_get_filesdir_dengioo(), DENGIOO_DEBUG_TRACEFILE);
        if(fopen(buf, "r"))
            tracefile = buf;
    }

    FILE* f=fopen(tracefile,"a");
    dengiooutils_timer_update();

    for (uint32_t i = DENGIOO_DEBUG_TRACESIZE; i > 0; i--) {
        snprintf(fmt,DENGIOO_DEBUG_TRACESTRLN,"%3u: %s %s",i-1,trace[i-1],i==traceptr?"<==":"");
        dengiooutils_logging_log("%s",fmt);
        if(f)
        {
            fprintf(f,"%s\n",fmt);
        }
    }
    if(f)
    {
        time_t t = time(NULL);
        fprintf(f, "%s\n", ctime(&t));
        fclose(f);

        dengiooutils_logging_log("WARNING::Trace dumped to %s", tracefile);
    }
}

void dengiooutils_debug_enter(const char* function,const char* file,const int line)
{
#ifndef DENGIOO_DEBUG
    return;
#endif

    if(!trace)
        return;

    snprintf(fmt,DENGIOO_DEBUG_TRACESTRLN,"%s, %s:%d",function,strstr(file,"dengioo"),line);
    dengiooutils_debug_trace_push(fmt);
}

void _dengiooutils_debug_hand_termandexit(int sig)
{
    const char* sigstr = "SIG____ (Not implemented!)";
    for(size_t i = 0; i < DENGIOO_ARY_SZ(_sigtable_exit); i++)
    {
        if(sig == _sigtable_exit[i].sig)
            sigstr = _sigtable_exit[i].str;
    }

    dengiooutils_debug_trace_dump();
    dengiooutils_logging_log("ERROR::%s, sig=%d\nTrace duming, exiting...", sigstr, sig);

    exit(sig + 128);
}
