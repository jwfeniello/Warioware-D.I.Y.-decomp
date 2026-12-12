/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyGeneratedPatternToSongRecords ov018_021fa2ac_usa_recovered_types
#define MemCopyAsm target_020956d8_a3
#define NextMicrogameRandomValue target_01ff8024_a1
#define FindMatchingGeneratorPhrases target_021fab04_a7
#define ComputeOctaveShiftTowardPitch target_021fac44_a4
#define GetScaleNotePitch target_021fad88_a2
#define GetScaleDegreeForPitch target_021fadf0_a2
#define ChooseGeneratorChordTone target_021faf94_a3
#define FitPitchToEditorRange target_021facec_a4
#define _s32_div_f target_020b3f68_a2
#define RuntimeU32Div target_020b4174_a2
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

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef signed char schar;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code();
#define true 1
#define false 0
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define LZCOUNT(x) __clz((u32)(x))
#define SUB84(a,n) ((u32)((u64)(a)>>(8*(n))))
#define CONCAT31(a,b) (((u32)(a)<<8)|(u8)(b))
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
struct Data_NextMicrogameRandomValue_arg0 {
    u32 field_0;
    u32 field_4;
    u8 padding_8[4];
    u32 field_c;
    u32 field_10;
    u32 field_14;
    u32 * field_18;
    u32 field_1c;
    u32 field_20;
};
struct Data_func_ov018_021fa018_arg0 {
    u8 padding_0[13593];
    s8 field_3519;
    u8 padding_351a[82];
    u32 field_356c;
};
struct Data_func_ov018_021fa0c8_arg0 {
    u8 padding_0[13583];
    u8 field_350f;
    u8 padding_3510[1];
    s8 field_3511;
    u8 padding_3512[8];
    s8 field_351a;
    s8 field_351b;
    u8 padding_351c[104];
    u8 * field_3584;
};
struct Data_func_ov018_021fa1c0_arg0 {
    u8 padding_0[13583];
    u8 field_350f;
    u8 padding_3510[9];
    s8 field_3519;
    s8 field_351a;
    s8 field_351b;
    u8 padding_351c[108];
    u8 * field_3588;
};
struct Data_func_ov018_021fa2ac_arg0 {
    u8 padding_0[13583];
    u8 field_350f;
    u8 padding_3510[9];
    s8 field_3519;
    u8 padding_351a[114];
    u8 * field_358c;
};
struct Data_func_ov018_021fa330_arg0 {
    u8 padding_0[13583];
    u8 field_350f;
};
struct Data_func_ov018_021fa498_arg0 {
    u8 padding_0[13582];
    u8 field_350e;
    u8 padding_350f[85];
    u32 field_3564;
    u32 field_3568;
};
struct Data_func_ov018_021fa5a8_arg0_field3560 {
    u8 padding_0[2];
    s8 field_2;
};
struct Data_func_ov018_021fa5a8_arg0 {
    u8 padding_0[13582];
    u8 field_350e;
    u8 padding_350f[11];
    s8 field_351a;
    s8 field_351b;
    u8 padding_351c[56];
    u8 field_3554;
    u8 padding_3555[1];
    s8 field_3556;
    u8 padding_3557[9];
    struct Data_func_ov018_021fa5a8_arg0_field3560 * field_3560;
    u8 padding_3564[28];
    u8 * field_3580;
};
struct Data_func_ov018_021faedc_arg1 {
    u8 padding_0[13664];
    u8 * field_3560;
};
struct Data_func_ov018_021fab04_arg0 {
    u8 padding_0[13696];
    u8 * field_3580;
};
struct Data_func_ov018_021facec_arg0 {
    u8 padding_0[13594];
    s8 field_351a;
    s8 field_351b;
};
struct Data_func_ov018_021fad88_arg0_field3560 {
    u8 padding_0[2];
    s8 field_2;
};
struct Data_func_ov018_021fad88_arg0 {
    u8 padding_0[13582];
    u8 field_350e;
    u8 padding_350f[81];
    struct Data_func_ov018_021fad88_arg0_field3560 * field_3560;
};
struct Data_func_ov018_021fadf0_arg0_field3560 {
    u8 padding_0[2];
    s8 field_2;
};
struct Data_func_ov018_021fadf0_arg0 {
    u8 padding_0[13582];
    u8 field_350e;
    u8 padding_350f[81];
    struct Data_func_ov018_021fadf0_arg0_field3560 * field_3560;
};
struct Data_func_ov018_021faf94_arg0_field3560 {
    u8 padding_0[2];
    s8 field_2;
};
struct Data_func_ov018_021faf94_arg0 {
    u8 padding_0[13582];
    u8 field_350e;
    u8 padding_350f[11];
    s8 field_351a;
    s8 field_351b;
    u8 padding_351c[68];
    struct Data_func_ov018_021faf94_arg0_field3560 * field_3560;
};
extern s32 NextMicrogameRandomValue(struct Data_NextMicrogameRandomValue_arg0 *);
extern s32 FindMatchingGeneratorPhrases(struct Data_func_ov018_021fab04_arg0 *, void *, s32, u8, u32, s8, u8);
extern s32 ComputeOctaveShiftTowardPitch(s32, s32, s32, s32);
extern s32 GetScaleNotePitch(struct Data_func_ov018_021fad88_arg0 *, s32);
extern s32 GetScaleDegreeForPitch(struct Data_func_ov018_021fadf0_arg0 *, s32);
extern s32 ChooseGeneratorChordTone(struct Data_func_ov018_021faf94_arg0 *, s32, s32);
extern s8 FitPitchToEditorRange(struct Data_func_ov018_021facec_arg0 *, s32, s32, s32);
extern u64 _s32_div_f(s32, s32);
extern u64 RuntimeU32Div(u32, u32);
extern u8 target_01ffe200[];
extern u8 target_02200504[];
extern u8 target_02207820[];
extern u8 target_02207dc4[];
extern u8 target_02208158[];
extern u8 target_02208258[];
extern u8 target_02208398[];
extern u8 target_02208598[];
extern u8 target_02208798[];
extern u8 target_02208ad8[];
extern u8 target_022094d8[];
extern u8 target_0220a244[];
extern u8 target_0220a69c[];
extern u8 target_0220a71c[];
extern u8 target_0220a79c[];
extern u8 target_0220a8a4[];
extern u8 target_0220a964[];
extern u8 target_0220ac1c[];
extern u8 target_0220ad1c[];
extern u8 target_0220ae9c[];
extern u8 target_0220b09c[];
extern u8 target_0220b29c[];
extern u8 target_0220b5dc[];
extern u8 target_0220c3dc[];
extern u8 target_0220c574[];
extern u8 target_0220c634[];
extern u8 target_0220c774[];
extern u8 target_0220c8f4[];
extern void MemCopyAsm(void *, u32, u32);

void CopyGeneratedPatternToSongRecords(struct Data_func_ov018_021fa2ac_arg0 *arg0,int arg1)

{
  int iVar1;
  int iVar2;
  
  for (iVar1 = 0; iVar1 < (int)(uint)((unsigned int)arg0->field_350f >> 2); iVar1 = iVar1 + 1) {
    iVar2 = iVar1 * 0x114 + arg1;
    *(uchar *)(iVar2 + 0x104) = arg0->field_358c[arg0->field_3519 * 0x84 + 1];
    *(uchar *)(iVar2 + 0x10e) = arg0->field_358c[arg0->field_3519 * 0x84];
    MemCopyAsm(arg0->field_358c + arg0->field_3519 * 0x84 + 4,iVar2 + 0x80,0x80);
  }
  return;
}
