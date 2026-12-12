/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleProfileSliderDrag ov027_021dfb58_usa_variable_lifetimes
#define _s32_div_f target_020b3f68
#define GetTouchPosition target_020059b4
#define PlaySoundEffect target_02005ba4
#define ResetMusicSceneGlobalsAndInit target_021e145c
#define ShiftLeft6 target_020346b8
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define GetTempoScaledValue target_02034698
#define SetEntryAnimation target_02011960
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

struct Data_GetTouchPosition_arg0 {
    u8 padding_0[2068];
    u32 field_814;
};
struct Data_SetEntryAnimation_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[358];
    s16 field_16e;
};
struct Data_func_ov027_021dfb58_arg0 {
    u8 padding_0[53636];
    u32 field_d184;
    u8 padding_d188[4];
    u32 field_d18c;
    u8 padding_d190[48];
    u32 field_d1c0;
};
struct Data_func_ov027_021dfb58_arg1 {
    u8 padding_0[20];
    u16 field_14;
};
struct Data_func_ov027_021dffec_arg0 {
    u8 padding_0[53640];
    u32 field_d188;
    u8 padding_d18c[8];
    u32 field_d194;
    u8 padding_d198[44];
    u32 field_d1c4;
};
struct Data_func_ov027_021dffec_arg1 {
    u8 padding_0[22];
    u16 field_16;
};
struct Data_func_ov027_021e0c74_arg0 {
    u8 padding_0[53696];
    u32 field_d1c0;
};
struct Data_func_ov027_021e0e3c_arg0 {
    u8 padding_0[53696];
    u32 field_d1c0;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021e1454;
extern M2C_UNK ResetMusicSceneGlobalsAndInit;
extern struct Data_GetTouchPosition_arg0 target_020c97d8;
extern void *target_021cb850;
s32 ShiftLeft6(s32, s32);
s32 NNS_SndArcPlayerStartSeqArcEx(s32, s32, s32, s32, s32, s32);
s32 _s32_div_f(s32, s32);
u16 * GetTouchPosition(struct Data_GetTouchPosition_arg0 *);
u16 GetTempoScaledValue(s32, s32);
void PlaySoundEffect(void *, s32);
void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);
void NNS_SndPlayerSetVolume(u32 *, s8);
void NNS_SndPlayerSetTrackPitch(u32 *, s32, s32);
void SndPlayerSetTrackPan(u32 *, s32, s8);
void NNS_SndPlayerSetTempoRatio(u32 *, u16);

void HandleProfileSliderDrag(struct Data_func_ov027_021dfb58_arg0 *arg0, struct Data_func_ov027_021dfb58_arg1 *arg1) {
    s32 var_r1;
    s32 temp_r2;
    s32 var_r4;
    u32 temp_r3;
    u32 temp_r5;

    var_r4 = arg0->field_d18c + (*GetTouchPosition(&target_020c97d8) - arg0->field_d184);
    if (var_r4 > 0xEE) {
        var_r4 = 0xEE;
    }
    if (var_r4 < 0xB2) {
        var_r4 = 0xB2;
    }
    arg1->field_14 = (u16) var_r4;
    temp_r5 = arg0->field_d1c0;
    arg0->field_d1c0 = (u32) _s32_div_f((var_r4 - 0xB2) << 0xC, 0x3C);
    if (var_r4 >= 0xEE) {
        arg0->field_d1c0 = 0x1000;
    }
    if (var_r4 <= 0xB2) {
        arg0->field_d1c0 = 0;
    }
    temp_r3 = arg0->field_d1c0;
    if (temp_r5 == temp_r3) {
        return;
    }
    var_r1 = 0;
    while (var_r1 < 0x18) {
        temp_r2 = var_r1 * 0xAA;
        if ((((s32) temp_r5 < temp_r2) && ((s32) temp_r3 >= temp_r2)) || (((s32) temp_r5 >= temp_r2) && ((s32) temp_r3 < temp_r2))) {
            PlaySoundEffect(&arg0->padding_0[0x154] + 0xD000, 0x3A);
            return;
        }
        var_r1 += 1;
    }
    return;
}
