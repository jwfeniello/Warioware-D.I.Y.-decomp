typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef int s32;

extern "C" {
extern u8 target_0224f004[];
extern u8 target_0224e926[];
extern u8 target_0224e8d4[];
extern u8 target_0224e8fc[];
extern u8 target_0224e8dc[];
extern u8 target_0224e904[];
extern u8 target_0224e8e0[];
extern u8 *target_022556c0;
s32 target_02243d7c(void *p);
void target_0224349c(void *a, void *b, void *out);
void target_0222ce50(s32 v);
void target_0223d1e0(s32 v);
}

extern "C" void ov030_0222cc60_usa_Function(void)
{
    u32 buf[2];
    s32 i;

    if (target_02243d7c(target_0224f004) == 0) {
        goto fail;
    }
    for (i = 0; i < 10; i++) {
        target_0224349c(target_0224e926 + i * 4, target_0224e8d4, buf);
        if (target_02243d7c(buf) != 0) {
            if ((s8)target_022556c0[0x61] != i) {
                goto fail;
            }
            target_0222ce50(i);
            goto done;
        }
    }
    for (i = 0; i < 2; i++) {
        target_0224349c(target_0224e8fc + i * 4, target_0224e8dc, buf);
        if (target_02243d7c(buf) != 0) {
            if ((s8)target_022556c0[0x61] != i + 10) {
                goto fail;
            }
            target_0222ce50(i + 10);
            if (i != 0) {
                goto done;
            }
            target_022556c0[0x65]++;
            if (target_022556c0[0x65] < 0x28) {
                return;
            }
            if (target_022556c0[0x66] == 0) {
                target_0223d1e0(9);
                target_022556c0[0x61] = 0xff;
                return;
            }
            target_022556c0[0x60] = 0x10;
            target_022556c0[0x65] -= 7;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        target_0224349c(target_0224e904 + i * 4, target_0224e8e0, buf);
        if (target_02243d7c(buf) != 0) {
            if ((s8)target_022556c0[0x61] != i + 12) {
                goto fail;
            }
            target_0222ce50(i + 12);
            goto done;
        }
    }
fail:
    target_0222ce50(-1);
done:
    target_022556c0[0x65] = 0;
}
