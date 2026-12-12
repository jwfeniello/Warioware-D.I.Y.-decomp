/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructScene_ov000 ov000_021de6a4_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructSceneDeleting_ov000 ov000_021de7dc_usa_m2c_consensus_sweep_sp2p4_byte
#define LoadMenuTilePanels ov000_021e1a88_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyArray target_020b6020
#define DestructWidgetList_02012908 target_02012908
#define DestructWidget_02012898 target_02012898
#define DestructControlWithVirtualCleanup target_02012838
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define SetControlVisibility target_0200ea20
#define DestructImageBuffer target_01ff81fc
#define DestructImageBufferC target_02008c44
#define DestructSceneControlBaseMembers target_0203553c
#define FreeSceneResources_021e0f54 target_021e0f54
#define OperatorDelete_02002878 target_02002878
#define StartScreenFadeOnce target_02005f30
#define ResetMenuSoundState target_02005f8c
#define LoadTilePanelSmall target_021e1058
#define LoadTilePanelLarge target_021e10c4
#define LoadTilePanelSmallAlt target_021e1130
#define SetFadeLevelNegative target_021e1208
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
M2C_UNK ** DestructControlWithVirtualCleanup(M2C_UNK **);
M2C_UNK ** DestructWidgetList_02012908(M2C_UNK **);
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021e2a34;
extern M2C_UNK target_021e3200;
extern M2C_UNK target_021e3260;
extern M2C_UNK target_021e32d0;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
void * DestructImageBuffer(void *);
void * DestructImageBufferC(void *);
void * DestructSceneControlBaseMembers(void *, void *);
void OperatorDelete_02002878(void *);
void StartScreenFadeOnce(void *, s32);
void ResetMenuSoundState(void *, s32);
void SetControlVisibility(void *, s32);
void DestroyArray(void *, s32, s32, void *);
void FreeSceneResources_021e0f54(void *);
void LoadTilePanelSmall(void *, s32);
void LoadTilePanelLarge(void *, s32);
void LoadTilePanelSmallAlt(void *, s32);
void SetFadeLevelNegative(void *, s32, s32);

void * DestructScene_ov000(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e3200;
    M2C_FIELD(arg0, M2C_UNK **, 0x983C) = &target_021e32d0;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e3260;
    FreeSceneResources_021e0f54(arg0);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0x9720);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0x9644);
    DestroySoundHandle(((void *)arg0) + 0x9328);
    DestroyMemberAt20(((void *)arg0) + 0x928C);
    DestroySoundHandle(((void *)arg0) + 0x9260);
    DestroyMemberAt20(((void *)arg0) + 0x91C4);
    DestroyArray(((void *)arg0) + 0x9030, 1, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x8F58);
    DestroyArray(((void *)arg0) + 0x6158, 0x20, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x6080);
    DestroyArray(((void *)arg0) + 0x2CC0, 0x24, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2BE8);
    DestroyArray(((void *)arg0) + 0x28D0, 0x27, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x24E8, 0x19, 0x28, DestructImageBuffer);
    DestructSceneControlBaseMembers(arg0, &target_021e2a34);
    return arg0;
}

void * DestructSceneDeleting_ov000(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e3200;
    M2C_FIELD(arg0, M2C_UNK **, 0x983C) = &target_021e32d0;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e3260;
    FreeSceneResources_021e0f54(arg0);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0x9720);
    DestructControlWithVirtualCleanup(((void *)arg0) + 0x9644);
    DestroySoundHandle(((void *)arg0) + 0x9328);
    DestroyMemberAt20(((void *)arg0) + 0x928C);
    DestroySoundHandle(((void *)arg0) + 0x9260);
    DestroyMemberAt20(((void *)arg0) + 0x91C4);
    DestroyArray(((void *)arg0) + 0x9030, 1, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x8F58);
    DestroyArray(((void *)arg0) + 0x6158, 0x20, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x6080);
    DestroyArray(((void *)arg0) + 0x2CC0, 0x24, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2BE8);
    DestroyArray(((void *)arg0) + 0x28D0, 0x27, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x24E8, 0x19, 0x28, DestructImageBuffer);
    DestructSceneControlBaseMembers(arg0, &target_021e2a34);
    OperatorDelete_02002878(arg0);
    return arg0;
}

void LoadMenuTilePanels(void *arg0) {
    M2C_FIELD(&target_020c94f4, s32 *, 0xB8) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E0) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0xC0) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E8) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0xB4) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1DC) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0xBC) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E4) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x10) = 0x13;
    M2C_FIELD(&target_020c94f4, s32 *, 0x138) = 0x11;
    M2C_FIELD(&target_020c94f4, s32 *, 0x68) = 0;
    LoadTilePanelSmall(arg0, 0x25);
    LoadTilePanelSmallAlt(arg0, 0x24);
    LoadTilePanelLarge(arg0, 0x26);
    SetControlVisibility(((void *)arg0) + 0x2BE8, 0);
    SetControlVisibility(((void *)arg0) + 0x6080, 0);
    SetControlVisibility(((void *)arg0) + 0x8F58, 1);
    SetControlVisibility(((void *)arg0) + 0x9030, 0);
    M2C_FIELD(arg0, s8 *, 0x982C) = 0;
    M2C_FIELD(arg0, s8 *, 0x982D) = 0;
    SetFadeLevelNegative(arg0, 0x13, 0);
    M2C_FIELD(arg0, s32 *, 0x9800) = 0xF;
    ResetMenuSoundState(&target_020ca010, 0);
    StartScreenFadeOnce(&target_020ca010, 0x14E);
}

