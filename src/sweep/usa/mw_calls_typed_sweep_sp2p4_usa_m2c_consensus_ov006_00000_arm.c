/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SceneDestructor_021de6f4 ov006_021de6f4_usa_m2c_consensus_sweep_sp2p4_byte
#define DeletingSceneDestructor_021de8b0 ov006_021de8b0_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructWidgetList_02012908 target_02012908
#define DestructWidget_02012898 target_02012898
#define DestroyArray target_020b6020
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructImageBufferC target_02008c44
#define DestructMicInput target_02018530
#define DestructMenuWidget target_0203aa6c
#define UpdateSceneMotionPattern target_021e1c88
#define DestructWidget_0203a420 target_0203a420
#define DestructImageBuffer target_01ff81fc
#define DestructSceneControlBaseMembers target_0203553c
#define ReleaseSceneResources_021df3d4 target_021df3d4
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
M2C_UNK ** DestructMicInput(M2C_UNK **);
M2C_UNK ** DestructMenuWidget(M2C_UNK **);
extern M2C_UNK target_021e18e4;
extern M2C_UNK target_021e1bb8;
extern M2C_UNK target_021e1c18;
extern M2C_UNK UpdateSceneMotionPattern;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
s32 DestructWidget_0203a420(void *);
void * DestructImageBuffer(void *);
void * DestructImageBufferC(void *);
void * DestructSceneControlBaseMembers(void *, void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, s32, s32, void *);
void ReleaseSceneResources_021df3d4(void *);

void * SceneDestructor_021de6f4(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e1bb8;
    M2C_FIELD(arg0, M2C_UNK **, 0x11BF0) = &UpdateSceneMotionPattern;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e1c18;
    ReleaseSceneResources_021df3d4(arg0);
    DestructMicInput(((void *)arg0) + 0x10B88);
    DestructMenuWidget(((void *)arg0) + 0x5514);
    DestroySoundHandle(((void *)arg0) + 0x54F8);
    DestroyMemberAt20(((void *)arg0) + 0x545C);
    DestructWidget_0203a420(((void *)arg0) + 0x52A8);
    DestroySoundHandle(((void *)arg0) + 0x52A0);
    DestroyMemberAt20(((void *)arg0) + 0x5204);
    DestroyArray(((void *)arg0) + 0x4D90, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x4CB8);
    DestroyArray(((void *)arg0) + 0x46F8, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x4620);
    DestroyArray(((void *)arg0) + 0x41D0, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x40F8);
    DestroyArray(((void *)arg0) + 0x3F88, 1, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3EB0);
    DestroyArray(((void *)arg0) + 0x3A60, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3988);
    DestroyArray(((void *)arg0) + 0x30E8, 6, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3010);
    DestroyArray(((void *)arg0) + 0x2600, 7, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2528);
    DestructImageBufferC(((void *)arg0) + 0x2514);
    DestructImageBufferC(((void *)arg0) + 0x2500);
    DestructImageBuffer(((void *)arg0) + 0x24D8);
    DestructSceneControlBaseMembers(arg0, &target_021e18e4);
    return arg0;
}

void * DeletingSceneDestructor_021de8b0(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e1bb8;
    M2C_FIELD(arg0, M2C_UNK **, 0x11BF0) = &UpdateSceneMotionPattern;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e1c18;
    ReleaseSceneResources_021df3d4(arg0);
    DestructMicInput(((void *)arg0) + 0x10B88);
    DestructMenuWidget(((void *)arg0) + 0x5514);
    DestroySoundHandle(((void *)arg0) + 0x54F8);
    DestroyMemberAt20(((void *)arg0) + 0x545C);
    DestructWidget_0203a420(((void *)arg0) + 0x52A8);
    DestroySoundHandle(((void *)arg0) + 0x52A0);
    DestroyMemberAt20(((void *)arg0) + 0x5204);
    DestroyArray(((void *)arg0) + 0x4D90, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x4CB8);
    DestroyArray(((void *)arg0) + 0x46F8, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x4620);
    DestroyArray(((void *)arg0) + 0x41D0, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x40F8);
    DestroyArray(((void *)arg0) + 0x3F88, 1, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3EB0);
    DestroyArray(((void *)arg0) + 0x3A60, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3988);
    DestroyArray(((void *)arg0) + 0x30E8, 6, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3010);
    DestroyArray(((void *)arg0) + 0x2600, 7, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2528);
    DestructImageBufferC(((void *)arg0) + 0x2514);
    DestructImageBufferC(((void *)arg0) + 0x2500);
    DestructImageBuffer(((void *)arg0) + 0x24D8);
    DestructSceneControlBaseMembers(arg0, &target_021e18e4);
    OperatorDelete_02002878(arg0);
    return arg0;
}

