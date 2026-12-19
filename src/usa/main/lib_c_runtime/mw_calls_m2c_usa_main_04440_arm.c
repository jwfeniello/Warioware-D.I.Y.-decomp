/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define strlen main_020ab40c_usa_m2c
#define _ftell main_020a8694_usa_m2c
#define rand main_020ab214_usa_m2c
#define gRandSeed target_020c8370
#define gErrno target_021de1a0
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern int gErrno;
extern u32 gRandSeed;

/* The signed byte is needed for the same code. */
int strlen(const u8 *text) {
    int length = -1;
    s8 character;

    do {
        character = *text;
        text++;
        length++;
    } while (character != 0);
    return length;
}

#define FILE_ERROR 40

/* Position in a file: that of the buffer plus what was used of it, less the
 * characters ungetc gave back. */
int _ftell(StdioFile *file) {
    int position;
    u32 phase;
    u8 kind = file->mode.kind;

    /* neither STDIO_DISK_FILE nor STDIO_CONSOLE; the code adds 255 */
    if ((u8)(kind + 0xFF) > 1 || file->state.error) {
        gErrno = FILE_ERROR;
        return -1;
    }
    phase = file->state.phase;
    if (phase == STDIO_IDLE) {
        return file->position;
    }
    position = file->bufferFilePosition + (file->bufferPosition - file->buffer);
    if (phase >= STDIO_REREADING) {
        position -= phase - STDIO_READING;
    }
    return position;
}

/* A random number from 0 to 0x7FFF. */
int rand(void) {
    gRandSeed = gRandSeed * 0x41C64E6D + 12345;
    return 0x7FFF & (gRandSeed >> 16);
}
