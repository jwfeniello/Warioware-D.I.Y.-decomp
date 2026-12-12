/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructRecordScene ov008_021de7b8_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructRecordSceneDeleting ov008_021dea04_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyArray target_020b6020
#define DestructWidgetList_02012908 target_02012908
#define DestructWidget_02012898 target_02012898
#define DestructImageBufferC target_02008c44
#define DestroySoundHandle target_02005b70
#define DestructImageBuffer target_01ff81fc
#define DestructMenuWidget target_0203aa6c
#define DestroyMemberAt20 target_0200cd04
#define DestructWidget_0203a420 target_0203a420
#define DestructSceneControlBaseMembers target_0203553c
#define ReleaseSceneResources_021dfc30 target_021dfc30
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
M2C_UNK ** DestructMenuWidget(M2C_UNK **);
extern M2C_UNK target_021e5710;
extern M2C_UNK target_021e5978;
extern M2C_UNK target_021e59d8;
extern M2C_UNK target_021e5a48;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
s32 DestructWidget_0203a420(void *);
void * DestructImageBuffer(void *);
void * DestructImageBufferC(void *);
void * DestructSceneControlBaseMembers(void *, void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, s32, s32, void *);
void ReleaseSceneResources_021dfc30(void *);

void * DestructRecordScene(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e5978;
    M2C_FIELD(arg0, M2C_UNK **, 0x3B19C) = &target_021e5a48;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e59d8;
    ReleaseSceneResources_021dfc30(arg0);
    DestructMenuWidget(((void *)arg0) + 0x2FB50);
    DestroySoundHandle(((void *)arg0) + 0x2FB04);
    DestroyMemberAt20(((void *)arg0) + 0x2FA68);
    DestructWidget_0203a420(((void *)arg0) + 0x2F8B4);
    DestructWidgetList_02012908(((void *)arg0) + 0x2F7DC);
    DestroyArray(((void *)arg0) + 0x2EC5C, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2EB84);
    DestroyArray(((void *)arg0) + 0x2A684, 0x30, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2A5AC);
    DestroyArray(((void *)arg0) + 0x274CC, 0x22, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x273F4);
    DestroyArray(((void *)arg0) + 0x25A14, 0x12, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2593C);
    DestroyArray(((void *)arg0) + 0x2537C, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x252A4);
    DestroyArray(((void *)arg0) + 0x24B74, 5, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x24A9C);
    DestroyArray(((void *)arg0) + 0x237EC, 0xD, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x23714);
    DestroyArray(((void *)arg0) + 0x22744, 0xB, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2266C);
    DestroySoundHandle(((void *)arg0) + 0x22664);
    DestroySoundHandle(((void *)arg0) + 0x2265C);
    DestroySoundHandle(((void *)arg0) + 0x22654);
    DestructImageBufferC(((void *)arg0) + 0x22640);
    DestructImageBufferC(((void *)arg0) + 0x2262C);
    DestructImageBufferC(((void *)arg0) + 0x22618);
    DestructImageBufferC(((void *)arg0) + 0x22604);
    DestructImageBufferC(((void *)arg0) + 0x225F0);
    DestroyArray(((void *)arg0) + 0x22550, 4, 0x28, DestructImageBuffer);
    DestructImageBuffer(((void *)arg0) + 0x22528);
    DestroyArray(((void *)arg0) + 0x224D8, 2, 0x28, DestructImageBuffer);
    DestructSceneControlBaseMembers(arg0, &target_021e5710);
    return arg0;
}

void * DestructRecordSceneDeleting(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e5978;
    M2C_FIELD(arg0, M2C_UNK **, 0x3B19C) = &target_021e5a48;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e59d8;
    ReleaseSceneResources_021dfc30(arg0);
    DestructMenuWidget(((void *)arg0) + 0x2FB50);
    DestroySoundHandle(((void *)arg0) + 0x2FB04);
    DestroyMemberAt20(((void *)arg0) + 0x2FA68);
    DestructWidget_0203a420(((void *)arg0) + 0x2F8B4);
    DestructWidgetList_02012908(((void *)arg0) + 0x2F7DC);
    DestroyArray(((void *)arg0) + 0x2EC5C, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2EB84);
    DestroyArray(((void *)arg0) + 0x2A684, 0x30, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2A5AC);
    DestroyArray(((void *)arg0) + 0x274CC, 0x22, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x273F4);
    DestroyArray(((void *)arg0) + 0x25A14, 0x12, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2593C);
    DestroyArray(((void *)arg0) + 0x2537C, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x252A4);
    DestroyArray(((void *)arg0) + 0x24B74, 5, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x24A9C);
    DestroyArray(((void *)arg0) + 0x237EC, 0xD, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x23714);
    DestroyArray(((void *)arg0) + 0x22744, 0xB, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2266C);
    DestroySoundHandle(((void *)arg0) + 0x22664);
    DestroySoundHandle(((void *)arg0) + 0x2265C);
    DestroySoundHandle(((void *)arg0) + 0x22654);
    DestructImageBufferC(((void *)arg0) + 0x22640);
    DestructImageBufferC(((void *)arg0) + 0x2262C);
    DestructImageBufferC(((void *)arg0) + 0x22618);
    DestructImageBufferC(((void *)arg0) + 0x22604);
    DestructImageBufferC(((void *)arg0) + 0x225F0);
    DestroyArray(((void *)arg0) + 0x22550, 4, 0x28, DestructImageBuffer);
    DestructImageBuffer(((void *)arg0) + 0x22528);
    DestroyArray(((void *)arg0) + 0x224D8, 2, 0x28, DestructImageBuffer);
    DestructSceneControlBaseMembers(arg0, &target_021e5710);
    OperatorDelete_02002878(arg0);
    return arg0;
}

