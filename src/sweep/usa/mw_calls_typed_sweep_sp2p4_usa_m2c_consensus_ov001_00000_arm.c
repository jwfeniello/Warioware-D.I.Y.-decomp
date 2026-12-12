/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SceneDestructor_021de6d8 ov001_021de6d8_usa_m2c_consensus_sweep_sp2p4_byte
#define DeletingSceneDestructor_021de844 ov001_021de844_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyArray target_020b6020
#define DestructWidgetList_02012908 target_02012908
#define DestructWidget_02012898 target_02012898
#define DestroySoundHandle target_02005b70
#define DestructImageBufferC target_02008c44
#define DestructTextPanel target_02046c20
#define ReleaseTransferSceneResources target_021e0aa8
#define DestroyMemberAt20 target_0200cd04
#define DestructImageBuffer target_01ff81fc
#define DestructSceneControlBaseMembers target_0203553c
#define FreeSceneBuffers target_021df56c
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
M2C_UNK ** DestructTextPanel(M2C_UNK **);
extern M2C_UNK target_021e0690;
extern M2C_UNK ReleaseTransferSceneResources;
extern M2C_UNK target_021e0b08;
extern M2C_UNK target_021e0b78;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
void * DestructImageBuffer(void *);
void * DestructImageBufferC(void *);
void * DestructSceneControlBaseMembers(void *, void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, s32, s32, void *);
void FreeSceneBuffers(void *);

void * SceneDestructor_021de6d8(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &ReleaseTransferSceneResources;
    M2C_FIELD(arg0, M2C_UNK **, 0x44A4) = &target_021e0b78;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e0b08;
    FreeSceneBuffers(arg0);
    DestructTextPanel(((void *)arg0) + 0x4178);
    DestroySoundHandle(((void *)arg0) + 0x415C);
    DestroyMemberAt20(((void *)arg0) + 0x40C0);
    DestroyArray(((void *)arg0) + 0x3F2C, 1, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3E54);
    DestroyArray(((void *)arg0) + 0x3B74, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3A9C);
    DestroyArray(((void *)arg0) + 0x37BC, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x36E4);
    DestroyArray(((void *)arg0) + 0x2714, 0xB, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x263C);
    DestroySoundHandle(((void *)arg0) + 0x2634);
    DestroySoundHandle(((void *)arg0) + 0x262C);
    DestructImageBufferC(((void *)arg0) + 0x2618);
    DestructImageBufferC(((void *)arg0) + 0x2604);
    DestroyArray(((void *)arg0) + 0x25A0, 5, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x24D8, 5, 0x28, DestructImageBuffer);
    DestructSceneControlBaseMembers(arg0, &target_021e0690);
    return arg0;
}

void * DeletingSceneDestructor_021de844(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &ReleaseTransferSceneResources;
    M2C_FIELD(arg0, M2C_UNK **, 0x44A4) = &target_021e0b78;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e0b08;
    FreeSceneBuffers(arg0);
    DestructTextPanel(((void *)arg0) + 0x4178);
    DestroySoundHandle(((void *)arg0) + 0x415C);
    DestroyMemberAt20(((void *)arg0) + 0x40C0);
    DestroyArray(((void *)arg0) + 0x3F2C, 1, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3E54);
    DestroyArray(((void *)arg0) + 0x3B74, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3A9C);
    DestroyArray(((void *)arg0) + 0x37BC, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x36E4);
    DestroyArray(((void *)arg0) + 0x2714, 0xB, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x263C);
    DestroySoundHandle(((void *)arg0) + 0x2634);
    DestroySoundHandle(((void *)arg0) + 0x262C);
    DestructImageBufferC(((void *)arg0) + 0x2618);
    DestructImageBufferC(((void *)arg0) + 0x2604);
    DestroyArray(((void *)arg0) + 0x25A0, 5, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x24D8, 5, 0x28, DestructImageBuffer);
    DestructSceneControlBaseMembers(arg0, &target_021e0690);
    OperatorDelete_02002878(arg0);
    return arg0;
}

