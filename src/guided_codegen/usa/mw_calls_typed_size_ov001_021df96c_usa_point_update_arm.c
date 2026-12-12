/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateButtonAndResetCursor_Ov001 ov001_021df96c_usa_point_update
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
#define FreeSceneResources_021e0f54 target_021e0f54
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadPaletteFile_02007a6c target_02007a6c
#define SetSpriteAnimationIndex target_0200aa2c_a3
#define DrawBackgroundMessage target_021dfd54_a1
#define SceneDestructor_021de6d8 target_021de6d8
#define DeletingSceneDestructor_021de844 target_021de844
#define ReleaseImageBuffer target_01ff8364
#define LoadTwoResources target_0200136c
#define RequestSceneMode target_02002298
#define SetSceneDirtyFlag target_020022b0
#define FreeHeapLocked target_0200274c
#define LoadCharacterGraphicsFile target_020088e0
#define ReleaseTileBuffer target_02008dec
#define LoadScreenTilemap target_02009380
#define FreeResourceSlot target_0200c390
#define SetAnimationCallback target_0200ee5c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEntryAnimation target_02011960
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
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021e035c;
extern M2C_UNK target_021e0580;
extern M2C_UNK target_021e0650;
extern M2C_UNK target_021e0664;
extern M2C_UNK target_021e0678;
extern s32 target_021a2760;
extern s32 target_021a2b88;
extern s32 target_021a2b94;
extern s32 target_021a2b98;
extern s32 target_021a2c60;
extern s32 target_021e0994;
extern s32 target_021e0c94;
extern s32 FreeSceneResources_021e0f54;
extern s8 target_020c0b55;
extern s8 target_020c0b56;
extern s8 target_021a2b67;
extern s8 target_021a2b68;
s32 GetSpriteShapeSizeIndex(s32);
u32 LoadPaletteFile_02007a6c(void *, M2C_UNK *, s32, s32, u32);
void  SetSpriteAnimationIndex(void *, s16, s32);
void  DrawBackgroundMessage(s32);
void * SceneDestructor_021de6d8(void *);
void * DeletingSceneDestructor_021de844(void *);
void ReleaseImageBuffer(void *);
void LoadTwoResources(M2C_UNK *);
void RequestSceneMode(void *, s32);
void SetSceneDirtyFlag(void *);
void FreeHeapLocked(void);
void ResetMenuSoundState(void *, s32);
void LoadCharacterGraphicsFile(s32, M2C_UNK *, s32, s32);
void ReleaseTileBuffer(void *);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
void FreeResourceSlot(M2C_UNK *, s32);
void SetAnimationCallback(void *, s32, s32, s32);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void SetEntryAnimation(void *, s32, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);

void ActivateButtonAndResetCursor_Ov001(void *arg0, void *arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r1;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 1, outgoing_0);
    ResetMenuSoundState(&target_020ca010, 0x10);
    outgoing_0 = 1;
    ShowControlWithParams(arg0 + 0x409C, 2, 0x10, 1, (u8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e0580, s32 *, 0x98);
        point.y = VOL_FIELD(&target_021e0580, s32 *, 0x9C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x4150)) = point;
    }
}
