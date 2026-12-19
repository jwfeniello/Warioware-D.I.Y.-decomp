/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiRecvToBuffer main_02060e18_usa_RecvIntoBuffer
#define str_Out_of_memory_020c4bd4 target_020c4bd4
#define str_There_was_an_error_reading_from_a_socket target_020c4c10
#define gsirealloc target_02051214
/* NAMES END */
typedef int s32;
typedef unsigned char u8;

struct Buffer {
    u8 *data;
    s32 cap;
    s32 len;
};

extern "C" u8 str_Out_of_memory_020c4bd4[], str_There_was_an_error_reading_from_a_socket[];
extern "C" u8 *gsirealloc(u8 *, s32);
extern "C" void target_0206a260(void *, void *);
extern "C" s32 target_020500e8(void *, u8 *, s32, int);
extern "C" s32 target_020501f4(void *);

extern "C" int gpiRecvToBuffer(void *ctx, void *sock, Buffer *buf, s32 *outTotal, s32 *outDone)
{
    u8 *data = buf->data;
    s32 cap = buf->cap;
    s32 len = buf->len;
    s32 total = 0;
    s32 done = 0;
    s32 n;

    do {
        if (len + 0x800 > cap) {
            cap = len + 0x800;
            data = gsirealloc(data, cap + 1);
            if (data == 0) {
                target_0206a260(ctx, str_Out_of_memory_020c4bd4);
                return 1;
            }
            buf->data = data;
            buf->cap = cap;
        }
        n = target_020500e8(sock, data + len, cap - len, 0);
        if (n == -1) {
            s32 e = target_020501f4(sock);
            if (e != -6 && e != -26 && e != -76) {
                target_0206a260(ctx, str_There_was_an_error_reading_from_a_socket);
                return 3;
            }
        } else if (n == 0) {
            done = 1;
        } else {
            len += n;
            total += n;
        }
        data[len] = 0;
    } while (n >= 0 && !done && total < 0x20000);
    buf->data = data;
    buf->len = len;
    buf->cap = cap;
    *outTotal = total;
    *outDone = done;
    return 0;
}
