#include "dengioo-utils/timer.h"
#include "dengioo_config.h"
#ifdef DENGIOO_LINUX
#include <time.h> //clock_gettime
#endif
#ifdef DENGIOO_WIN32
#include <windows.h>
#endif

double _last, _delta, _current, _first = 0.0;

void dengiooutils_timer_set_current(double time)
{
    _current = time;
    _first = _current;
    _delta = _current - _last;
    _last = _current;
}

void dengiooutils_timer_update()
{
    double t = 0.0;
    dengiooutils_timer_get_current_r(&t);
    _current = t;
    _delta = _current - _last;
    _last = _current;

    if(_first == 0.0)
        _first = _current;
}

double dengiooutils_timer_get_delta()
{
    return _delta;
}

double dengiooutils_timer_get_current()
{
    return _current - _first;
}

int dengiooutils_timer_get_current_r(double* res)
{
    int ret = 0;
#ifdef DENGIOO_WIN32
    LARGE_INTEGER pf, pc;
    QueryPerformanceFrequency(&pf);
    /* pf could be cached but where to keep this rentrant? 
     * TODO: thread specific storage? */
    QueryPerformanceCounter(&pc);
    *res = pc.QuadPart * 1e3 / pf.QuadPart;
    ret = 1;
#endif
#ifdef DENGIOO_LINUX
    struct timespec spec;
    clock_gettime(CLOCK_REALTIME, &spec);
    *res = 1000.0 * spec.tv_sec + (double)spec.tv_nsec / 1e6;
#endif
    return ret;
}
