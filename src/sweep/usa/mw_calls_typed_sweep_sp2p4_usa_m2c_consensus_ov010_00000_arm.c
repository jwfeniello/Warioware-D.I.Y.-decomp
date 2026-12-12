/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SceneConstructor_021de4e0 ov010_021de4e0_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructScene_ov010 ov010_021de654_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructSceneDeleting_ov010 ov010_021de780_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define DestroyArray target_020b6020
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define ConstructArrayElements target_020b5f70
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructImageBufferC target_02008c44
#define DestructSceneControlBaseMembers target_0203553c
#define ReleaseSceneResources target_021df424
#define ConstructListControl target_02011f90
#define ConstructSceneBaseControls target_02035084
#define ConstructResourceHandle target_0200138c
#define OperatorDelete_02002878 target_02002878
#define ConstructSceneControlBase target_02008c18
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
extern M2C_UNK target_021e1d14;
extern M2C_UNK target_021e1fa4;
extern M2C_UNK target_021e2004;
extern M2C_UNK target_021e2074;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
void * DestructImageBufferC(void *);
void * ConstructMenuControlBaseB(void *);
void * ConstructWidgetList_02011758(void *);
void * ConstructListControl(void *);
void * ConstructSceneBaseControls(void *, void *);
void * DestructSceneControlBaseMembers(void *, void *);
void ConstructResourceHandle(void *);
void OperatorDelete_02002878(void *);
void ConstructSceneControlBase(void *);
void ConstructArrayElements(void *, s32, s32, void *, void *);
void DestroyArray(void *, s32, s32, void *);
void ReleaseSceneResources(void *);

void * SceneConstructor_021de4e0(void *arg0) {
    ConstructResourceHandle(((void *)arg0) + 0x27494);
    ConstructSceneBaseControls(arg0, &target_021e1d14);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e1fa4;
    M2C_FIELD(arg0, M2C_UNK **, 0x27494) = &target_021e2074;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e2004;
    ConstructSceneControlBase(((void *)arg0) + 0x24D8);
    ConstructMenuControlBaseB(((void *)arg0) + 0x24EC);
    ConstructArrayElements(((void *)arg0) + 0x25C4, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x28A4);
    ConstructArrayElements(((void *)arg0) + 0x297C, 0x21, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x58EC);
    ConstructArrayElements(((void *)arg0) + 0x59C4, 8, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x6544);
    ConstructArrayElements(((void *)arg0) + 0x661C, 0x169, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x26D0C);
    ConstructArrayElements(((void *)arg0) + 0x26DE4, 3, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructListControl(((void *)arg0) + 0x27234);
    M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D4) = 0;
    return arg0;
}

void * DestructScene_ov010(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e1fa4;
    M2C_FIELD(arg0, M2C_UNK **, 0x27494) = &target_021e2074;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e2004;
    ReleaseSceneResources(arg0);
    DestroySoundHandle(((void *)arg0) + 0x272F4);
    DestroyMemberAt20(((void *)arg0) + 0x27258);
    DestroyArray(((void *)arg0) + 0x26DE4, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x26D0C);
    DestroyArray(((void *)arg0) + 0x661C, 0x169, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x6544);
    DestroyArray(((void *)arg0) + 0x59C4, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x58EC);
    DestroyArray(((void *)arg0) + 0x297C, 0x21, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x28A4);
    DestroyArray(((void *)arg0) + 0x25C4, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x24EC);
    DestructImageBufferC(((void *)arg0) + 0x24D8);
    DestructSceneControlBaseMembers(arg0, &target_021e1d14);
    return arg0;
}

void * DestructSceneDeleting_ov010(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e1fa4;
    M2C_FIELD(arg0, M2C_UNK **, 0x27494) = &target_021e2074;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e2004;
    ReleaseSceneResources(arg0);
    DestroySoundHandle(((void *)arg0) + 0x272F4);
    DestroyMemberAt20(((void *)arg0) + 0x27258);
    DestroyArray(((void *)arg0) + 0x26DE4, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x26D0C);
    DestroyArray(((void *)arg0) + 0x661C, 0x169, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x6544);
    DestroyArray(((void *)arg0) + 0x59C4, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x58EC);
    DestroyArray(((void *)arg0) + 0x297C, 0x21, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x28A4);
    DestroyArray(((void *)arg0) + 0x25C4, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x24EC);
    DestructImageBufferC(((void *)arg0) + 0x24D8);
    DestructSceneControlBaseMembers(arg0, &target_021e1d14);
    OperatorDelete_02002878(arg0);
    return arg0;
}

