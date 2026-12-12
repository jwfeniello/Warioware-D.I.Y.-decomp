/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplySongSettingAndRefresh_021f8fc0 ov018_021f8fc0_usa_context
#define ApplySongSettingAndRefresh_021f9294 ov018_021f9294_usa_context
#define ShowSongGeneratorOptionPrompt2 target_021f8fe4
#define ShowSongGeneratorOptionPrompt3 target_021f92bc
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


 ShowSongGeneratorOptionPrompt2();
 ShowSongGeneratorOptionPrompt3();

void ApplySongSettingAndRefresh_021f8fc0(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x350C) = (u8) M2C_FIELD(arg0, u8 *, 0xFC8);
    ShowSongGeneratorOptionPrompt2(arg0);
}

void ApplySongSettingAndRefresh_021f9294(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x350E) = (u8) M2C_FIELD(arg0, u8 *, 0x1D90);
    ShowSongGeneratorOptionPrompt3(arg0);
}

