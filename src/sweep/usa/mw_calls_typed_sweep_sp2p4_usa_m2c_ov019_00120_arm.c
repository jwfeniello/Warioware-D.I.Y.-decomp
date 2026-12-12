/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditorBackgrounds ov019_021f168c_usa_m2c_sweep_sp2p4_byte
#define LoadBackgroundDefault target_02007f08
#define LoadTwoResources target_0200136c
#define UpdateScenePalettes target_02034480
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
 LoadTwoResources();
 LoadBackgroundDefault();
 UpdateScenePalettes();
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_0220f170;
extern M2C_UNK target_0220f18c;
extern M2C_UNK target_0220f354;

void LoadEditorBackgrounds(void *arg0, s32 arg1) {
    LoadTwoResources(&target_0220f170);
    LoadBackgroundDefault(&target_021a0a6c, 0x34, &target_0220f354, 0);
    LoadBackgroundDefault(&target_021a0a6c, 0x18, &target_0220f18c, 0);
    if (arg1 == 0) {
        return;
    }
    UpdateScenePalettes(((void *)arg0) + 0x5DB80);
}

