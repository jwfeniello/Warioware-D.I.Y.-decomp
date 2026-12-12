/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TailCallLocalFunc_021defe0 ov007_021defe0_usa_m2c
#define CallShutdownSceneResources_021e009c ov007_021defd4_usa_m2c
#define ShutdownSceneResources_021e009c target_021e009c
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


 target_021defec();
 ShutdownSceneResources_021e009c();

void TailCallLocalFunc_021defe0(void) {
    target_021defec();
}

void CallShutdownSceneResources_021e009c(void) {
    ShutdownSceneResources_021e009c();
}

