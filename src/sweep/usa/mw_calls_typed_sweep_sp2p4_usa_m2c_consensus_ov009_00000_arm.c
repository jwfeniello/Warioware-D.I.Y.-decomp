/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructScene_ov009 ov009_021de704_usa_m2c_consensus_sweep_sp2p4_byte
#define DeletingSceneDestructor_021de85c ov009_021de85c_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyArray target_020b6020
#define DestructWidgetList_02012908 target_02012908
#define DestructWidget_02012898 target_02012898
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructImageBuffer target_01ff81fc
#define DestructSceneControlBaseMembers target_0203553c
#define ReleaseSceneResourceSlots target_021df5ac
#define OperatorDelete_02002878 target_02002878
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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK ** DestructWidgetList_02012908(M2C_UNK **);
extern M2C_UNK target_021e1cec;
extern M2C_UNK target_021e1e80;
extern M2C_UNK target_021e1ee0;
extern M2C_UNK target_021e1f50;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
void * DestructImageBuffer(void *);
void * DestructSceneControlBaseMembers(void *, void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, s32, s32, void *);
void ReleaseSceneResourceSlots(void *);

void * DestructScene_ov009(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e1e80;
    M2C_FIELD(arg0, M2C_UNK **, 0x112B8) = &target_021e1f50;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e1ee0;
    ReleaseSceneResourceSlots(arg0);
    DestroySoundHandle(((void *)arg0) + 0x11228);
    DestroyMemberAt20(((void *)arg0) + 0x1118C);
    DestroyArray(((void *)arg0) + 0x10E88, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x10DB0);
    DestroyArray(((void *)arg0) + 0xE6E0, 0x1B, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xE608);
    DestroyArray(((void *)arg0) + 0xD4C8, 0xC, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xD3F0);
    DestroyArray(((void *)arg0) + 0xCFA0, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xCEC8);
    DestroyArray(((void *)arg0) + 0x3F08, 0x64, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3E30);
    DestroyArray(((void *)arg0) + 0x3CC0, 1, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3BE8);
    DestroyArray(((void *)arg0) + 0x2568, 0x80, 0x28, DestructImageBuffer);
    DestructSceneControlBaseMembers(arg0, &target_021e1cec);
    return arg0;
}

void * DeletingSceneDestructor_021de85c(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e1e80;
    M2C_FIELD(arg0, M2C_UNK **, 0x112B8) = &target_021e1f50;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e1ee0;
    ReleaseSceneResourceSlots(arg0);
    DestroySoundHandle(((void *)arg0) + 0x11228);
    DestroyMemberAt20(((void *)arg0) + 0x1118C);
    DestroyArray(((void *)arg0) + 0x10E88, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x10DB0);
    DestroyArray(((void *)arg0) + 0xE6E0, 0x1B, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xE608);
    DestroyArray(((void *)arg0) + 0xD4C8, 0xC, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xD3F0);
    DestroyArray(((void *)arg0) + 0xCFA0, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xCEC8);
    DestroyArray(((void *)arg0) + 0x3F08, 0x64, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3E30);
    DestroyArray(((void *)arg0) + 0x3CC0, 1, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3BE8);
    DestroyArray(((void *)arg0) + 0x2568, 0x80, 0x28, DestructImageBuffer);
    DestructSceneControlBaseMembers(arg0, &target_021e1cec);
    OperatorDelete_02002878(arg0);
    return arg0;
}

