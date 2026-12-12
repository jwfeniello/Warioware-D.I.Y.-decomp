/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SceneDestructor_021de7ac ov027_021de7ac_usa_m2c_consensus_sweep_sp2p4_byte
#define DeletingSceneDestructor_021de98c ov027_021de98c_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyArray target_020b6020
#define DestructWidgetList_02012908 target_02012908
#define DestructWidget_02012898 target_02012898
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructSceneControlBaseMembers target_0203553c
#define DestroySceneBuffers target_021df880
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
extern M2C_UNK target_021e236c;
extern M2C_UNK target_021e24fc;
extern M2C_UNK target_021e255c;
extern M2C_UNK target_021e25cc;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
void * DestructSceneControlBaseMembers(void *, void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, s32, s32, void *);
void DestroySceneBuffers(void *);

void * SceneDestructor_021de7ac(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e24fc;
    M2C_FIELD(arg0, M2C_UNK **, 0xD1DC) = &target_021e25cc;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e255c;
    DestroySceneBuffers(arg0);
    DestroySoundHandle(((void *)arg0) + 0xD154);
    DestroySoundHandle(((void *)arg0) + 0xD14C);
    DestroyArray(((void *)arg0) + 0xD12C, 4, 8, DestroySoundHandle);
    DestroySoundHandle(((void *)arg0) + 0xD110);
    DestroyMemberAt20(((void *)arg0) + 0xD074);
    DestroyArray(((void *)arg0) + 0xC640, 7, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xC568);
    DestroyArray(((void *)arg0) + 0xA8A8, 0x14, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xA7D0);
    DestroyArray(((void *)arg0) + 0xA4F0, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xA418);
    DestroyArray(((void *)arg0) + 0x8D18, 0x10, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x8C40);
    DestroyArray(((void *)arg0) + 0x8510, 5, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x8438);
    DestroyArray(((void *)arg0) + 0x7D08, 5, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x7C30);
    DestroyArray(((void *)arg0) + 0x59B0, 0x18, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x58D8);
    DestroyArray(((void *)arg0) + 0x27F8, 0x22, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2720);
    DestroyArray(((void *)arg0) + 0x25B0, 1, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x24D8);
    DestructSceneControlBaseMembers(arg0, &target_021e236c);
    return arg0;
}

void * DeletingSceneDestructor_021de98c(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e24fc;
    M2C_FIELD(arg0, M2C_UNK **, 0xD1DC) = &target_021e25cc;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e255c;
    DestroySceneBuffers(arg0);
    DestroySoundHandle(((void *)arg0) + 0xD154);
    DestroySoundHandle(((void *)arg0) + 0xD14C);
    DestroyArray(((void *)arg0) + 0xD12C, 4, 8, DestroySoundHandle);
    DestroySoundHandle(((void *)arg0) + 0xD110);
    DestroyMemberAt20(((void *)arg0) + 0xD074);
    DestroyArray(((void *)arg0) + 0xC640, 7, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xC568);
    DestroyArray(((void *)arg0) + 0xA8A8, 0x14, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xA7D0);
    DestroyArray(((void *)arg0) + 0xA4F0, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xA418);
    DestroyArray(((void *)arg0) + 0x8D18, 0x10, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x8C40);
    DestroyArray(((void *)arg0) + 0x8510, 5, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x8438);
    DestroyArray(((void *)arg0) + 0x7D08, 5, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x7C30);
    DestroyArray(((void *)arg0) + 0x59B0, 0x18, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x58D8);
    DestroyArray(((void *)arg0) + 0x27F8, 0x22, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2720);
    DestroyArray(((void *)arg0) + 0x25B0, 1, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x24D8);
    DestructSceneControlBaseMembers(arg0, &target_021e236c);
    OperatorDelete_02002878(arg0);
    return arg0;
}

