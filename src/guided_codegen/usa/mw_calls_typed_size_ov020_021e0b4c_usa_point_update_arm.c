/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateAnimationAndReleaseHandle ov020_021e0b4c_usa_point_update
#define ShowControlWithParams target_02012198
#define UpdateAnimationTimer target_0200d814
#define ReleaseHandle_0208c230 target_0208c230_a2
#define CallWithStoredByte_021e7a94 target_021e7a94
#define _s32_div_f target_020b3f68
#define ReadSceneScrollInput target_021e4870
#define GetSceneRoundValue target_021e4c80
#define GetMessageString target_0200c3cc
#define CopyTilesWithDefault target_01ff87cc
#define CopyBufferRange target_01ff87e8
#define FreeHeapLocked target_0200274c
#define LoadPaletteResourceAt target_02007a24
#define LoadObjPaletteSlot target_020086c4
#define SetSceneLayerParams target_02008ddc
#define FillTilemapRange target_02008e20
#define SetupBgWithResource target_02008fc8
#define SetWidgetSpritePriority target_0200a90c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define AttachChildToVector_02010eb0 target_02010eb0
#define AttachSpriteWidgetToVector target_020114b0
#define SetWidgetListVisibility target_020116a4
#define SetSpriteAnimParams target_020118bc
#define BuildTextGlyphs target_020123a0
#define sprintf target_020ab084
#define MemClear target_020b68d0
#define SetSceneTimerFields target_021e089c
#define ResetScenePosition target_021e32a8
#define SetupSceneObjects target_021e32fc
#define StartSceneRound target_021e3cc0
#define SelectNextRoundEntry target_021e4e28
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a0a78;
extern M2C_UNK target_021a0a84;
extern M2C_UNK target_021a0a90;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021e77e0;
extern s32 target_020c0b70;
extern s32 target_021a0a6c;
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a2c44;
extern s32 target_021e790c;
extern s32 CallWithStoredByte_021e7a94;
extern s32 target_021e8074;
extern u32 target_021a2c38;
extern u32 target_021a2c80;
extern void *target_021a2c6c;
s32 _s32_div_f();
s32 ReadSceneScrollInput();
s32 GetSceneRoundValue();
s8 * GetMessageString();
void CopyTilesWithDefault();
void CopyBufferRange();
void FreeHeapLocked();
void LoadPaletteResourceAt();
void LoadObjPaletteSlot();
void SetSceneLayerParams();
void FillTilemapRange();
void SetupBgWithResource();
void SetWidgetSpritePriority();
void SetSpriteAnimationIndex();
void UpdateAnimationTimer();
void SetControlVisibility();
void AttachChildToVector_02010eb0();
void AttachSpriteWidgetToVector();
void SetWidgetListVisibility();
void SetSpriteAnimParams();
void ShowControlWithParams();
void BuildTextGlyphs();
void target_0208c230();
void sprintf();
void MemClear();
void SetSceneTimerFields();
void ResetScenePosition();
void SetupSceneObjects();
void StartSceneRound();
void SelectNextRoundEntry();


extern void ReleaseHandle_0208c230(void *, int);

void UpdateAnimationAndReleaseHandle(void *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    s32 temp_r1;

    UpdateAnimationTimer(arg1 + 0x24);
    M2C_FIELD(arg0, Copy2 *, 0x2760) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    ReleaseHandle_0208c230(arg0 + 0x411C8, 30);
    if (target_021a2c38 == 1) {
        outgoing_0 = 1;
        ShowControlWithParams(arg0 + 0xD564, 2, 1, 1, outgoing_0);
    } else {
        outgoing_0 = 1;
        ShowControlWithParams(arg0 + 0xD564, 2, 0x10, 1, outgoing_0);
    }
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&target_021e77e0, s32 *, 8);
        point.y = M2C_FIELD(&target_021e77e0, s32 *, 0xC) - 0x70;
        *(struct Point *)&(M2C_FIELD(arg0, s32 *, 0xD618)) = point;
    }
}
