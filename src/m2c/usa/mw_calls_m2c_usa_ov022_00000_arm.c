/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneFramesForMode ov022_021e9bdc_usa_m2c
#define SetPrimarySceneFrame target_021eb180
#define SetSecondarySceneFrame target_021eb1f8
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


 SetPrimarySceneFrame();
 SetSecondarySceneFrame();
extern M2C_UNK target_020c94f4;

void SetSceneFramesForMode(void *arg0) {
    M2C_FIELD(&target_020c94f4, s32 *, 0x6C) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x194) = 1;
    SetPrimarySceneFrame(arg0, 0xA);
    SetSecondarySceneFrame(arg0, 0x42, 1, 0);
}

