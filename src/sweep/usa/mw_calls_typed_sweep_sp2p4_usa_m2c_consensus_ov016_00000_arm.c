/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructOverlay16Scene ov016_021de828_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructOverlay16SceneDeleting ov016_021deab4_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyArray target_020b6020
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructImageBuffer target_01ff81fc
#define DestructImageBufferC target_02008c44
#define DestructMenuWidget target_0203aa6c
#define DestructResourceWidgetBase target_0204094c
#define DestructTextPanel target_02046c20
#define SetBgScrollOffsetAndClearCallbacks target_021e55fc
#define LoadPresetRoundEntryA target_021e5b2c
#define DestructWidget_0203a420 target_0203a420
#define DestructSceneControlBaseMembers target_0203553c
#define ReleaseSceneResources_ov016 target_021e0340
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
M2C_UNK ** DestructResourceWidgetBase(M2C_UNK **);
M2C_UNK ** DestructTextPanel(M2C_UNK **);
extern M2C_UNK SetBgScrollOffsetAndClearCallbacks;
extern M2C_UNK target_021e5a5c;
extern M2C_UNK target_021e5abc;
extern M2C_UNK LoadPresetRoundEntryA;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
s32 DestructWidget_0203a420(void *);
void * DestructImageBuffer(void *);
void * DestructImageBufferC(void *);
void * DestructSceneControlBaseMembers(void *, void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, s32, s32, void *);
void ReleaseSceneResources_ov016(void *);

void * DestructOverlay16Scene(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e5a5c;
    M2C_FIELD(arg0, M2C_UNK **, 0x17D40) = &LoadPresetRoundEntryA;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e5abc;
    ReleaseSceneResources_ov016(arg0);
    DestructMenuWidget(((void *)arg0) + 0xC6F4);
    DestructTextPanel(((void *)arg0) + 0xC3B0);
    DestroySoundHandle(((void *)arg0) + 0xC394);
    DestroyMemberAt20(((void *)arg0) + 0xC2F8);
    DestructWidget_0203a420(((void *)arg0) + 0xC144);
    DestroyArray(((void *)arg0) + 0x9794, 0x1D, 0x170, DestructWidget_02012898);
    DestructResourceWidgetBase(((void *)arg0) + 0x94D8);
    DestroyArray(((void *)arg0) + 0x91F8, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x9120);
    DestroySoundHandle(((void *)arg0) + 0x9118);
    DestroyMemberAt20(((void *)arg0) + 0x907C);
    DestroyArray(((void *)arg0) + 0x8D78, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x8CA0);
    DestroyArray(((void *)arg0) + 0x8B30, 1, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x8A58);
    DestroyArray(((void *)arg0) + 0x7358, 0x10, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x7280);
    DestroyArray(((void *)arg0) + 0x6590, 9, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x64B8);
    DestroyArray(((void *)arg0) + 0x5C18, 6, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x5B40);
    DestroyArray(((void *)arg0) + 0x56F0, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x5618);
    DestroyArray(((void *)arg0) + 0x51C8, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x50F0);
    DestroyArray(((void *)arg0) + 0x4400, 9, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x4328);
    DestroyArray(((void *)arg0) + 0x34C8, 0xA, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x33F0);
    DestroyArray(((void *)arg0) + 0x2700, 9, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2628);
    DestructImageBufferC(((void *)arg0) + 0x2614);
    DestroyArray(((void *)arg0) + 0x2538, 0xB, 0x14, DestructImageBufferC);
    DestructImageBuffer(((void *)arg0) + 0x2510);
    DestructImageBuffer(((void *)arg0) + 0x24E8);
    DestructSceneControlBaseMembers(arg0, &SetBgScrollOffsetAndClearCallbacks);
    return arg0;
}

void * DestructOverlay16SceneDeleting(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e5a5c;
    M2C_FIELD(arg0, M2C_UNK **, 0x17D40) = &LoadPresetRoundEntryA;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e5abc;
    ReleaseSceneResources_ov016(arg0);
    DestructMenuWidget(((void *)arg0) + 0xC6F4);
    DestructTextPanel(((void *)arg0) + 0xC3B0);
    DestroySoundHandle(((void *)arg0) + 0xC394);
    DestroyMemberAt20(((void *)arg0) + 0xC2F8);
    DestructWidget_0203a420(((void *)arg0) + 0xC144);
    DestroyArray(((void *)arg0) + 0x9794, 0x1D, 0x170, DestructWidget_02012898);
    DestructResourceWidgetBase(((void *)arg0) + 0x94D8);
    DestroyArray(((void *)arg0) + 0x91F8, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x9120);
    DestroySoundHandle(((void *)arg0) + 0x9118);
    DestroyMemberAt20(((void *)arg0) + 0x907C);
    DestroyArray(((void *)arg0) + 0x8D78, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x8CA0);
    DestroyArray(((void *)arg0) + 0x8B30, 1, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x8A58);
    DestroyArray(((void *)arg0) + 0x7358, 0x10, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x7280);
    DestroyArray(((void *)arg0) + 0x6590, 9, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x64B8);
    DestroyArray(((void *)arg0) + 0x5C18, 6, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x5B40);
    DestroyArray(((void *)arg0) + 0x56F0, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x5618);
    DestroyArray(((void *)arg0) + 0x51C8, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x50F0);
    DestroyArray(((void *)arg0) + 0x4400, 9, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x4328);
    DestroyArray(((void *)arg0) + 0x34C8, 0xA, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x33F0);
    DestroyArray(((void *)arg0) + 0x2700, 9, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2628);
    DestructImageBufferC(((void *)arg0) + 0x2614);
    DestroyArray(((void *)arg0) + 0x2538, 0xB, 0x14, DestructImageBufferC);
    DestructImageBuffer(((void *)arg0) + 0x2510);
    DestructImageBuffer(((void *)arg0) + 0x24E8);
    DestructSceneControlBaseMembers(arg0, &SetBgScrollOffsetAndClearCallbacks);
    OperatorDelete_02002878(arg0);
    return arg0;
}

