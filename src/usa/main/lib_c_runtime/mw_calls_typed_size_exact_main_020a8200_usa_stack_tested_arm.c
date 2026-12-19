/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define fwrite main_020a8200_usa_stack_v0
#define fwide target_020ad0b8
#define __prep_buffer target_020a7c68
#define __flush_buffer target_020a7d24
#define __memrchr target_020a8cf0
#define memcpy target_020a8c44
/* NAMES END */
#pragma optimize_for_size off
#include "wwdiy/nitro_libs.h"

int fwide(StdioFile *file, int orientation);
u8 *__memrchr(const u8 *data, int value, u32 size);
void __prep_buffer(StdioFile *file);
int __flush_buffer(StdioFile *file, u32 *written);
void *memcpy(void *destination, const void *source, unsigned int size);

/* An error ends the use of the buffer. */
#define FAIL(file) ((file)->state.error = TRUE, (file)->bufferLength = 0)

/* Writes `count` items of `size` bytes and returns how many were written.
 * Text and buffered files go through the buffer, which is written out when it
 * is full and, with line buffering, at each line end. Everything else is
 * written straight from the caller's memory, which takes the buffer's place
 * for a moment. */
u32 fwrite(const void *data, u32 size, u32 count, StdioFile *file) {
    u8 *source;
    u32 part;
    u32 left;
    u32 written;
    int failed;
    int useBuffer;
    u8 *lineEnd;

    if (fwide(file, 0) == 0) {
        fwide(file, -1);
    }
    left = size * count;
    if (!left || file->state.error || file->mode.kind == STDIO_CLOSED) {
        return 0;
    }
    useBuffer = !file->mode.binary || file->mode.buffering == STDIO_FULLY_BUFFERED ||
                file->mode.buffering == STDIO_LINE_BUFFERED;
    if (file->state.phase == STDIO_IDLE && (file->mode.access & STDIO_WRITE)) {
        file->state.phase = STDIO_WRITING;
        __prep_buffer(file);
    }
    if (file->state.phase != STDIO_WRITING) {
        FAIL(file);
        return 0;
    }
    source = (u8 *)data;
    written = 0;

    if (left && (file->bufferPosition != file->buffer || useBuffer)) {
        file->bufferLength = file->bufferSize - (file->bufferPosition - file->buffer);
        do {
            lineEnd = NULL;
            part = file->bufferLength;
            if (part > left) {
                part = left;
            }
            if (file->mode.buffering == STDIO_LINE_BUFFERED && part) {
                lineEnd = __memrchr(source, '\n', part);
                if (lineEnd != NULL) {
                    part = lineEnd + 1 - source;
                }
            }
            if (part) {
                memcpy(file->bufferPosition, source, part);
                source += part;
                left -= part;
                file->bufferPosition += part;
                file->bufferLength -= part;
            }
            if (!file->bufferLength || lineEnd != NULL || file->mode.buffering == STDIO_UNBUFFERED) {
                failed = __flush_buffer(file, NULL);
                if (failed) {
                    FAIL(file);
                    left = 0;
                    break;
                }
            }
            written += part;
        } while (left && useBuffer);
    }

    if (left && !useBuffer) {
        u8 *ownBuffer = file->buffer;
        u32 ownSize = file->bufferSize;

        file->buffer = source;
        file->bufferSize = left;
        file->bufferPosition = source + left;
        if (__flush_buffer(file, &part) != 0) {
            FAIL(file);
        } else {
            written += part;
        }
        file->buffer = ownBuffer;
        file->bufferSize = ownSize;
        __prep_buffer(file);
        file->bufferLength = 0;
    }

    if (file->mode.buffering != STDIO_FULLY_BUFFERED) {
        file->bufferLength = 0;
    }
    return written / size;
}
