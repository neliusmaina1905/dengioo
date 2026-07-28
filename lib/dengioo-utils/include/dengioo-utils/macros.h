/*! \file macros.h
 */


#ifndef MACROS_H
#define MACROS_H
#include "dengioo_config.h"

/*! \def DENGIOO_ARY_SZ(arr)
 *  \brief Returns the number of elements in \arr arr
 */
#define DENGIOO_ARY_SZ(arr) sizeof(arr) / sizeof(arr[0])

/*! \def DENGIOO_INLINE
 *  \brief Force compiler to inline a symbol
 */

#if defined(_MSC_VER)
#  define DENGIOO_INLINE __forceinline
#else
#  define DENGIOO_INLINE static inline __attribute((always_inline))
#endif

#if defined(DENGIOO_WIN32)
#define DENGIOO_ALIGN(t, n) __declspec(align(n)) t 
#else
#define DENGIOO_ALIGN(t, n) t __attribute__ ((aligned (n)))
#endif

#define DENGIOO_ISBITSET(var, bit) (var & (1<<bit))

/* this BS is only needed for MinGW where functions for no 
 * particular reason refuse to export.
 * This occurs in dengioo-script when python is being used*/
#ifdef _WIN32
#define DENGIOO_EXPORT __declspec(dllexport)
#else
#define DENGIOO_EXPORT
#endif
#ifndef BUILD_SHARED_LIBS
#undef DENGIOO_EXPORT 
#define DENGIOO_EXPORT
#endif

#endif // MACROS_H
