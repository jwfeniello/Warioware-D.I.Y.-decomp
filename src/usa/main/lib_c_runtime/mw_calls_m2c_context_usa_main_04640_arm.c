/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RegisterAtExit main_020b6888_usa_context
#define RegisterGlobalDestructor target_020b649c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

 RegisterGlobalDestructor();
extern M2C_UNK target_021de1c8;
extern s32 target_021de1c4;

s32 RegisterAtExit(s32 *arg0) {
    s32 temp_r2;

    if (target_021de1c4 == 0x40) {
        return -1;
    }
    temp_r2 = (target_021de1c4 * 0xC) + (s32) &target_021de1c8;
    target_021de1c4 += 1;
    RegisterGlobalDestructor(0, (s32) arg0, (void *) temp_r2);
    return 0;
}

