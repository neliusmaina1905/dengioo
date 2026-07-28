#ifndef RNG_H
#define RNG_H
#ifdef __cplusplus
extern "C" {
#endif
int dengiooutils_rng_int(int max);

void dengiooutils_rng_set_seed(unsigned int seed);

void dengiooutils_rng_set_seedwithtime();
#ifdef __cplusplus
}
#endif
#endif // RNG_H
