/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadImageResourceToSprite ov017_021f293c_usa_m2c_sweep_sp2p4_frame_174_s
#define LoadTwoResources target_0200136c
#define DestroySoundHandle target_02005b70
#define DoNothing_02009ec8 target_02009ec8
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadSceneResourceFile target_0200b0d8
#define DestroyMemberAt20 target_0200cd04
#define ConstructWidgetList_02011758 target_02011758
#define SetSpriteAnimParams target_020118bc
#define GetSpriteTileNumber target_0200aa84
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
M2C_UNK LoadTwoResources();
M2C_UNK DestroySoundHandle();
M2C_UNK DoNothing_02009ec8();
M2C_UNK SetSpriteAnimationIndex();
M2C_UNK LoadSceneResourceFile();
M2C_UNK DestroyMemberAt20();
M2C_UNK ConstructWidgetList_02011758();
M2C_UNK SetSpriteAnimParams();
extern M2C_UNK target_021a0b70;
extern M2C_UNK target_022052c4;
s32 GetSpriteTileNumber();

void LoadImageResourceToSprite(void *arg0, s32 arg1) {
    struct {
        M2C_UNK sp4;
        u8 pad_8[32];
        M2C_UNK sp28;
        u8 pad_2c[152];
        M2C_UNK spC4;
        u8 pad_c8[4];
        s16 spCC;
        u8 pad_ce[166];
    } frame;





    if (arg1 != 0) {
        LoadTwoResources(&target_022052c4);
        ConstructWidgetList_02011758(&frame.sp4);
        SetSpriteAnimParams(&frame.sp4, M2C_FIELD(arg0, s32 *, 0x24D0), M2C_FIELD(arg0, s32 *, 0x24D4), 0);
        SetSpriteAnimationIndex(&frame.spCC, 0x47);
        LoadSceneResourceFile(&target_021a0b70, 0x30, arg1, GetSpriteTileNumber(&frame.spCC) << 7, 0);
        DoNothing_02009ec8(&frame.spCC);
        DestroySoundHandle(&frame.spC4);
        DestroyMemberAt20(&frame.sp28);
    }
}

