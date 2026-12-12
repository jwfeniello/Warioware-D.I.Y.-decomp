/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructScene_ov028 ov028_021de67c_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructSceneDeleting_ov028 ov028_021de7a8_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define DestroySoundHandle target_02005b70
#define DestructControlWithVirtualCleanup target_02012838
#define DestroyMemberAt20 target_0200cd04
#define DestroyArray target_020b6020
#define ConstructResource target_0200794c
#define HandleTouchButtonPress_Field53644 target_021dfaac
#define DestructImageBuffer target_01ff81fc
#define DestructImageBufferC target_02008c44
#define DestructSceneControlBaseMembers target_0203553c
#define ReleaseSceneBuffers target_021df180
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
extern M2C_UNK HandleTouchButtonPress_Field53644;
extern M2C_UNK target_021dfcb4;
extern M2C_UNK target_021dfd14;
extern M2C_UNK target_021dfd84;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
void * DestructImageBuffer(void *);
void * DestructImageBufferC(void *);
void * DestructSceneControlBaseMembers(void *, void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, s32, s32, void *);
void ReleaseSceneBuffers(void *);

void * DestructScene_ov028(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021dfcb4;
    M2C_FIELD(arg0, M2C_UNK **, 0x326C) = &target_021dfd84;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021dfd14;
    ReleaseSceneBuffers(arg0);
    DestroySoundHandle(((void *)arg0) + 0x3264);
    DestroySoundHandle(((void *)arg0) + 0x3218);
    DestroyMemberAt20(((void *)arg0) + 0x317C);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0x307C);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0x2FA0);
    DestructWidgetList_02012908(((void *)arg0) + 0x2EC8);
    DestructWidget_02012898(((void *)arg0) + 0x2D58);
    DestructWidget_02012898(((void *)arg0) + 0x2BE8);
    DestroySoundHandle(((void *)arg0) + 0x2BE0);
    DestroyMemberAt20(((void *)arg0) + 0x2B44);
    DestroyArray(((void *)arg0) + 0x2840, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2768);
    DestroyArray(((void *)arg0) + 0x25F8, 1, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2520);
    ConstructResource(((void *)arg0) + 0x2514);
    DestructImageBufferC(((void *)arg0) + 0x2500);
    DestructImageBuffer(((void *)arg0) + 0x24D8);
    DestructSceneControlBaseMembers(arg0, &HandleTouchButtonPress_Field53644);
    return arg0;
}

void * DestructSceneDeleting_ov028(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021dfcb4;
    M2C_FIELD(arg0, M2C_UNK **, 0x326C) = &target_021dfd84;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021dfd14;
    ReleaseSceneBuffers(arg0);
    DestroySoundHandle(((void *)arg0) + 0x3264);
    DestroySoundHandle(((void *)arg0) + 0x3218);
    DestroyMemberAt20(((void *)arg0) + 0x317C);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0x307C);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0x2FA0);
    DestructWidgetList_02012908(((void *)arg0) + 0x2EC8);
    DestructWidget_02012898(((void *)arg0) + 0x2D58);
    DestructWidget_02012898(((void *)arg0) + 0x2BE8);
    DestroySoundHandle(((void *)arg0) + 0x2BE0);
    DestroyMemberAt20(((void *)arg0) + 0x2B44);
    DestroyArray(((void *)arg0) + 0x2840, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2768);
    DestroyArray(((void *)arg0) + 0x25F8, 1, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2520);
    ConstructResource(((void *)arg0) + 0x2514);
    DestructImageBufferC(((void *)arg0) + 0x2500);
    DestructImageBuffer(((void *)arg0) + 0x24D8);
    DestructSceneControlBaseMembers(arg0, &HandleTouchButtonPress_Field53644);
    OperatorDelete_02002878(arg0);
    return arg0;
}

