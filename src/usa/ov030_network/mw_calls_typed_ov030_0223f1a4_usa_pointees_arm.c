/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitFileHandle target_02098a98
#define FileResetSeekState target_02098dc0
#define FS_OpenFile target_02098d78
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK InitFileHandle();
M2C_UNK FileResetSeekState();
extern u16 *target_022557c0;
s32 FS_OpenFile();
s32 target_020a1ee0();
s32 target_020a1f60();
s32 target_020a2450();

M2C_UNK * ov030_0223f1a4_usa_pointees(s32 *arg0) {
    union { M2C_UNK value; u8 bytes[72]; } sp0;
    M2C_UNK *var_r4;
    M2C_UNK *var_r5;
    u16 *temp_r1;

    var_r5 = NULL;
    if (*arg0 == 0) {
        var_r4 = NULL;
        goto block_5;
    }
    InitFileHandle(&sp0.value);
    if (FS_OpenFile(&sp0.value, *arg0) == 0) {
        return NULL;
    }
    var_r4 = &sp0.value;
block_5:
    if (target_020a1ee0(var_r4) != 0) {
        M2C_FIELD(target_022557c0, u16 **, 0x1B144) = (u16 *) (((u8 *)(target_022557c0) + 0x2C));
        temp_r1 = M2C_FIELD(target_022557c0, u16 **, 0x1B144);
        if ((temp_r1 != NULL) && (target_020a1f60(var_r4, temp_r1, 0x10000) != 0) && (target_020a2450(arg0, M2C_FIELD(target_022557c0, u16 **, 0x1B144)) != 0)) {
            var_r5 = (M2C_UNK *)1;
        }
    }
    if (var_r4 == &sp0.value) {
        FileResetSeekState();
    }
    return var_r5;
}

