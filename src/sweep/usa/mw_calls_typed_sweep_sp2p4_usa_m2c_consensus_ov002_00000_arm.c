/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMenuScene ov002_021dee74_usa_m2c_consensus_sweep_sp2p4_byte
#define DeletingDestructMenuScene ov002_021df304_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyArray target_020b6020
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define DestroySoundHandle target_02005b70
#define DestructImageBuffer target_01ff81fc
#define DestructImageBufferC target_02008c44
#define DestroyMemberAt20 target_0200cd04
#define ConstructResource target_0200794c
#define DestructMenuWidget target_0203aa6c
#define DestructTextKeyboardScene target_0203d70c
#define DestructResourceWidgetBase target_0204094c
#define DestroySceneObject target_02045da8
#define DestructTextPanel target_02046c20
#define DestructWidget_0203a420 target_0203a420
#define DestructSceneControlBaseMembers target_0203553c
#define DestructEditorPanel target_021dee4c
#define ReleaseSceneResources_021e1964 target_021e1964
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
M2C_UNK ** ConstructResource(M2C_UNK **);
M2C_UNK ** DestructWidgetList_02012908(M2C_UNK **);
M2C_UNK ** DestructMenuWidget(M2C_UNK **);
M2C_UNK ** DestructTextKeyboardScene(M2C_UNK **);
M2C_UNK ** DestructResourceWidgetBase(M2C_UNK **);
M2C_UNK ** DestroySceneObject(M2C_UNK **);
M2C_UNK ** DestructTextPanel(M2C_UNK **);
extern M2C_UNK target_021efd8c;
extern M2C_UNK target_021f0420;
extern M2C_UNK target_021f0480;
extern M2C_UNK target_021f04f0;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
s32 DestructWidget_0203a420(void *);
void * DestructImageBuffer(void *);
void * DestructImageBufferC(void *);
void * DestructSceneControlBaseMembers(void *, void *);
void * DestructEditorPanel(void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, s32, s32, void *);
void ReleaseSceneResources_021e1964(void *);

void * DestructMenuScene(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021f0420;
    M2C_FIELD(arg0, M2C_UNK **, 0x2EA64) = &target_021f04f0;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021f0480;
    ReleaseSceneResources_021e1964(arg0);
    DestroySoundHandle(((void *)arg0) + 0x2EA5C);
    DestroyArray(((void *)arg0) + 0x2EA3C, 4, 8, DestroySoundHandle);
    DestructMenuWidget(((void *)arg0) + 0x225E4);
    DestructTextPanel(((void *)arg0) + 0x222D8);
    DestructWidget_02012898(((void *)arg0) + 0x22168);
    DestroySoundHandle(((void *)arg0) + 0x2214C);
    DestroyMemberAt20(((void *)arg0) + 0x220B0);
    DestroySceneObject(((void *)arg0) + 0x21C9C);
    DestructWidget_0203a420(((void *)arg0) + 0x21B0C);
    DestructTextKeyboardScene(((void *)arg0) + 0x18128);
    DestroySoundHandle(((void *)arg0) + 0x18120);
    DestroyMemberAt20(((void *)arg0) + 0x18084);
    DestroySoundHandle(((void *)arg0) + 0x18058);
    DestroyMemberAt20(((void *)arg0) + 0x17FBC);
    DestroyArray(((void *)arg0) + 0x17CB8, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x17BE0);
    DestroyArray(((void *)arg0) + 0x17900, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x17828);
    DestroyArray(((void *)arg0) + 0x173D8, 3, 0x170, DestructWidget_02012898);
    DestructEditorPanel(((void *)arg0) + 0x170E8);
    DestroyArray(((void *)arg0) + 0x16288, 0xA, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x161B0);
    DestroyArray(((void *)arg0) + 0x12B10, 0x26, 0x170, DestructWidget_02012898);
    DestructResourceWidgetBase(((void *)arg0) + 0x12854);
    DestroyArray(((void *)arg0) + 0x11154, 0x10, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1107C);
    DestroyArray(((void *)arg0) + 0x10ABC, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x109E4);
    DestroyArray(((void *)arg0) + 0x10704, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1062C);
    DestroyArray(((void *)arg0) + 0x1034C, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x10274);
    DestroyArray(((void *)arg0) + 0xFF94, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xFEBC);
    DestroyArray(((void *)arg0) + 0xF61C, 6, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xF544);
    DestroyArray(((void *)arg0) + 0xD5A4, 0x16, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0xB044, 0x1A, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xAF6C);
    DestroyArray(((void *)arg0) + 0x913C, 0x15, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x9064);
    DestroyArray(((void *)arg0) + 0x6C74, 0x19, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x6B9C);
    DestroyArray(((void *)arg0) + 0x6A2C, 1, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x6954);
    DestroyArray(((void *)arg0) + 0x6504, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x642C);
    DestroyArray(((void *)arg0) + 0x4D2C, 0x10, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x4C54);
    DestroyArray(((void *)arg0) + 0x3F64, 9, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3E8C);
    DestroySoundHandle(((void *)arg0) + 0x3E84);
    DestroyMemberAt20(((void *)arg0) + 0x3DE8);
    DestroyArray(((void *)arg0) + 0x2834, 0xF, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x275C);
    ConstructResource(((void *)arg0) + 0x2750);
    DestructImageBufferC(((void *)arg0) + 0x273C);
    DestructImageBufferC(((void *)arg0) + 0x2728);
    DestructImageBufferC(((void *)arg0) + 0x2714);
    DestructImageBufferC(((void *)arg0) + 0x2700);
    DestroyArray(((void *)arg0) + 0x26B0, 4, 0x14, DestructImageBufferC);
    DestructImageBuffer(((void *)arg0) + 0x2688);
    DestructImageBuffer(((void *)arg0) + 0x2660);
    DestructImageBuffer(((void *)arg0) + 0x2638);
    DestroyArray(((void *)arg0) + 0x2598, 4, 0x28, DestructImageBuffer);
    DestroyArray(((void *)arg0) + 0x24F8, 4, 0x28, DestructImageBuffer);
    DestructSceneControlBaseMembers(arg0, &target_021efd8c);
    return arg0;
}

void * DeletingDestructMenuScene(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021f0420;
    M2C_FIELD(arg0, M2C_UNK **, 0x2EA64) = &target_021f04f0;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021f0480;
    ReleaseSceneResources_021e1964(arg0);
    DestroySoundHandle(((void *)arg0) + 0x2EA5C);
    DestroyArray(((void *)arg0) + 0x2EA3C, 4, 8, DestroySoundHandle);
    DestructMenuWidget(((void *)arg0) + 0x225E4);
    DestructTextPanel(((void *)arg0) + 0x222D8);
    DestructWidget_02012898(((void *)arg0) + 0x22168);
    DestroySoundHandle(((void *)arg0) + 0x2214C);
    DestroyMemberAt20(((void *)arg0) + 0x220B0);
    DestroySceneObject(((void *)arg0) + 0x21C9C);
    DestructWidget_0203a420(((void *)arg0) + 0x21B0C);
    DestructTextKeyboardScene(((void *)arg0) + 0x18128);
    DestroySoundHandle(((void *)arg0) + 0x18120);
    DestroyMemberAt20(((void *)arg0) + 0x18084);
    DestroySoundHandle(((void *)arg0) + 0x18058);
    DestroyMemberAt20(((void *)arg0) + 0x17FBC);
    DestroyArray(((void *)arg0) + 0x17CB8, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x17BE0);
    DestroyArray(((void *)arg0) + 0x17900, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x17828);
    DestroyArray(((void *)arg0) + 0x173D8, 3, 0x170, DestructWidget_02012898);
    DestructEditorPanel(((void *)arg0) + 0x170E8);
    DestroyArray(((void *)arg0) + 0x16288, 0xA, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x161B0);
    DestroyArray(((void *)arg0) + 0x12B10, 0x26, 0x170, DestructWidget_02012898);
    DestructResourceWidgetBase(((void *)arg0) + 0x12854);
    DestroyArray(((void *)arg0) + 0x11154, 0x10, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1107C);
    DestroyArray(((void *)arg0) + 0x10ABC, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x109E4);
    DestroyArray(((void *)arg0) + 0x10704, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1062C);
    DestroyArray(((void *)arg0) + 0x1034C, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x10274);
    DestroyArray(((void *)arg0) + 0xFF94, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xFEBC);
    DestroyArray(((void *)arg0) + 0xF61C, 6, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xF544);
    DestroyArray(((void *)arg0) + 0xD5A4, 0x16, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0xB044, 0x1A, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xAF6C);
    DestroyArray(((void *)arg0) + 0x913C, 0x15, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x9064);
    DestroyArray(((void *)arg0) + 0x6C74, 0x19, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x6B9C);
    DestroyArray(((void *)arg0) + 0x6A2C, 1, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x6954);
    DestroyArray(((void *)arg0) + 0x6504, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x642C);
    DestroyArray(((void *)arg0) + 0x4D2C, 0x10, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x4C54);
    DestroyArray(((void *)arg0) + 0x3F64, 9, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3E8C);
    DestroySoundHandle(((void *)arg0) + 0x3E84);
    DestroyMemberAt20(((void *)arg0) + 0x3DE8);
    DestroyArray(((void *)arg0) + 0x2834, 0xF, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x275C);
    ConstructResource(((void *)arg0) + 0x2750);
    DestructImageBufferC(((void *)arg0) + 0x273C);
    DestructImageBufferC(((void *)arg0) + 0x2728);
    DestructImageBufferC(((void *)arg0) + 0x2714);
    DestructImageBufferC(((void *)arg0) + 0x2700);
    DestroyArray(((void *)arg0) + 0x26B0, 4, 0x14, DestructImageBufferC);
    DestructImageBuffer(((void *)arg0) + 0x2688);
    DestructImageBuffer(((void *)arg0) + 0x2660);
    DestructImageBuffer(((void *)arg0) + 0x2638);
    DestroyArray(((void *)arg0) + 0x2598, 4, 0x28, DestructImageBuffer);
    DestroyArray(((void *)arg0) + 0x24F8, 4, 0x28, DestructImageBuffer);
    DestructSceneControlBaseMembers(arg0, &target_021efd8c);
    OperatorDelete_02002878(arg0);
    return arg0;
}

