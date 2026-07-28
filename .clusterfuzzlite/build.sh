#!/bin/bash -eu
#
# ClusterFuzzLite build script for dengioo.
#
# Builds the fuzz harnesses against the dengioo-utils layer only. This
# deliberately bypasses CMake: the top-level CMakeLists pulls in OpenGL,
# Python scripting and the deps/ submodules, none of which are needed to
# reach the targets below and none of which can be fetched offline.

BUILD_DIR="$WORK/dengioo-fuzz"
mkdir -p "$BUILD_DIR"

# CMake normally generates dengioo_config.h from dengioo_config.h.in.
# We skip CMake, so emit the minimal set of defines the utils layer needs.
# DENGIOO_HAS_LIBZ is what unlocks the inflate path in zipread.c; without
# it every DEFLATE entry is skipped with a warning.
cat > "$BUILD_DIR/dengioo_config.h" <<'CONFIG_EOF'
#ifndef DENGIOO_CONFIG_H_INCLUDED
#define DENGIOO_CONFIG_H_INCLUDED
#define CMAKE_BUILD_TYPE "Fuzz"
#define DENGIOO_VERSION "fuzz"
#define DENGIOO_LINUX
#define DENGIOO_HAS_CLOCK_GETTIME
#define DENGIOO_LOG_BUF_SIZE 2048
#define DENGIOO_LOG_FILE "dengioo.log"
#define DENGIOO_HAS_LIBZ
#endif
CONFIG_EOF

ZLIB_SRC="$SRC/deps/zlib"
UTILS_SRC="$SRC/lib/dengioo-utils/src"
INCLUDES="-I$BUILD_DIR -I$SRC/lib/dengioo-utils/include -I$ZLIB_SRC"

OBJS=""

# Vendored zlib, decompression subset only (zlib 1.3.1). Built from source
# in-tree so the build stays offline. Given its own include path so its
# internal headers cannot collide with the engine's.
for unit in adler32 crc32 inffast inflate inftrees zutil; do
    $CC $CFLAGS -I"$ZLIB_SRC" -c "$ZLIB_SRC/$unit.c" -o "$BUILD_DIR/zlib_$unit.o"
    OBJS="$OBJS $BUILD_DIR/zlib_$unit.o"
done

# vtor.c is a one-line translation unit that instantiates the header-only
# vector container. Omitting it breaks the link on vtor_create, vtor_free
# and vtor_pushback, which logging.c and confserialize.c call.
for unit in zipread stream confserialize logging str os filesys thread types vtor; do
    $CC $CFLAGS $INCLUDES -c "$UTILS_SRC/$unit.c" -o "$BUILD_DIR/$unit.o"
    OBJS="$OBJS $BUILD_DIR/$unit.o"
done

# Harnesses compile with $CC but link with $CXX: the libFuzzer runtime in
# $LIB_FUZZING_ENGINE is C++ and needs the C++ standard library.
for target in zipread_fuzzer confserialize_fuzzer; do
    $CC $CFLAGS $INCLUDES -c "$SRC/fuzz/$target.c" -o "$BUILD_DIR/$target.o"
    $CXX $CXXFLAGS $LIB_FUZZING_ENGINE \
        "$BUILD_DIR/$target.o" $OBJS \
        -lpthread -o "$OUT/$target"
done

# Package per-harness seeds using the OSS-Fuzz seed corpus convention.
for target in zipread_fuzzer confserialize_fuzzer; do
    if [ -d "$SRC/fuzz/corpus/$target" ]; then
        (cd "$SRC/fuzz/corpus/$target" && zip -q -r "$OUT/${target}_seed_corpus.zip" .)
    fi
done

cp "$SRC/fuzz/dictionary.txt" "$OUT/zipread_fuzzer.dict"