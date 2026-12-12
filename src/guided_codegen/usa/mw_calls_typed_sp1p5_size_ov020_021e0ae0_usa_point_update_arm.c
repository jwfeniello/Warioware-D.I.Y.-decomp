/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransitionAndSetCursor_021e0ae0 ov020_021e0ae0_usa_point_update
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
#define CopyTilesWithDefault target_01ff87cc
#define CopyBufferRange target_01ff87e8
#define CallChildVirtual24 target_01ffae74
#define SetSceneDirtyFlag target_020022b0
#define FreeHeapLocked target_0200274c
#define ApplySpriteIfEnabled target_02005b84
#define PlaySoundEffectAlt target_02005bb0
#define LoadSoundDataWhenIdle target_02005fb0
#define ReloadSlotSound target_02006014
#define LoadPaletteResourceAt target_02007a24
#define SetupSpriteWithResource target_02007a40
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadObjPaletteSlot target_020086c4
#define SetSceneLayerParams target_02008ddc
#define FillTilemapRange target_02008e20
#define LoadTileResourceAt target_02008fac
#define SetupBgWithResource target_02008fc8
#define SetWidgetSpritePriority target_0200a90c
#define SetSpriteAnimationIndex target_0200aa2c
#define GetMessageString target_0200c3cc
#define UpdateAnimationTimer target_0200d814
#define SetControlVisibility target_0200ea20
#define AttachChildToVector_02010eb0 target_02010eb0
#define AttachSpriteWidgetToVector target_020114b0
#define SetWidgetListVisibility target_020116a4
#define SetSpriteAnimParams target_020118bc
#define ShowControlWithParams target_02012198
#define BuildTextGlyphs target_020123a0
#define SetMenuEntryStatus target_0202a478
#define GetMenuEntryStatus target_0202a48c
#define SetDailyRecordEntry target_0202a688
#define CommitSaveWithWorkerSync target_0202c25c
#define ProcessField116C target_020343f4
#define LoadSceneGraphicsData target_02034408
#define ReleaseHandle_0208c230 target_0208c230
#define OS_CreateThread target_02093140
#define WakeThreadIfNotDone target_020933e0
#define OS_IsThreadTerminated target_02093410
#define WakeThreadLocked target_020934dc
#define sprintf target_020ab084
#define _s32_div_f target_020b3f68
#define MemClear target_020b68d0
#define SetSceneTimerFields target_021e089c
#define HasCurrentRoundEntryValue target_021e1980
#define ResetScenePosition target_021e32a8
#define SetupSceneObjects target_021e32fc
#define StartSceneRound target_021e3cc0
#define ResetConditionalScenePosition target_021e4034
#define SetSceneTrackPitch target_021e41c4
#define ReadSceneScrollInput target_021e4870
#define LoadRoundSceneData target_021e490c
#define GetSceneRoundValue target_021e4c80
#define ResetRecordBuffer_021e4e04 target_021e4e04
#define SelectNextRoundEntry target_021e4e28
#define CallWithStoredByte_021e7a94 target_021e7a94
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
extern M2C_UNK *target_021a2c54;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0a78;
extern M2C_UNK target_021a0a84;
extern M2C_UNK target_021a0a90;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a0b5c;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a2b3c;
extern M2C_UNK target_021a57a6;
extern M2C_UNK target_021a5d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e77e0;
extern M2C_UNK target_021e8074;
extern s32 CopyTilesWithDefault();
extern s32 CopyBufferRange();
extern s32 CallChildVirtual24();
extern s32 SetSceneDirtyFlag();
extern s32 FreeHeapLocked();
extern s32 ApplySpriteIfEnabled();
extern s32 PlaySoundEffectAlt();
extern s32 LoadSoundDataWhenIdle();
extern s32 ReloadSlotSound();
extern s32 LoadPaletteResourceAt();
extern s32 SetupSpriteWithResource();
extern s32 GetSpriteShapeSizeIndex();
extern s32 LoadObjPaletteSlot();
extern s32 SetSceneLayerParams();
extern s32 FillTilemapRange();
extern s32 LoadTileResourceAt();
extern s32 SetupBgWithResource();
extern s32 SetWidgetSpritePriority();
extern s32 SetSpriteAnimationIndex();
extern s32 GetMessageString();
extern s32 UpdateAnimationTimer();
extern s32 SetControlVisibility();
extern s32 RestartControlAnimation();
extern s32 AttachChildToVector_02010eb0();
extern s32 AttachSpriteWidgetToVector();
extern s32 SetWidgetListVisibility();
extern s32 SetSpriteAnimParams();
extern s32 ShowControlWithParams();
extern s32 BuildTextGlyphs();
extern s32 SetMenuEntryStatus();
extern s32 GetMenuEntryStatus();
extern s32 SetDailyRecordEntry();
extern s32 CommitSaveWithWorkerSync();
extern s32 ProcessField116C();
extern s32 LoadSceneGraphicsData();
extern s32 ActivateButtonAndPlaySound();
extern s32 ReleaseHandle_0208c230();
extern s32 OS_CreateThread();
extern s32 WakeThreadIfNotDone();
extern s32 OS_IsThreadTerminated();
extern s32 WakeThreadLocked();
extern s32 sprintf();
extern s32 _s32_div_f();
extern s32 MemClear();
extern s32 target_020c97d8;
extern s32 target_021a0ad0;
extern s32 target_021a2c44;
extern s32 target_021a2d24;
extern s32 SetSceneTimerFields();
extern s32 HasCurrentRoundEntryValue();
extern s32 ResetScenePosition();
extern s32 SetupSceneObjects();
extern s32 StartSceneRound();
extern s32 ResetConditionalScenePosition();
extern s32 SetSceneTrackPitch();
extern s32 ReadSceneScrollInput();
extern s32 LoadRoundSceneData();
extern s32 GetSceneRoundValue();
extern s32 ResetRecordBuffer_021e4e04();
extern s32 SelectNextRoundEntry();
extern s32 target_021e790c;
extern s32 CallWithStoredByte_021e7a94;
extern u32 target_020c0b70;
extern u32 target_021a2c38;
extern u32 target_021a2c78;
extern u32 target_021a2c80;
extern u64 target_020b3f68_pair();
extern void *target_021a2c6c;

void StartTransitionAndSetCursor_021e0ae0(void *arg0, void *arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r0;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound((s32) arg0, arg1, 0U, 1, outgoing_0);
    VOL_FIELD(arg1, s32 *, 0xC) = 0;
    VOL_FIELD(arg0, u8 *, 0x58) = (u8) (VOL_FIELD(arg0, u8 *, 0x58) | 0x80);
    RestartControlAnimation(arg1, 8U);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e77e0, s32 *, 0x90);
        point.y = VOL_FIELD(&target_021e77e0, s32 *, 0x94) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg1, s32 *, 0xB4)) = point;
    }
}
