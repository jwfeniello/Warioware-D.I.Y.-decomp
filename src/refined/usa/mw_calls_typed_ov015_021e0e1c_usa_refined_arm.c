/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestSceneModeTransition ov015_021e0e1c_usa_refined
#define RequestSceneMode target_02002298
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_RequestSceneMode_arg0 {
    u8 padding_0[112];
    u32 field_70;
    u8 padding_74[45];
    u8 field_a1;
    u8 padding_a2[3];
    u8 field_a5;
};
struct Data_func_ov015_021e0e1c_arg0 {
    u8 padding_0[16];
    u32 field_10;
};
extern M2C_UNK target_0219f010;
extern s32 target_020c0b70;
extern s32 target_020c0b74;
extern s32 target_021a2c38;
extern s32 target_021a2c44;
extern s32 target_021a2c54;
extern s32 target_021a2c6c;
extern s32 target_021a2c70;
extern s32 target_021a2c78;
extern s32 target_021a2c80;
extern s32 target_021a2cac;
void RequestSceneMode(struct Data_RequestSceneMode_arg0 *, s32);

void RequestSceneModeTransition(struct Data_func_ov015_021e0e1c_arg0 *arg0) {
    RequestSceneMode((struct Data_RequestSceneMode_arg0 *) arg0->field_10, 0x13);
    target_021a2c44 = 0;
    target_020c0b70 = 0x78;
    target_021a2c54 = 0;
    target_021a2c6c = 0;
    target_021a2c70 = 0;
    target_021a2c78 = 0;
    target_021a2c80 = 0;
    target_020c0b74 = 0;
    target_021a2cac = 0;
    target_021a2c38 = 3;
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
}

