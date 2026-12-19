/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define keyboard_touch ov030_0222b1a4_usa_Function
#define keyboard_exchangeBack target_0222b3a8
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef int s32;

extern "C" {
extern u32 target_0224f004[];
extern u32 target_0224e658[];
extern u32 target_0224e614[];
extern u32 target_0224e648[];
extern u32 target_0224e638[];
extern u32 target_0224e628[];
extern u32 target_0224e610[];
extern u8 *target_022556bc;
s32 target_02243d7c(void *p);
void target_0224349c(void *a, void *b, void *out);
void keyboard_exchangeBack(s32 v);
void target_0223d1e0(s32 v);
}

extern "C" void keyboard_touch(void)
{
    u32 buf[2];
    s32 i;

    if (target_02243d7c(target_0224f004) == 0) {
        goto fail;
    }
    for (i = 0; i < 0x2f; i++) {
        target_0224349c(&target_0224e658[i], target_0224e614, buf);
        if (target_02243d7c(buf) != 0) {
            if ((s8)target_022556bc[0x11e] != i) {
                goto fail;
            }
            keyboard_exchangeBack(i);
            goto done;
        }
    }
    for (i = 2; i < 4; i++) {
        target_0224349c(&target_0224e638[i - 2], &target_0224e648[i - 2], buf);
        if (target_02243d7c(buf) != 0) {
            if ((s8)target_022556bc[0x11e] != i + 0x2f) {
                goto fail;
            }
            keyboard_exchangeBack(i + 0x2f);
            if (i != 3) {
                return;
            }
            target_022556bc[0x122]++;
            if (target_022556bc[0x122] < 0x28) {
                return;
            }
            if (target_022556bc[0x123] == 0) {
                target_0223d1e0(9);
                target_022556bc[0x11e] = 0xff;
                return;
            }
            target_022556bc[0x11c] = 0x80;
            target_022556bc[0x122] -= 7;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        target_0224349c(&target_0224e628[i], target_0224e610, buf);
        if (target_02243d7c(buf) != 0) {
            if ((s8)target_022556bc[0x11e] != i + 0x33) {
                goto fail;
            }
            keyboard_exchangeBack(i + 0x33);
            goto done;
        }
    }
fail:
    keyboard_exchangeBack(-1);
done:
    target_022556bc[0x122] = 0;
}
