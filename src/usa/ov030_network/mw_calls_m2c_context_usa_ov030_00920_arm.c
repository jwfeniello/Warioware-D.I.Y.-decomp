
typedef int s32;
typedef unsigned char u8;

 target_02229564();
 target_02229dc8();
 target_0222de28();
 target_0222de38();
 target_0224312c();
 target_02243524();
extern s32 target_022297dc();
extern s32 target_0222e1a8();
extern s32 target_0222f9c4();
extern s32 target_02230cc4();
extern s32 target_0223102c();
extern s32 target_022429bc();
extern u8 target_02255728;

void ov030_022316a8_usa_context(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    if ((target_02255728 == 0) && (target_022429bc(1) != 0)) {
        return;
    }
    if (target_022297dc() == 0) {
        return;
    }
    if ((target_02255728 == 0) && (target_0222e1a8() == 0)) {
        return;
    }
    target_02229564();
    target_0224312c(0);
    if (target_02255728 == 0) {
        target_02229dc8();
        target_02243524(1, 1);
    }
    target_02243524(0, 0x15);
    if (target_02255728 == 0) {
        target_0222de38(0, 1);
        target_0222de28((s32 *) target_0222f9c4);
        return;
    }
    if (target_02255728 == 2) {
        target_0222de38(0, 1);
        target_0222de28((s32 *) target_02230cc4);
        return;
    }
    target_0222de38(0, 1);
    target_0222de28((s32 *) target_0223102c);
}

