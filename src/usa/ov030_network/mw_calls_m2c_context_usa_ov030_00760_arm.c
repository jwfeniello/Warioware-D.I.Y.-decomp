
typedef int s32;
typedef unsigned char u8;

 target_02229dc8();
 target_0222de28();
 target_0222de38();
 target_0224312c();
 target_02243524();
extern s32 target_022297dc();
extern s32 target_0222f2e8();
extern s32 target_0222f9c4();
extern s32 target_022429bc();
extern u8 target_02255704;

void ov030_0222f1c0_usa_context(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    if ((target_02255704 == 0) && (target_022429bc(1) != 0)) {
        return;
    }
    if (target_022297dc() == 0) {
        return;
    }
    target_0224312c(0);
    if (target_02255704 == 0) {
        target_02229dc8();
        target_02243524(1, 1);
    }
    target_02243524(0, 0x15);
    if (target_02255704 == 0) {
        target_0222de38(0, 1);
        target_0222de28((s32 *) target_0222f9c4);
        return;
    }
    target_0222de38(0, 1);
    target_0222de28((s32 *) target_0222f2e8);
}

