/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallShutdownSceneThread ov020_021df250_usa_m2c
#define TailCallLocalFunc_021df25c ov020_021df25c_usa_m2c
#define CallSetupSceneObjectsA ov020_021df26c_usa_m2c
#define ShutdownSceneThread target_021e08a8
#define SetupSceneObjects target_021e32fc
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


 target_021df314();
 ShutdownSceneThread();
 SetupSceneObjects();

void CallShutdownSceneThread(void) {
    ShutdownSceneThread();
}

void TailCallLocalFunc_021df25c(void) {
    target_021df314();
}

void CallSetupSceneObjectsA(void) {
    SetupSceneObjects();
}

