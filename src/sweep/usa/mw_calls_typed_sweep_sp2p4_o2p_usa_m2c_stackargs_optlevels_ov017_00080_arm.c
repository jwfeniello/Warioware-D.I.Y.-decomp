/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawEditorObjectNameAndShow ov017_021ec440_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define GetObjectNameString target_02031018
#define SetAnimationActive target_0200ee2c
#define DrawSpriteText_020376c4 target_020376c4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_021cad24;
extern s32 target_021a2bcc;
s32 GetObjectNameString(s32, s32, s32);
void SetAnimationActive(void *, s32);
void DrawSpriteText_020376c4(void *, M2C_UNK *, s32);

void DrawEditorObjectNameAndShow(void *arg0) {
    s32 var_r7;

    DrawSpriteText_020376c4(arg0 + 0x17EB0, (s32 *) GetObjectNameString(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2bcc, M2C_FIELD(arg0, s32 *, 0x1CDBC)), 0xE);
    var_r7 = 0;
    do {
        SetAnimationActive((void *) (((var_r7 + 0x23) * 0x170) + (s32) (arg0 + 0x14AF0)), 1);
        var_r7 += 1;
    } while (var_r7 < 2);
}

