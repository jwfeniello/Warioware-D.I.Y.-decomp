/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructOverlay09Scene ov009_021de4e0_usa_m2c_consensus_control_sweep_sp2p4_indexed_0_0_do_s
#define ConstructArrayElements target_020b5f70
#define DestructWidget_02012898 target_02012898
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define DestructImageBuffer target_01ff81fc
#define ConstructListControl target_02011f90
#define ConstructSceneBaseControls target_02035084
#define ConstructImageBuffer target_01ff81c4
#define ConstructResourceHandle target_0200138c
#define ClearFiveWords target_02001c34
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_021e1cec;
extern M2C_UNK target_021e1e80;
extern M2C_UNK target_021e1ee0;
extern M2C_UNK target_021e1f50;
s32 DestructWidget_02012898(void *);
void * DestructImageBuffer(void *);
void * ConstructMenuControlBaseB(void *);
void * ConstructWidgetList_02011758(void *);
void * ConstructListControl(void *);
void * ConstructSceneBaseControls(void *, void *);
void ConstructImageBuffer(void *);
void ConstructResourceHandle(void *);
void ClearFiveWords(void *);
void ConstructArrayElements(void *, s32, s32, void *, void *);

void * ConstructOverlay09Scene(void *arg0) {
    s32 var_r2;
    void *temp_r0;

    ConstructResourceHandle(arg0 + 0x112B8);
    ConstructSceneBaseControls(arg0, &target_021e1cec);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e1e80;
    M2C_FIELD(arg0, M2C_UNK **, 0x112B8) = &target_021e1f50;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e1ee0;
    ConstructArrayElements(arg0 + 0x2568, 0x80, 0x28, ConstructImageBuffer, DestructImageBuffer);
    ConstructMenuControlBaseB(arg0 + 0x3BE8);
    ConstructArrayElements(arg0 + 0x3CC0, 1, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x3E30);
    ConstructArrayElements(arg0 + 0x3F08, 0x64, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0xCEC8);
    ConstructArrayElements(arg0 + 0xCFA0, 3, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0xD3F0);
    ConstructArrayElements(arg0 + 0xD4C8, 0xC, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0xE608);
    ConstructArrayElements(arg0 + 0xE6E0, 0x1B, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x10DB0);
    ConstructArrayElements(arg0 + 0x10E88, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructListControl(arg0 + 0x11168);
    ClearFiveWords(arg0 + 0x11244);
    var_r2 = 0;
    M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D4) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24DC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24E0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24E4) = 0;
    M2C_FIELD(arg0, s32 *, 0x1125C) = 0;
    M2C_FIELD(arg0, s32 *, 0x11260) = 0;
    M2C_FIELD(arg0, s32 *, 0x11278) = 0;
    M2C_FIELD(arg0, s32 *, 0x1127C) = 0;
    M2C_FIELD(arg0, s32 *, 0x11264) = 0;
    M2C_FIELD(arg0, s32 *, 0x11268) = 0;
    M2C_FIELD(arg0, s32 *, 0x11270) = 0;
    M2C_FIELD(arg0, s32 *, 0x1126C) = (s32) M2C_FIELD(arg0, s32 *, 0x11264);
    M2C_FIELD(arg0, s32 *, 0x11274) = 0;
    M2C_FIELD(arg0, s32 *, 0x112A4) = 0;
    M2C_FIELD(arg0, s32 *, 0x112A8) = 0;
    M2C_FIELD(arg0, s32 *, 0x112B0) = 0;
    do {
        *(s8 *)((u8 *)arg0 + 0x24e8 + var_r2) = 0;
        ++var_r2;
    } while (var_r2 < 0x80);
    return arg0;
}

