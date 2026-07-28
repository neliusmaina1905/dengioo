#ifndef TIMER_H
#define TIMER_H

#ifdef __cplusplus
extern "C" {
#endif

/* none of these are thread safe, use get_current_t
 * for safety
 */

void dengiooutils_timer_set_current(double time);

void dengiooutils_timer_update();

double dengiooutils_timer_get_delta();

double dengiooutils_timer_get_current();

/* hi res timer, not necesarrily the time since
 * boot or time since epoch, its platform 
 * dependent
 */
int dengiooutils_timer_get_current_r(double* res);

#ifdef __cplusplus
}
#endif

#endif // TIMER_H
