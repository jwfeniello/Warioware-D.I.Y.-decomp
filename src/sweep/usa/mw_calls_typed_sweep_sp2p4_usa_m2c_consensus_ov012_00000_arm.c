/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructCreationModeScene ov012_021deca4_usa_m2c_consensus_sweep_sp2p4_byte
#define DeletingDestructCreationModeScene ov012_021df2ac_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyArray target_020b6020
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define DestructImageBuffer target_01ff81fc
#define DestructImageBufferC target_02008c44
#define DestroySoundHandle target_02005b70
#define DestructMenuWidget target_0203aa6c
#define DestroySceneObject target_02045da8
#define DestructTextPanel target_02046c20
#define DestroyMemberAt20 target_0200cd04
#define DestructWidget_020129c0 target_020129c0
#define DestructWidgetBase_02012a18 target_02012a18
#define DestructWidget_0203a420 target_0203a420
#define DestructSceneControlBaseMembers target_0203553c
#define ReleaseSceneResources_021e18f4 target_021e18f4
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
extern M2C_UNK target_021ed184;
extern M2C_UNK target_021ed6e0;
extern M2C_UNK target_021ed740;
extern M2C_UNK target_021ed7b0;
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
void ReleaseSceneResources_021e18f4(void *);

void * DestructCreationModeScene(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021ed6e0;
    M2C_FIELD(arg0, M2C_UNK **, 0x29EAC) = &target_021ed7b0;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021ed740;
    ReleaseSceneResources_021e18f4(arg0);
    DestructMenuWidget(((void *)arg0) + 0x1E854);
    DestructTextPanel(((void *)arg0) + 0x1E4F0);
    DestroySoundHandle(((void *)arg0) + 0x1E4D4);
    DestroyMemberAt20(((void *)arg0) + 0x1E438);
    DestroySceneObject(((void *)arg0) + 0x1E024);
    DestructWidget_02012898(((void *)arg0) + 0x1DEB4);
    DestructWidget_0203a420(((void *)arg0) + 0x1DD24);
    DestructWidget_02012898(((void *)arg0) + 0x1DBB4);
    DestroyArray(((void *)arg0) + 0x1A964, 0x23, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1A88C);
    DestroyArray(((void *)arg0) + 0x18D3C, 0x13, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x18C64);
    DestroyArray(((void *)arg0) + 0x183C4, 6, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x182EC);
    DestroyArray(((void *)arg0) + 0x17E9C, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x17DC4);
    DestroyArray(((void *)arg0) + 0x17974, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1789C);
    DestroyArray(((void *)arg0) + 0x16BAC, 9, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x16AD4);
    DestroyArray(((void *)arg0) + 0x15DE4, 9, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x15D0C);
    DestroyArray(((void *)arg0) + 0x1152C, 0x32, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x11454);
    DestroyArray(((void *)arg0) + 0x10BB4, 6, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x10ADC);
    DestructWidgetList_02012908(((void *)arg0) + 0x10A04);
    DestroyArray(((void *)arg0) + 0xF304, 0x10, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0xED44, 4, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0xE784, 4, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0xE1C4, 4, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0xDE64, 4, 0xD8, DestructWidgetList_02012908);
    DestructWidgetList_02012908(((void *)arg0) + 0xDD8C);
    DestroyArray(((void *)arg0) + 0xD7CC, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xD6F4);
    DestroyArray(((void *)arg0) + 0xD134, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xD05C);
    DestroyArray(((void *)arg0) + 0xCD7C, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xCCA4);
    DestroyArray(((void *)arg0) + 0x9A54, 0x23, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x997C);
    DestructWidgetList_02012908(((void *)arg0) + 0x98A4);
    DestroyArray(((void *)arg0) + 0x9734, 1, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x965C);
    DestroyArray(((void *)arg0) + 0x909C, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x8FC4);
    DestroyArray(((void *)arg0) + 0x64A4, 0x1E, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x63CC);
    DestroyArray(((void *)arg0) + 0x487C, 0x13, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x47A4);
    DestroyArray(((void *)arg0) + 0x44C4, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x43EC);
    DestroyArray(((void *)arg0) + 0x3E2C, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3D54);
    DestroyArray(((void *)arg0) + 0x3A74, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x399C);
    DestroyArray(((void *)arg0) + 0x36BC, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x35E4);
    DestroyArray(((void *)arg0) + 0x3024, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2F4C);
    DestroyArray(((void *)arg0) + 0x297C, 4, 0x174, DestructWidget_020129c0);
    DestructWidgetBase_02012a18(((void *)arg0) + 0x2894);
    DestroySoundHandle(((void *)arg0) + 0x288C);
    DestroyArray(((void *)arg0) + 0x286C, 4, 8, DestroySoundHandle);
    DestroySoundHandle(((void *)arg0) + 0x2864);
    DestroySoundHandle(((void *)arg0) + 0x285C);
    DestroyArray(((void *)arg0) + 0x2834, 2, 0x14, DestructImageBufferC);
    DestructImageBufferC(((void *)arg0) + 0x2820);
    DestructImageBufferC(((void *)arg0) + 0x280C);
    DestructImageBufferC(((void *)arg0) + 0x27F8);
    DestructImageBufferC(((void *)arg0) + 0x27E4);
    DestructImageBufferC(((void *)arg0) + 0x27D0);
    DestroyArray(((void *)arg0) + 0x2780, 4, 0x14, DestructImageBufferC);
    DestructImageBufferC(((void *)arg0) + 0x276C);
    DestructImageBufferC(((void *)arg0) + 0x2758);
    DestructImageBufferC(((void *)arg0) + 0x2744);
    DestructImageBufferC(((void *)arg0) + 0x2730);
    DestructImageBuffer(((void *)arg0) + 0x2708);
    DestructImageBuffer(((void *)arg0) + 0x26E0);
    DestructImageBuffer(((void *)arg0) + 0x26B8);
    DestructImageBuffer(((void *)arg0) + 0x2690);
    DestructImageBuffer(((void *)arg0) + 0x2668);
    DestructImageBuffer(((void *)arg0) + 0x2640);
    DestructImageBuffer(((void *)arg0) + 0x2618);
    DestructImageBuffer(((void *)arg0) + 0x25F0);
    DestructImageBuffer(((void *)arg0) + 0x25C8);
    DestructImageBuffer(((void *)arg0) + 0x25A0);
    DestructImageBuffer(((void *)arg0) + 0x2578);
    DestroyArray(((void *)arg0) + 0x24D8, 4, 0x28, DestructImageBuffer);
    DestructSceneControlBaseMembers(arg0, &target_021ed184);
    return arg0;
}

void * DeletingDestructCreationModeScene(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021ed6e0;
    M2C_FIELD(arg0, M2C_UNK **, 0x29EAC) = &target_021ed7b0;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021ed740;
    ReleaseSceneResources_021e18f4(arg0);
    DestructMenuWidget(((void *)arg0) + 0x1E854);
    DestructTextPanel(((void *)arg0) + 0x1E4F0);
    DestroySoundHandle(((void *)arg0) + 0x1E4D4);
    DestroyMemberAt20(((void *)arg0) + 0x1E438);
    DestroySceneObject(((void *)arg0) + 0x1E024);
    DestructWidget_02012898(((void *)arg0) + 0x1DEB4);
    DestructWidget_0203a420(((void *)arg0) + 0x1DD24);
    DestructWidget_02012898(((void *)arg0) + 0x1DBB4);
    DestroyArray(((void *)arg0) + 0x1A964, 0x23, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1A88C);
    DestroyArray(((void *)arg0) + 0x18D3C, 0x13, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x18C64);
    DestroyArray(((void *)arg0) + 0x183C4, 6, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x182EC);
    DestroyArray(((void *)arg0) + 0x17E9C, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x17DC4);
    DestroyArray(((void *)arg0) + 0x17974, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1789C);
    DestroyArray(((void *)arg0) + 0x16BAC, 9, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x16AD4);
    DestroyArray(((void *)arg0) + 0x15DE4, 9, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x15D0C);
    DestroyArray(((void *)arg0) + 0x1152C, 0x32, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x11454);
    DestroyArray(((void *)arg0) + 0x10BB4, 6, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x10ADC);
    DestructWidgetList_02012908(((void *)arg0) + 0x10A04);
    DestroyArray(((void *)arg0) + 0xF304, 0x10, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0xED44, 4, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0xE784, 4, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0xE1C4, 4, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0xDE64, 4, 0xD8, DestructWidgetList_02012908);
    DestructWidgetList_02012908(((void *)arg0) + 0xDD8C);
    DestroyArray(((void *)arg0) + 0xD7CC, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xD6F4);
    DestroyArray(((void *)arg0) + 0xD134, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xD05C);
    DestroyArray(((void *)arg0) + 0xCD7C, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xCCA4);
    DestroyArray(((void *)arg0) + 0x9A54, 0x23, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x997C);
    DestructWidgetList_02012908(((void *)arg0) + 0x98A4);
    DestroyArray(((void *)arg0) + 0x9734, 1, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x965C);
    DestroyArray(((void *)arg0) + 0x909C, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x8FC4);
    DestroyArray(((void *)arg0) + 0x64A4, 0x1E, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x63CC);
    DestroyArray(((void *)arg0) + 0x487C, 0x13, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x47A4);
    DestroyArray(((void *)arg0) + 0x44C4, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x43EC);
    DestroyArray(((void *)arg0) + 0x3E2C, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3D54);
    DestroyArray(((void *)arg0) + 0x3A74, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x399C);
    DestroyArray(((void *)arg0) + 0x36BC, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x35E4);
    DestroyArray(((void *)arg0) + 0x3024, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2F4C);
    DestroyArray(((void *)arg0) + 0x297C, 4, 0x174, DestructWidget_020129c0);
    DestructWidgetBase_02012a18(((void *)arg0) + 0x2894);
    DestroySoundHandle(((void *)arg0) + 0x288C);
    DestroyArray(((void *)arg0) + 0x286C, 4, 8, DestroySoundHandle);
    DestroySoundHandle(((void *)arg0) + 0x2864);
    DestroySoundHandle(((void *)arg0) + 0x285C);
    DestroyArray(((void *)arg0) + 0x2834, 2, 0x14, DestructImageBufferC);
    DestructImageBufferC(((void *)arg0) + 0x2820);
    DestructImageBufferC(((void *)arg0) + 0x280C);
    DestructImageBufferC(((void *)arg0) + 0x27F8);
    DestructImageBufferC(((void *)arg0) + 0x27E4);
    DestructImageBufferC(((void *)arg0) + 0x27D0);
    DestroyArray(((void *)arg0) + 0x2780, 4, 0x14, DestructImageBufferC);
    DestructImageBufferC(((void *)arg0) + 0x276C);
    DestructImageBufferC(((void *)arg0) + 0x2758);
    DestructImageBufferC(((void *)arg0) + 0x2744);
    DestructImageBufferC(((void *)arg0) + 0x2730);
    DestructImageBuffer(((void *)arg0) + 0x2708);
    DestructImageBuffer(((void *)arg0) + 0x26E0);
    DestructImageBuffer(((void *)arg0) + 0x26B8);
    DestructImageBuffer(((void *)arg0) + 0x2690);
    DestructImageBuffer(((void *)arg0) + 0x2668);
    DestructImageBuffer(((void *)arg0) + 0x2640);
    DestructImageBuffer(((void *)arg0) + 0x2618);
    DestructImageBuffer(((void *)arg0) + 0x25F0);
    DestructImageBuffer(((void *)arg0) + 0x25C8);
    DestructImageBuffer(((void *)arg0) + 0x25A0);
    DestructImageBuffer(((void *)arg0) + 0x2578);
    DestroyArray(((void *)arg0) + 0x24D8, 4, 0x28, DestructImageBuffer);
    DestructSceneControlBaseMembers(arg0, &target_021ed184);
    OperatorDelete_02002878(arg0);
    return arg0;
}

