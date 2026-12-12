/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneSpritesAndCursor ov012_021e2f94_usa_point_update
#define SetSpriteAnimationIndex target_0200aa2c
#define RestartControlAnimation target_0200f274
#define DestructWidgetList_02012908 target_02012908
#define DestroySoundHandle target_02005b70
#define DestructWidget_02012898 target_02012898
#define DestructWidget_020129c0 target_020129c0
#define IsObjectSlotUsed target_02030964
#define SetControlVisibility target_0200ea20_a4
#define SetControlPositionAndRefresh target_0200ef44_a4
#define MoveWidgetToAbsolutePositionAlt target_0200f084_a7
#define DestructImageBuffer target_01ff81fc
#define InitSoundHandle target_02005b54
#define DestructImageBufferC target_02008c44
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define ConstructDerivedObject target_02011b58
#define InitCallbackWidget target_02011bc0
#define ConstructListControl target_02011f90
#define ConstructFadeState target_020346c0
#define ConstructSceneBaseControls target_02035084
#define ConstructPromptSprite target_02039e10
#define ConstructSceneMenuControls target_0203a888
#define ConstructSceneTextWidget target_02045d24
#define InitPromptSprite target_02046ad8
#define ConstructImageBuffer target_01ff81c4
#define ReleaseImageBuffer target_01ff8364
#define ConstructResourceHandle target_0200138c
#define FreeHeapLocked target_0200274c
#define ConstructSceneControlBase target_02008c18
#define ReleaseTileBuffer target_02008dec
#define LoadTileResourceAt target_02008fac
#define CopyTilemap target_02008fe0
#define FreeResourceSlot target_0200c390
#define SetAnimationActive target_0200ee2c
#define MoveSpriteToObjectPos target_0200f144
#define InitWidgetArray target_0201683c
#define DestroySceneWidgetResources target_02035ad4
#define ActivateButtonAndPlaySound target_02037bd4
#define ReleaseWidgetBuffers target_0203b2e8
#define ConstructArrayElements target_020b5f70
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
M2C_UNK ** DestructWidgetList_02012908(M2C_UNK **);
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021ea1a8;
extern M2C_UNK target_021ecd00;
extern M2C_UNK target_021ed184;
extern M2C_UNK target_021ed6e0;
extern M2C_UNK target_021ed740;
extern M2C_UNK target_021ed7b0;
extern s32 *target_021cb850;
extern s32 target_021a2760;
extern s32 target_021a2c98;
extern s32 target_021a2ca8;
s32 DestroySoundHandle(void *);
s32 DestructWidget_02012898(void *);
s32 DestructWidget_020129c0(void *);
s32 IsObjectSlotUsed(s32, s32);
void  SetControlVisibility(void *, s32, s32, s32);
void  SetControlPositionAndRefresh(void *, s16, s16, s32);
void  MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8, s32, s32);
void  target_0200f274_a3(void *, u16, s32);
void * DestructImageBuffer(void *);
void * InitSoundHandle(void *);
void * DestructImageBufferC(void *);
void * ConstructMenuControlBaseB(void *);
void * ConstructWidgetList_02011758(void *);
void * ConstructDerivedObject(void *);
void * InitCallbackWidget(void *);
void * ConstructListControl(void *);
void * ConstructFadeState(void *);
void * ConstructSceneBaseControls(void *, void *);
void * ConstructPromptSprite(void *);
void * ConstructSceneMenuControls(void *);
void * ConstructSceneTextWidget(void *);
void * InitPromptSprite(void *);
void ConstructImageBuffer(void *);
void ReleaseImageBuffer(void *);
void ConstructResourceHandle(void *);
void FreeHeapLocked(void);
void ConstructSceneControlBase(void *);
void ReleaseTileBuffer(void *);
void LoadTileResourceAt(void *, s32, void *);
void CopyTilemap(void *, s32, s32, void *);
void SetSpriteAnimationIndex(void *, s16);
void FreeResourceSlot(M2C_UNK *, s32);
void target_0200ea20(void *, s32);
void SetAnimationActive(void *, s32);
void target_0200ef44(void *, s16, s16);
void target_0200f084(void *, s16, s32, u16, u8);
void MoveSpriteToObjectPos(void *, void *, u16, s32);
void RestartControlAnimation(void *, u16);
void InitWidgetArray(void *);
void DestroySceneWidgetResources(void);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void ReleaseWidgetBuffers(void *);
void ConstructArrayElements(void *, s32, s32, void *, void *);
void target_021e896c(void *, s32, s32);

void SetSceneSpritesAndCursor(void *arg0) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    s32 temp_r1;

    SetSpriteAnimationIndex(arg0 + 0x18E04, 0xC8);
    SetSpriteAnimationIndex(arg0 + 0x1AA2C, 0xC8);
    RestartControlAnimation(arg0 + 0x182EC, 0xFU);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021ecd00, s32 *, 0x18);
        point.y = VOL_FIELD(&target_021ecd00, s32 *, 0x1C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x183A0)) = point;
    }
}
