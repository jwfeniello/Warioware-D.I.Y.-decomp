/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructOverlay14Scene ov014_021de804_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructOverlay14SceneDeleting ov014_021dea80_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyArray target_020b6020
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define DestructImageBufferC target_02008c44
#define DestructImageBuffer target_01ff81fc
#define DestructMenuWidget target_0203aa6c
#define DestroySceneObject target_02045da8
#define DestructTextPanel target_02046c20
#define SetEditorPanelInputDisabled target_021e31d0
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructWidget_020129c0 target_020129c0
#define DestructWidgetBase_02012a18 target_02012a18
#define DestructWidget_0203a420 target_0203a420
#define DestructSceneControlBaseMembers target_0203553c
#define ReleaseSceneResources_021dfc24 target_021dfc24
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
M2C_UNK ** DestroySceneObject(M2C_UNK **);
M2C_UNK ** DestructTextPanel(M2C_UNK **);
extern M2C_UNK target_021e2dc4;
extern M2C_UNK target_021e3170;
extern M2C_UNK SetEditorPanelInputDisabled;
extern M2C_UNK target_021e3240;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
s32 DestructWidget_020129c0(void *);
s32 DestructWidgetBase_02012a18(void *);
s32 DestructWidget_0203a420(void *);
void * DestructImageBuffer(void *);
void * DestructImageBufferC(void *);
void * DestructSceneControlBaseMembers(void *, void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, s32, s32, void *);
void ReleaseSceneResources_021dfc24(void *);

void * DestructOverlay14Scene(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e3170;
    M2C_FIELD(arg0, M2C_UNK **, 0x1296C) = &target_021e3240;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &SetEditorPanelInputDisabled;
    ReleaseSceneResources_021dfc24(arg0);
    DestructMenuWidget(((void *)arg0) + 0x7318);
    DestructTextPanel(((void *)arg0) + 0x7000);
    DestroySceneObject(((void *)arg0) + 0x6C10);
    DestructWidget_02012898(((void *)arg0) + 0x6AA0);
    DestroySoundHandle(((void *)arg0) + 0x6A84);
    DestroyMemberAt20(((void *)arg0) + 0x69E8);
    DestructWidget_0203a420(((void *)arg0) + 0x6834);
    DestroyArray(((void *)arg0) + 0x66C4, 1, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x65EC);
    DestroyArray(((void *)arg0) + 0x602C, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x5F54);
    DestroyArray(((void *)arg0) + 0x4F84, 0xB, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x4EAC);
    DestroyArray(((void *)arg0) + 0x4BCC, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x4AF4);
    DestroyArray(((void *)arg0) + 0x3E04, 9, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3D2C);
    DestroyArray(((void *)arg0) + 0x3A4C, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3974);
    DestroyArray(((void *)arg0) + 0x3524, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x344C);
    DestroyArray(((void *)arg0) + 0x316C, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3094);
    DestroyArray(((void *)arg0) + 0x2AD4, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x29FC);
    DestroyArray(((void *)arg0) + 0x2714, 2, 0x174, DestructWidget_020129c0);
    DestructWidgetBase_02012a18(((void *)arg0) + 0x262C);
    DestructImageBufferC(((void *)arg0) + 0x2618);
    DestructImageBufferC(((void *)arg0) + 0x2604);
    DestroyArray(((void *)arg0) + 0x25DC, 2, 0x14, DestructImageBufferC);
    DestructImageBufferC(((void *)arg0) + 0x25C8);
    DestroyArray(((void *)arg0) + 0x2528, 4, 0x28, DestructImageBuffer);
    DestructImageBuffer(((void *)arg0) + 0x2500);
    DestructImageBuffer(((void *)arg0) + 0x24D8);
    DestructSceneControlBaseMembers(arg0, &target_021e2dc4);
    return arg0;
}

void * DestructOverlay14SceneDeleting(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e3170;
    M2C_FIELD(arg0, M2C_UNK **, 0x1296C) = &target_021e3240;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &SetEditorPanelInputDisabled;
    ReleaseSceneResources_021dfc24(arg0);
    DestructMenuWidget(((void *)arg0) + 0x7318);
    DestructTextPanel(((void *)arg0) + 0x7000);
    DestroySceneObject(((void *)arg0) + 0x6C10);
    DestructWidget_02012898(((void *)arg0) + 0x6AA0);
    DestroySoundHandle(((void *)arg0) + 0x6A84);
    DestroyMemberAt20(((void *)arg0) + 0x69E8);
    DestructWidget_0203a420(((void *)arg0) + 0x6834);
    DestroyArray(((void *)arg0) + 0x66C4, 1, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x65EC);
    DestroyArray(((void *)arg0) + 0x602C, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x5F54);
    DestroyArray(((void *)arg0) + 0x4F84, 0xB, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x4EAC);
    DestroyArray(((void *)arg0) + 0x4BCC, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x4AF4);
    DestroyArray(((void *)arg0) + 0x3E04, 9, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3D2C);
    DestroyArray(((void *)arg0) + 0x3A4C, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3974);
    DestroyArray(((void *)arg0) + 0x3524, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x344C);
    DestroyArray(((void *)arg0) + 0x316C, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3094);
    DestroyArray(((void *)arg0) + 0x2AD4, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x29FC);
    DestroyArray(((void *)arg0) + 0x2714, 2, 0x174, DestructWidget_020129c0);
    DestructWidgetBase_02012a18(((void *)arg0) + 0x262C);
    DestructImageBufferC(((void *)arg0) + 0x2618);
    DestructImageBufferC(((void *)arg0) + 0x2604);
    DestroyArray(((void *)arg0) + 0x25DC, 2, 0x14, DestructImageBufferC);
    DestructImageBufferC(((void *)arg0) + 0x25C8);
    DestroyArray(((void *)arg0) + 0x2528, 4, 0x28, DestructImageBuffer);
    DestructImageBuffer(((void *)arg0) + 0x2500);
    DestructImageBuffer(((void *)arg0) + 0x24D8);
    DestructSceneControlBaseMembers(arg0, &target_021e2dc4);
    OperatorDelete_02002878(arg0);
    return arg0;
}

