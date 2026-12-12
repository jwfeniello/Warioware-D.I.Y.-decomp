/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructCalendarScene ov003_021de5d8_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyCalendarScene ov003_021de694_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructWidgetList_02012908 target_02012908
#define DestructWidget_02012898 target_02012898
#define DestroyArray target_020b6020
#define DestroySceneObject target_02045da8
#define ShowSoundSubPanel target_021dfc1c
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructSceneControlBaseMembers target_0203553c
#define ShutdownCalendarScene target_021def6c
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
M2C_UNK ** DestroySceneObject(M2C_UNK **);
extern M2C_UNK target_021dfa6c;
extern M2C_UNK target_021dfbbc;
extern M2C_UNK ShowSoundSubPanel;
extern M2C_UNK target_021dfc8c;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
void * DestructSceneControlBaseMembers(void *, void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, s32, s32, void *);
void ShutdownCalendarScene(void *);

void * DestructCalendarScene(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021dfbbc;
    M2C_FIELD(arg0, M2C_UNK **, 0x4C68) = &target_021dfc8c;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &ShowSoundSubPanel;
    ShutdownCalendarScene(arg0);
    DestroySceneObject(((void *)arg0) + 0x4874);
    DestroySoundHandle(((void *)arg0) + 0x4858);
    DestroyMemberAt20(((void *)arg0) + 0x47BC);
    DestroyArray(((void *)arg0) + 0x3378, 0xE, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x32A0);
    DestroyArray(((void *)arg0) + 0x25B0, 9, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x24D8);
    DestructSceneControlBaseMembers(arg0, &target_021dfa6c);
    return arg0;
}

void * DestroyCalendarScene(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021dfbbc;
    M2C_FIELD(arg0, M2C_UNK **, 0x4C68) = &target_021dfc8c;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &ShowSoundSubPanel;
    ShutdownCalendarScene(arg0);
    DestroySceneObject(((void *)arg0) + 0x4874);
    DestroySoundHandle(((void *)arg0) + 0x4858);
    DestroyMemberAt20(((void *)arg0) + 0x47BC);
    DestroyArray(((void *)arg0) + 0x3378, 0xE, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x32A0);
    DestroyArray(((void *)arg0) + 0x25B0, 9, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x24D8);
    DestructSceneControlBaseMembers(arg0, &target_021dfa6c);
    OperatorDelete_02002878(arg0);
    return arg0;
}

