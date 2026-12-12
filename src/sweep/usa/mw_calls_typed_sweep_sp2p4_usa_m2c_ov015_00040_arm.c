/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRuleFrameControlVisibility ov015_021e1954_usa_m2c_sweep_sp2p4_natural
#define SetControlVisibility target_0200ea20
#define IsSceneRecordSlotFree target_02030b08
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 SetControlVisibility();
extern M2C_UNK target_021cad24;
extern s32 target_020c0b68;
extern s32 target_021a2c30;
s32 IsSceneRecordSlotFree();

void UpdateRuleFrameControlVisibility(s32 arg0) {
    s32 var_r1;
    void *temp_r0;

    if (IsSceneRecordSlotFree(M2C_FIELD(&target_021cad24, void **, 0xB2C), target_020c0b68) == 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    if (target_021a2c30 == 1) {
        var_r1 = 1;
    }
    temp_r0 = arg0 + 0x15D6C;
    if (var_r1 != 0) {
        SetControlVisibility(temp_r0, 0);
        return;
    }
    SetControlVisibility(temp_r0, 1);
}

