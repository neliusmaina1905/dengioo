/*
 * Config deserializer fuzz harness for dengioo-utils.
 *
 * Entry point: dengiooutils_confserialize_load()
 *
 * Unlike the ZIP reader, confserialize opens a path with fopen(), so the
 * harness stages the input to a temp file first.
 *
 * The first two bytes are consumed as parameters rather than content:
 * byte 0 selects the key/value separator and byte 1 toggles the
 * remove_new_line flag, so the fuzzer can explore both settings instead
 * of being pinned to one.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "dengioo-utils/confserialize.h"

static const char *CONF_TMP = "/tmp/dengioo_fuzz_conf.ini";

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    if (size < 3)
        return 0;

    char sep = (char)data[0];
    int remove_new_line = data[1] & 1;

    /* A NUL separator is rejected by load() before any parsing happens. */
    if (sep == 0)
        sep = '=';

    FILE *f = fopen(CONF_TMP, "wb");
    if (!f)
        return 0;
    fwrite(data + 2, 1, size - 2, f);
    fclose(f);

    Conf *conf = dengiooutils_confserialize_new(CONF_TMP, sep);
    if (!conf)
        return 0;

    if (dengiooutils_confserialize_load(conf, remove_new_line))
    {
        (void)dengiooutils_confserialize_get_keycount(conf);
        (void)dengiooutils_confserialize_get_value("mode", conf);
    }

    dengiooutils_confserialize_free(conf);
    return 0;
}
