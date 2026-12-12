/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DoNothing_02000b98 target_02000b98
#define gsifree target_0205122c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK DoNothing_02000b98();
M2C_UNK gsifree();
extern s32 target_020775b4();
extern void *target_020c7904;
s32 target_02078214();
void target_02078254();

s32 main_02078040_usa_m2c_abi_sweep_sp2p4_natural(void *arg0) {
    M2C_UNK *sp8;
    s32 sp4;
    M2C_UNK **temp_r4;
    s32 temp_r0;
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 8);
    temp_r4 = M2C_FIELD(arg0, M2C_UNK ***, 0xC);
    temp_r0 = target_020775b4(arg0, &sp8, &sp4, M2C_FIELD(temp_r3, s32 *, 8), M2C_FIELD(temp_r3, s32 *, 4));
    if (temp_r0 == 0) {
        if ((sp8 != NULL) && (sp4 > 0)) {
            *temp_r4 = *sp8;
        } else {
            *temp_r4 = NULL;
        }
    }
    gsifree(sp8);
    return temp_r0;
}

s32 main_020781d8_usa_m2c_abi_sweep_sp2p4_natural(void *arg0) {
    DoNothing_02000b98(0x02000BC0);
    if (target_020c7904 != NULL) {
        return 0;
    }
    target_020c7904 = arg0;
    target_02078254();
    return target_02078214();
}

