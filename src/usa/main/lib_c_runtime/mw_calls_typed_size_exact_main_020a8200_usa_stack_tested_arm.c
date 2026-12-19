/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define fwrite main_020a8200_usa_stack_v0
#define FileSetOrientation target_020ad0b8
#define ResetBitStreamState target_020a7c68
#define __flush_buffer target_020a7d24
#define MemRChr target_020a8cf0
/* NAMES END */
#pragma optimize_for_size off
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    unsigned int open_mode : 2;
    unsigned int io_mode : 3;
    unsigned int buffer_mode : 2;
    unsigned int file_kind : 3;
    unsigned int file_orientation : 2;
    unsigned int binary_io : 1;
} __file_modes;

typedef struct {
    unsigned int io_state : 3;
    unsigned int free_buffer : 1;
    unsigned char eof;
    unsigned char error;
} __file_state;

typedef struct _FILE {
    u32 handle;
    __file_modes mode;
    __file_state state;
    u32 x10;
    u32 x14;
    u32 x18;
    u8 *buffer;
    u32 buffer_size;
    u8 *buffer_ptr;
    u32 buffer_len;
} FILE;

int FileSetOrientation(FILE *file, int mode);
u8 *MemRChr(const u8 *p, int c, u32 n);
void ResetBitStreamState(FILE *file);
int __flush_buffer(FILE *file, u32 *count);
void *memcpy(void *dst, const void *src, unsigned int n);

u32 fwrite(const void *ptr, u32 memb_size, u32 num_memb, FILE *file)
{
    u8 *write_ptr;
    u32 num_bytes, bytes_to_go, bytes_written;
    int ioresult;
    int always_buffer;
    u8 *newline;

    if (FileSetOrientation(file, 0) == 0)
        FileSetOrientation(file, -1);

    bytes_to_go = memb_size * num_memb;

    if (!bytes_to_go || file->state.error || file->mode.file_kind == 0)
        return 0;

    always_buffer = !file->mode.binary_io || file->mode.buffer_mode == 2 || file->mode.buffer_mode == 1;

    if (file->state.io_state == 0 && (file->mode.io_mode & 2)) {
        file->state.io_state = 1;
        ResetBitStreamState(file);
    }

    if (file->state.io_state != 1) {
        file->state.error = 1;
        file->buffer_len = 0;
        return 0;
    }

    write_ptr = (u8 *)ptr;
    bytes_written = 0;

    if (bytes_to_go && (file->buffer_ptr != file->buffer || always_buffer)) {
        file->buffer_len = file->buffer_size - (file->buffer_ptr - file->buffer);
        do {
            newline = 0;
            num_bytes = file->buffer_len;
            if (num_bytes > bytes_to_go)
                num_bytes = bytes_to_go;
            if (file->mode.buffer_mode == 1 && num_bytes)
                if ((newline = MemRChr(write_ptr, '\n', num_bytes)) != 0)
                    num_bytes = newline + 1 - write_ptr;
            if (num_bytes) {
                memcpy(file->buffer_ptr, write_ptr, num_bytes);
                write_ptr += num_bytes;
                bytes_to_go -= num_bytes;
                file->buffer_ptr += num_bytes;
                file->buffer_len -= num_bytes;
            }
            if (!file->buffer_len || newline != 0 || file->mode.buffer_mode == 0) {
                ioresult = __flush_buffer(file, 0);
                if (ioresult) {
                    file->state.error = 1;
                    file->buffer_len = 0;
                    bytes_to_go = 0;
                    break;
                }
            }
            bytes_written += num_bytes;
        } while (bytes_to_go && always_buffer);
    }

    if (bytes_to_go && !always_buffer) {
        u8 *save_buffer = file->buffer;
        u32 save_size = file->buffer_size;
        file->buffer = write_ptr;
        file->buffer_size = bytes_to_go;
        file->buffer_ptr = write_ptr + bytes_to_go;
        if (__flush_buffer(file, &num_bytes) != 0) {
            file->state.error = 1;
            file->buffer_len = 0;
        } else
            bytes_written += num_bytes;
        file->buffer = save_buffer;
        file->buffer_size = save_size;
        ResetBitStreamState(file);
        file->buffer_len = 0;
    }

    if (file->mode.buffer_mode != 2)
        file->buffer_len = 0;

    return bytes_written / memb_size;
}
