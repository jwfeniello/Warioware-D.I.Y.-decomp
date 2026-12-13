/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_Sleep target_020936b0
#define ProcessWdsInfo target_0220f920
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK target_0220fc58();
M2C_UNK target_0220fc74();
extern M2C_UNK target_02252850;
extern s32 OS_Sleep();
extern s32 target_0220c66c();
u32 ProcessWdsInfo();

s32 ov030_02216230_usa_m2c_verified_sweep_sp2p4_natural(void) {
    if (M2C_FIELD(&target_02252850, void **, 4) == NULL) {
        return (s32) &target_02252850;
    }
    if (M2C_FIELD(M2C_FIELD(&target_02252850, void **, 4), u16 *, 4) == 1) {
        if (M2C_FIELD(M2C_FIELD(&target_02252850, void **, 4), s32 *, 0x10) == 1) {
            target_0220fc58();
            do {

            } while ((u32) (ProcessWdsInfo() - 2) > 2U);
            target_0220fc74();
        }
        M2C_FIELD(&target_02252850, void **, 4) = NULL;
        return (s32) &target_02252850;
    }
    if (target_0220c66c() == 0) {
        do {
            OS_Sleep(0xAU);
        } while (target_0220c66c() == 0);
    }
    M2C_FIELD(&target_02252850, void **, 4) = NULL;
    return (s32) &target_02252850;
}

