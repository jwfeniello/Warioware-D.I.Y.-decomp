/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallReleaseSongArrangementResources ov018_021ed494_usa_m2c
#define LoadSoundPanelPalette ov018_021ec2e4_usa_m2c
#define IsSoundSlotEnabled ov018_021ec084_usa_m2c
#define CopyGraphicsDataToVram target_02008f1c
#define ReleaseSongArrangementResources target_021eeb3c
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


 CopyGraphicsDataToVram();
 ReleaseSongArrangementResources();
extern M2C_UNK target_021a0ad0;
extern s32 target_021a2bac;
extern s32 target_021a2c24;
extern s32 target_021a2c50;

void CallReleaseSongArrangementResources(void) {
    ReleaseSongArrangementResources();
}

void LoadSoundPanelPalette(void *arg0) {
    CopyGraphicsDataToVram(&target_021a0ad0, 0, M2C_FIELD(arg0, s32 *, 0x2550), 0, (s32) M2C_FIELD(arg0, u16 *, 0x2554));
}

s32 IsSoundSlotEnabled(void) {
    if (target_021a2c24 == 0) {
        return 0;
    }
    if (target_021a2c24 == 1) {
        return 1;
    }
    if (M2C_FIELD(((target_021a2bac * 0x114) + target_021a2c50), u8 *, 0x116) != 0) {
        return 1;
    }
    return 0;
}

