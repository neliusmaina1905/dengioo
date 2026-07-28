set(dengioo-utils-src
src/thread.c
src/logging.c
src/confserialize.c
src/filesys.c
src/os.c
src/rng.c
src/timer.c
src/vtor.c
src/str.c
src/debug.c
src/stream.c
src/zipread.c
src/dynlib.c
src/types.c
src/assets.c
)

set(dengioo-utils-hdr
include/dengioo-utils/thread.h
include/dengioo-utils/logging.h
include/dengioo-utils/confserialize.h
include/dengioo-utils/filesys.h
include/dengioo-utils/vtor.h
include/dengioo-utils/os.h
include/dengioo-utils/rng.h
include/dengioo-utils/timer.h
include/dengioo-utils/str.h
include/dengioo-utils/debug.h
include/dengioo-utils/stream.h
include/dengioo-utils/zipread.h
include/dengioo-utils/macros.h
include/dengioo-utils/dynlib.h
include/dengioo-utils/types.h
include/dengioo-utils/assets.h
)

if(ANDROID_NDK)
    list(APPEND dengioo-utils-hdr include/dengioo-utils/platform/android.h)
    list(APPEND dengioo-utils-src src/platform/android.c )
endif()

set(dengioo-utils-link)

if(GTK3_LIBRARIES AND UNIX)
    list(APPEND dengioo-utils-link ${GTK3_LIBRARIES})
endif()

if(NOT WIN32)
    #TODO: find_package (Threads ?)
    #dlsym, dlopen, pthread
    find_library(libpthread pthread)
    if(libpthread)
        list(APPEND dengioo-utils-link ${libpthread})
    endif()
    list(APPEND dengioo-utils-link dl)
endif()

#android and logcat
if(ANDROID_NDK)
    list(APPEND dengioo-utils-link android log)
endif()

# zlib deflate
if(DENGIOO_HAS_LIBZ)
    list(APPEND dengioo-utils-link ${DENGIOO_HAS_LIBZ})
endif()

dengioo_add_lib(dengioo-utils "Utilities and Tools")
