/*
 * ZIP reader fuzz harness for dengioo-utils.
 *
 * Entry point: dengiooutils_zipread_load() -> dengiooutils_zipread_decompress_cdfhr_mem()
 *
 * The engine already exposes a memory-backed Stream and a decompress-to-memory
 * path, so the harness needs no temp files and touches no filesystem.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

#include "dengioo-utils/stream.h"
#include "dengioo-utils/zipread.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    Stream stream;
    ZipRead zipread;

    /* An End of Central Directory record is 22 bytes; nothing smaller is a
     * candidate archive. Keeps the fuzzer off degenerate truncated input. */
    if (size < 22)
        return 0;

    if (!dengiooutils_stream_new_mem(data, size, &stream))
        return 0;

    if (dengiooutils_zipread_load(&stream, &zipread))
    {
        for (uint16_t i = 0; i < zipread.eocdr.cd_records; i++)
        {
            void *out = NULL;
            uint32_t out_sz = 0;

            if (dengiooutils_zipread_decompress_cdfhr_mem(&stream,
                                                          &zipread.cdfhrs[i],
                                                          &out, &out_sz) && out)
            {
                free(out);
            }
        }

        dengiooutils_zipread_free(&zipread);
    }

    dengiooutils_stream_destroy(&stream);
    return 0;
}
