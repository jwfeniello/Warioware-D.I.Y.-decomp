/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMicrogameRuntimeScene ov020_021de8c8_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructMicrogameRuntimeSceneDeleting ov020_021debd8_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructControlWithVirtualCleanup target_02012838
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define ConstructResource target_0200794c
#define DestroyArray target_020b6020
#define DestroySoundHandle target_02005b70
#define DestructImageBuffer target_01ff81fc
#define DestructImageBufferC target_02008c44
#define DestructWidget_0203d6e4 target_0203d6e4
#define ConstructMicrogameRuntime target_01ff9ca0
#define DestroyMemberAt20 target_0200cd04
#define DestroyEditorSubResources target_02033344
#define DestructSceneControlBaseMembers target_0203553c
#define FreeSoundDataBuffers target_02005e68
#define ShutdownSceneThread target_021e08a8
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
M2C_UNK ** DestructControlWithVirtualCleanup(M2C_UNK **);
M2C_UNK ** DestructWidgetList_02012908(M2C_UNK **);
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021e78cc;
extern M2C_UNK target_021e7c5c;
extern M2C_UNK target_021e7cbc;
extern M2C_UNK target_021e7dbc;
s32 ConstructMicrogameRuntime(void **);
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
s32 DestructWidget_0203d6e4(void *);
void * DestructImageBuffer(void *);
void * DestructImageBufferC(void *);
void * DestroyEditorSubResources(void *);
void * DestructSceneControlBaseMembers(void *, void *);
void OperatorDelete_02002878(void *);
void FreeSoundDataBuffers(void *);
void DestroyArray(void *, s32, s32, void *);
void ShutdownSceneThread(void *);

void * DestructMicrogameRuntimeScene(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e7c5c;
    M2C_FIELD(arg0, M2C_UNK **, 0x422EC) = &target_021e7dbc;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e7cbc;
    ShutdownSceneThread(arg0);
    FreeSoundDataBuffers(&target_020ca010);
    DestroySoundHandle(((void *)arg0) + 0x411D0);
    DestroySoundHandle(((void *)arg0) + 0x411C8);
    DestroySoundHandle(((void *)arg0) + 0x411C0);
    DestroyEditorSubResources(((void *)arg0) + 0x3F824);
    ConstructMicrogameRuntime(((void *)arg0) + 0xD640);
    DestroySoundHandle(((void *)arg0) + 0xD624);
    DestroyMemberAt20(((void *)arg0) + 0xD588);
    DestructWidget_02012898(((void *)arg0) + 0xD3F4);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xD318);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xD23C);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xD160);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xD084);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xCFA8);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xCECC);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xCDF0);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xCD14);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xCC38);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xCB5C);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xCA80);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xC9A4);
    DestroyArray(((void *)arg0) + 0xBE04, 8, 0x174, DestructWidget_0203d6e4);
    DestroyArray(((void *)arg0) + 0x7844, 0x30, 0x174, DestructWidget_0203d6e4);
    DestructWidget_02012898(((void *)arg0) + 0x76D4);
    DestructWidget_02012898(((void *)arg0) + 0x7564);
    DestructWidget_02012898(((void *)arg0) + 0x73F4);
    DestructWidget_02012898(((void *)arg0) + 0x7284);
    DestructWidget_02012898(((void *)arg0) + 0x7114);
    DestructWidgetList_02012908(((void *)arg0) + 0x703C);
    DestroyArray(((void *)arg0) + 0x6D5C, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x6C84);
    DestructWidgetList_02012908(((void *)arg0) + 0x6BAC);
    DestroyArray(((void *)arg0) + 0x675C, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x6684);
    DestroyArray(((void *)arg0) + 0x2D04, 0x28, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2C2C);
    DestructWidget_02012898(((void *)arg0) + 0x2ABC);
    DestructWidget_02012898(((void *)arg0) + 0x294C);
    DestructWidget_02012898(((void *)arg0) + 0x27DC);
    DestructWidgetList_02012908(((void *)arg0) + 0x2704);
    DestructWidgetList_02012908(((void *)arg0) + 0x262C);
    DestructImageBufferC(((void *)arg0) + 0x2618);
    DestructImageBufferC(((void *)arg0) + 0x2604);
    DestructImageBufferC(((void *)arg0) + 0x25F0);
    ConstructResource(((void *)arg0) + 0x25E4);
    ConstructResource(((void *)arg0) + 0x25D8);
    ConstructResource(((void *)arg0) + 0x25CC);
    ConstructResource(((void *)arg0) + 0x25C0);
    ConstructResource(((void *)arg0) + 0x25B4);
    ConstructResource(((void *)arg0) + 0x25A8);
    DestructImageBuffer(((void *)arg0) + 0x2580);
    DestructImageBuffer(((void *)arg0) + 0x2558);
    DestructImageBuffer(((void *)arg0) + 0x2530);
    DestructImageBuffer(((void *)arg0) + 0x2508);
    DestructSceneControlBaseMembers(arg0, &target_021e78cc);
    return arg0;
}

void * DestructMicrogameRuntimeSceneDeleting(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e7c5c;
    M2C_FIELD(arg0, M2C_UNK **, 0x422EC) = &target_021e7dbc;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e7cbc;
    ShutdownSceneThread(arg0);
    FreeSoundDataBuffers(&target_020ca010);
    DestroySoundHandle(((void *)arg0) + 0x411D0);
    DestroySoundHandle(((void *)arg0) + 0x411C8);
    DestroySoundHandle(((void *)arg0) + 0x411C0);
    DestroyEditorSubResources(((void *)arg0) + 0x3F824);
    ConstructMicrogameRuntime(((void *)arg0) + 0xD640);
    DestroySoundHandle(((void *)arg0) + 0xD624);
    DestroyMemberAt20(((void *)arg0) + 0xD588);
    DestructWidget_02012898(((void *)arg0) + 0xD3F4);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xD318);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xD23C);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xD160);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xD084);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xCFA8);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xCECC);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xCDF0);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xCD14);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xCC38);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xCB5C);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xCA80);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0xC9A4);
    DestroyArray(((void *)arg0) + 0xBE04, 8, 0x174, DestructWidget_0203d6e4);
    DestroyArray(((void *)arg0) + 0x7844, 0x30, 0x174, DestructWidget_0203d6e4);
    DestructWidget_02012898(((void *)arg0) + 0x76D4);
    DestructWidget_02012898(((void *)arg0) + 0x7564);
    DestructWidget_02012898(((void *)arg0) + 0x73F4);
    DestructWidget_02012898(((void *)arg0) + 0x7284);
    DestructWidget_02012898(((void *)arg0) + 0x7114);
    DestructWidgetList_02012908(((void *)arg0) + 0x703C);
    DestroyArray(((void *)arg0) + 0x6D5C, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x6C84);
    DestructWidgetList_02012908(((void *)arg0) + 0x6BAC);
    DestroyArray(((void *)arg0) + 0x675C, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x6684);
    DestroyArray(((void *)arg0) + 0x2D04, 0x28, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2C2C);
    DestructWidget_02012898(((void *)arg0) + 0x2ABC);
    DestructWidget_02012898(((void *)arg0) + 0x294C);
    DestructWidget_02012898(((void *)arg0) + 0x27DC);
    DestructWidgetList_02012908(((void *)arg0) + 0x2704);
    DestructWidgetList_02012908(((void *)arg0) + 0x262C);
    DestructImageBufferC(((void *)arg0) + 0x2618);
    DestructImageBufferC(((void *)arg0) + 0x2604);
    DestructImageBufferC(((void *)arg0) + 0x25F0);
    ConstructResource(((void *)arg0) + 0x25E4);
    ConstructResource(((void *)arg0) + 0x25D8);
    ConstructResource(((void *)arg0) + 0x25CC);
    ConstructResource(((void *)arg0) + 0x25C0);
    ConstructResource(((void *)arg0) + 0x25B4);
    ConstructResource(((void *)arg0) + 0x25A8);
    DestructImageBuffer(((void *)arg0) + 0x2580);
    DestructImageBuffer(((void *)arg0) + 0x2558);
    DestructImageBuffer(((void *)arg0) + 0x2530);
    DestructImageBuffer(((void *)arg0) + 0x2508);
    DestructSceneControlBaseMembers(arg0, &target_021e78cc);
    OperatorDelete_02002878(arg0);
    return arg0;
}

