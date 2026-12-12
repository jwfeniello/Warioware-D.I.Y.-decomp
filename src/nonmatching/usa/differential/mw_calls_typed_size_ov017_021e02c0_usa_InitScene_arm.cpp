/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitScene_021e02c0 ov017_021e02c0_usa_InitScene
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetSpriteAnimParams target_020118bc
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define StartWidgetMotion target_0200d78c
#define StartSlideInVertical target_0200f5a4
#define LoadScreenTilemap target_02009380
#define AttachSpriteWidgetToVector target_020114b0
#define SelectNodeEntry target_02011cc8
#define SetWidgetHandler target_02011dbc
#define LoadBgPaletteSlot target_020085c0
#define GetMessageString target_0200c3cc
#define AttachSpriteWidgetWithCallbacks target_02011ddc
#define SetControlOffsetYAndRefresh target_0200f67c
#define FillTilemapRange target_02008e20
#define LoadMessageBank target_0200c2e0
#define SetScrollY target_0200f4f8
#define SetEntryAnimation target_02011960
#define SetupSpriteTileOffset target_02016860
#define DrawSpriteText_0203753c target_0203753c
#define SetPromptTextImmediate target_02039814
#define LoadCanvasCharFileWithFormat target_01ff8540
#define LoadSceneCharResource target_0200aff0
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define SeekControlAnimationToEnd target_0200e360
#define StartSlideInFromLeft target_0200f3b4
#define SetControlOffsetX target_0200f520
#define SetBgScrollY target_0200f580
#define SetWidgetPositionY target_0200f610
#define StartSlideInDiagonal target_0200f640
#define LoadTwoResources target_0200136c
#define LoadBackgroundDefault target_02007f08
#define DoNothing_02009ec8 target_02009ec8
#define SetWidgetSpritePriority target_0200a90c
#define GetSpriteTileNumber target_0200aa84
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define SetAnimationActive target_0200ee2c
#define SetControlOffsetY target_0200f53c
#define AttachWidgetWithCallbacks target_02011c68
#define DrawSpriteText_020375f0 target_020375f0
#define HideElementAtD4C target_0203984c
#define InitSceneSubobjectD4C target_02039934
#define ResetGraphicsCanvasForAssetType target_021e4ff0
#define GetGraphicsEditTargetData target_021f5ec8
#define ResetChannelIfMode4 target_021ff968
#define InitCanvasSurface target_01ff82f0
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define DestroySoundHandle target_02005b70
#define StartScreenFadeOnce target_02005f30
#define CheckFileExistsWhenIdle target_0200604c
#define LoadCharacterGraphicsFile target_020088e0
#define ResetBackgroundLayers target_02009b20
#define ResetAllBackgroundLayers target_02009bc8
#define ResetWidgetListFlags target_02009e34
#define ApplyIndexedResourceFrame target_0200a9fc
#define DestroyMemberAt20 target_0200cd04
#define ClearFlagAndRefresh_0200d49c target_0200d49c
#define MoveWidgetToAbsolutePosition target_0200efac
#define SetScrollXY target_0200f558
#define ConstructWidgetList_02011758 target_02011758
#define ShowControlWithParams target_02012198
#define CopyCanvasLayerBuffer target_02012c1c
#define ClearObjectNameEntry target_02030f94
#define GetObjectAnimationByte target_02030fec
#define CallInitializeScenePromptControls target_0203566c
#define LoadSceneCommonResources target_02035b5c
#define InitializePromptTextLayers target_02038e58
#define ResetPromptText target_02039548
#define InitSceneScriptControls target_02039d9c
#define IsSceneEnabled target_02039dbc
#define HideControlAndRefresh target_02045e50
#define InitSceneScriptSpriteControl target_02046ca8
#define CheckScriptSceneReady target_02046d6c
#define strcmp target_020ab570
#define IsSceneModeInRange3To5 target_021e3080
#define SetSpritePosition_021e30a0 target_021e30a0
#define LoadGraphicsEditorResourceSet target_021e48c8
#define RefreshGraphicsCanvasControls target_021ef030
#define ClampCanvasScrollAndUpdateArrows target_021f180c
#define RenderStampListIcons target_021f20c4
#define DrawSelectedObjectName_021f29d0 target_021f29d0
#define InitFirstFramePreview target_021f2a18
#define RenderPreviousFrameOnionSkin target_021f2aa4
#define DrawSelectionFrame target_021f2d0c
#define PositionGraphicsToolCursor_021f35e0 target_021f35e0
#define UpdateFrameIndicator target_021f3720
#define UpdateGraphicsToolControls target_021f37f0
#define UpdateGraphicsToolFrame target_021f388c
#define UpdateFrameAnimationControls target_021f3944
#define UpdateGraphicsFrameCountButton target_021f39f8
#define UpdateGraphicsMenuObjects target_021f3ae8
#define SetCanvasFrameSprites target_021f43ec
#define HideRestrictedGraphicsControls target_021f44c8
#define LoadGraphicsSelectionRegion target_021f54bc
#define LoadObjectFrameIntoCanvas target_021f561c
#define CheckGraphicsToolRestriction target_021f5f7c
#define TransitionEditorMode target_02204984
/* NAMES END */
/* ov017 021e02c0: scene init. Started from the machine-generated
   callback-parameter candidate and corrected against retail disassembly
   (disasm.txt in this folder). Calls marked "counted as read" pass a value
   retail only leaves in that register, because the harness input scan
   treats it as an argument. */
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

extern "C" M2C_UNK target_020bfc00;
extern "C" M2C_UNK target_020c94f4;
extern "C" M2C_UNK target_020ca010;
extern "C" M2C_UNK target_021a0a6c;
extern "C" M2C_UNK target_021a0ae4;
extern "C" M2C_UNK target_021a0b0c;
extern "C" M2C_UNK target_021a0b20;
extern "C" M2C_UNK target_021a0b5c;
extern "C" M2C_UNK target_021cad24;
extern "C" M2C_UNK target_021cc990;
extern "C" M2C_UNK ResetChannelIfMode4;
extern "C" M2C_UNK target_021ffa28;
extern "C" M2C_UNK target_021ffb28;
extern "C" M2C_UNK target_021ffc28;
extern "C" M2C_UNK target_021ffd28;
extern "C" M2C_UNK target_022007f0;
extern "C" M2C_UNK target_022007f8;
extern "C" M2C_UNK target_02200a68;
extern "C" M2C_UNK target_02200d28;
extern "C" M2C_UNK target_02202600;
extern "C" M2C_UNK target_022052c4;
extern "C" M2C_UNK target_022052d0;
extern "C" M2C_UNK target_022052e0;
extern "C" M2C_UNK target_022052ec;
extern "C" M2C_UNK target_02205318;
extern "C" M2C_UNK target_02205328;
extern "C" M2C_UNK target_02205338;
extern "C" M2C_UNK target_02205344;
extern "C" M2C_UNK target_02205350;
extern "C" M2C_UNK target_0220535c;
extern "C" M2C_UNK target_02205390;
extern "C" M2C_UNK target_022053a8;
extern "C" M2C_UNK target_02205438;
extern "C" M2C_UNK target_02205444;
extern "C" M2C_UNK target_02205458;
extern "C" s16 target_020c0b5c;
extern "C" s16 target_021a2b78;
extern "C" s32 InitCanvasSurface(...);
extern "C" s32 LoadCanvasCharFileWithFormat(...);
extern "C" s32 LoadTwoResources(...);
extern "C" s32 DestructSceneBase(...);
extern "C" s32 ApplyDisplaySettings(...);
extern "C" s32 DestroySoundHandle(...);
extern "C" s32 StartScreenFadeOnce(...);
extern "C" s32 CheckFileExistsWhenIdle(...);
extern "C" s32 LoadBackgroundDefault(...);
extern "C" s32 LoadBgPaletteSlot(...);
extern "C" s32 LoadCharacterGraphicsFile(...);
extern "C" s32 FillTilemapRange(...);
extern "C" s32 LoadScreenTilemap(...);
extern "C" s32 ResetBackgroundLayers(...);
extern "C" s32 ResetAllBackgroundLayers(...);
extern "C" s32 ResetWidgetListFlags(...);
extern "C" s32 DoNothing_02009ec8(...);
extern "C" s32 SetWidgetSpritePriority(...);
extern "C" s32 ApplyIndexedResourceFrame(...);
extern "C" s32 SetSpriteAnimationIndex(...);
extern "C" s32 GetSpriteTileNumber(...);
extern "C" s32 LoadSceneCharResource(...);
extern "C" s32 LoadAndRegisterPaletteFile(...);
extern "C" s32 LoadAndRegisterTextureFile(...);
extern "C" s32 LoadMessageBank(...);
extern "C" s32 GetMessageString(...);
extern "C" s32 DestroyMemberAt20(...);
extern "C" s32 ClearFlagAndRefresh_0200d49c(...);
extern "C" s32 StartWidgetMotionDefault(...);
extern "C" s32 StartWidgetMotion(...);
extern "C" s32 UpdateAnimationTimer(...);
extern "C" s32 SeekControlAnimationToEnd(...);
extern "C" s32 SetControlVisibility(...);
extern "C" s32 SetAnimationActive(...);
extern "C" s32 MoveWidgetToAbsolutePosition(...);
extern "C" s32 StartSlideInFromLeft(...);
extern "C" s32 SetScrollY(...);
extern "C" s32 SetControlOffsetX(...);
extern "C" s32 SetControlOffsetY(...);
extern "C" s32 SetScrollXY(...);
extern "C" s32 SetBgScrollY(...);
extern "C" s32 StartSlideInVertical(...);
extern "C" s32 SetWidgetPositionY(...);
extern "C" s32 StartSlideInDiagonal(...);
extern "C" s32 SetControlOffsetYAndRefresh(...);
extern "C" s32 AttachChildToVector_02010eb0(...);
extern "C" s32 AttachSpriteWidgetToVector(...);
extern "C" s32 ConstructWidgetList_02011758(...);
extern "C" s32 SetSpriteAnimParams(...);
extern "C" s32 SetEntryAnimation(...);
extern "C" s32 AttachWidgetWithCallbacks(...);
extern "C" s32 SelectNodeEntry(...);
extern "C" s32 SetWidgetHandler(...);
extern "C" s32 AttachSpriteWidgetWithCallbacks(...);
extern "C" s32 ShowControlWithParams(...);
extern "C" s32 CopyCanvasLayerBuffer(...);
extern "C" s32 SetupSpriteTileOffset(...);
extern "C" s32 ClearObjectNameEntry(...);
extern "C" s32 GetObjectAnimationByte(...);
extern "C" s32 CallInitializeScenePromptControls(...);
extern "C" s32 LoadSceneCommonResources(...);
extern "C" s32 DrawSpriteText_0203753c(...);
extern "C" s32 DrawSpriteText_020375f0(...);
extern "C" s32 InitializePromptTextLayers(...);
extern "C" s32 ResetPromptText(...);
extern "C" s32 SetPromptTextImmediate(...);
extern "C" s32 HideElementAtD4C(...);
extern "C" s32 InitSceneSubobjectD4C(...);
extern "C" s32 InitSceneScriptControls(...);
extern "C" s32 IsSceneEnabled(...);
extern "C" s32 HideControlAndRefresh(...);
extern "C" s32 InitSceneScriptSpriteControl(...);
extern "C" s32 CheckScriptSceneReady(...);
extern "C" s32 strcmp(...);
extern "C" s32 target_020c0b6c;
extern "C" s32 target_021a0ad0;
extern "C" s32 target_021a2760;
extern "C" s32 target_021a2bbc;
extern "C" s32 target_021a2c24;
extern "C" s32 target_021a2c88;
extern "C" s32 target_021a2c8c;
extern "C" s32 IsSceneModeInRange3To5(...);
extern "C" s32 SetSpritePosition_021e30a0(...);
extern "C" s32 LoadGraphicsEditorResourceSet(...);
extern "C" s32 ResetGraphicsCanvasForAssetType(...);
extern "C" s32 RefreshGraphicsCanvasControls(...);
extern "C" s32 target_021efc38(...);
extern "C" s32 ClampCanvasScrollAndUpdateArrows(...);
extern "C" s32 RenderStampListIcons(...);
extern "C" s32 DrawSelectedObjectName_021f29d0(...);
extern "C" s32 InitFirstFramePreview(...);
extern "C" s32 RenderPreviousFrameOnionSkin(...);
extern "C" s32 DrawSelectionFrame(...);
extern "C" s32 target_021f311c(...);
extern "C" s32 PositionGraphicsToolCursor_021f35e0(...);
extern "C" s32 UpdateFrameIndicator(...);
extern "C" s32 UpdateGraphicsToolControls(...);
extern "C" s32 UpdateGraphicsToolFrame(...);
extern "C" s32 UpdateFrameAnimationControls(...);
extern "C" s32 UpdateGraphicsFrameCountButton(...);
extern "C" s32 UpdateGraphicsMenuObjects(...);
extern "C" s32 SetCanvasFrameSprites(...);
extern "C" s32 HideRestrictedGraphicsControls(...);
extern "C" s32 LoadGraphicsSelectionRegion(...);
extern "C" s32 LoadObjectFrameIntoCanvas(...);
extern "C" s32 GetGraphicsEditTargetData(...);
extern "C" s32 CheckGraphicsToolRestriction(...);
extern "C" s32 target_021ff9a8;
extern "C" s32 target_021ffe28;
extern "C" s32 target_021fff68;
extern "C" s32 target_022000a8;
extern "C" s32 target_022001e8;
extern "C" s32 target_02200368;
extern "C" s32 target_022005a8;
extern "C" s32 target_022007e8;
extern "C" s32 target_0220328c;
extern "C" s32 target_02203544;
extern "C" s32 target_02203704;
extern "C" s32 target_02203944;
extern "C" s32 target_02203d04;
extern "C" s32 target_02204184;
extern "C" s32 TransitionEditorMode;
extern "C" s32 target_022052f8;
extern "C" s32 target_02205308;
extern "C" s32 target_02205368;
extern "C" s32 target_0220537c;
extern "C" s32 target_022053c0;
extern "C" s32 target_022053cc;
extern "C" s32 target_022053d8;
extern "C" s32 target_022053ec;
extern "C" s32 target_02205400;
extern "C" s32 target_02205414;
extern "C" s32 target_02205428;
extern "C" s32 target_02205470;
extern "C" s32 target_02205484;
extern "C" s32 target_02205498;
extern "C" s32 target_022054ac;
extern "C" s32 target_022054c0;
extern "C" u32 target_021a2bb4;
extern "C" u32 target_021a2bcc;
extern "C" u32 target_021a2c94;
extern "C" void *target_021cb850;

extern "C" void InitScene_021e02c0(void *arg0) {
    s32 outgoing_c;
    s32 outgoing_8;
    s32 outgoing_4;
    void *outgoing_0;
    /* Retail keeps these stack objects in one block (sp+0x124 .. sp+0x338);
       one array keeps their relative layout identical. */
    s32 frame[(0x338 - 0x124) / 4];
#define FRAME(off) (&frame[((off) - 0x124) / 4])
#define sp124 FRAME(0x124)
#define sp1C8 FRAME(0x1C8)
#define sp1EC FRAME(0x1EC)
#define sp288 FRAME(0x288)
#define sp290 FRAME(0x290)
    s32 sp120;
    s32 sp11C;
    s32 sp118;
    s32 sp114;
    s32 sp110;
    s32 sp10C;
    s32 sp108;
    s32 sp104;
    s32 sp100;
    s32 spFC;
    s32 spF8;
    s32 spF4;
    s32 spF0;
    s32 spEC;
    s32 spE8;
    s32 spE4;
    s32 spE0;
    s32 spDC;
    s32 spD8;
    s32 spD4;
    s32 spD0;
    s32 spCC;
    s32 spC8;
    s32 spC4;
    s32 spC0;
    s32 spBC;
    s32 spB8;
    s32 spB4;
    s32 spB0;
    s32 spAC;
    s32 spA8;
    s32 spA4;
    s32 spA0;
    s32 sp9C;
    s32 sp98;
    s32 sp94;
    s32 sp90;
    s32 sp8C;
    s32 sp88;
    s32 sp84;
    s32 sp80;
    s32 sp7C;
    s32 sp78;
    s32 sp74;
    void *sp70;
    void *sp6C;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    void *sp5C;
    void *sp58;
    void *sp54;
    u32 sp50;
    void *sp4C;
    void *sp48;
    void *sp44;
    void *sp40;
    void *sp3C;
    void *sp38;
    void *sp34;
    void *sp30;
    void *sp2C;
    void *sp28;
    void *sp24;
    void *sp20;
    void *sp1C;
    void *sp18;
    void *sp14;
    void *sp10;
    M2C_UNK *var_r1_3;
    s16 temp_r0_15;
    s16 var_r8_4;
    s16 var_r8_5;
    s32 *var_r1_2;
    s32 temp_r0;
    s32 temp_r0_10;
    s32 temp_r0_12;
    s32 temp_r0_2;
    s32 temp_r0_5;
    s32 temp_r10_3;
    s32 temp_r1;
    s32 temp_r1_2;
    s32 temp_r2;
    s32 temp_r2_2;
    s32 temp_r2_3;
    s32 temp_r3_2;
    s32 temp_r4;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r4_5;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r6_3;
    s32 temp_r6_4;
    s32 temp_r6_5;
    s32 temp_r6_6;
    s32 temp_r7_3;
    s32 temp_r7_4;
    s32 temp_r8_2;
    s32 var_r1;
    s32 var_r1_18;
    s32 var_r1_19;
    s32 var_r1_21;
    s32 var_r1_22;
    s32 var_r1_7;
    s32 var_r2;
    s32 var_r2_4;
    s32 var_r2_7;
    s32 var_r4;
    s32 var_r4_2;
    s32 var_r4_3;
    s32 var_r5;
    s32 var_r6;
    s32 var_r7;
    s32 var_r7_2;
    s32 var_r7_3;
    s32 var_r8;
    s32 var_r8_2;
    s32 var_r8_3;
    s8 var_r6_2;
    u32 temp_r0_13;
    u32 temp_r1_4;
    u32 temp_r1_5;
    u8 *temp_r1_6;
    u8 var_r1_20;
    void **temp_r0_3;
    void **temp_r0_4;
    void *temp_r0_11;
    void *temp_r0_14;
    void *temp_r0_6;
    void *temp_r0_7;
    void *temp_r0_8;
    void *temp_r0_9;
    void *temp_r10;
    void *temp_r10_2;
    void *temp_r11;
    void *temp_r11_2;
    void *temp_r1_3;
    void *temp_r3;
    void *temp_r4_2;
    void *temp_r5;
    void *temp_r5_2;
    void *temp_r7;
    void *temp_r7_2;
    void *temp_r7_5;
    void *temp_r7_6;
    void *temp_r7_7;
    void *temp_r8;
    void *var_r0;
    void *var_r0_10;
    void *var_r0_11;
    void *var_r0_12;
    void *var_r0_13;
    void *var_r0_14;
    void *var_r0_15;
    void *var_r0_16;
    void *var_r0_2;
    void *var_r0_3;
    void *var_r0_4;
    void *var_r0_5;
    void *var_r0_6;
    void *var_r0_7;
    void *var_r0_8;
    void *var_r0_9;
    void *var_r1_10;
    void *var_r1_11;
    void *var_r1_12;
    void *var_r1_13;
    void *var_r1_14;
    void *var_r1_15;
    void *var_r1_16;
    void *var_r1_17;
    void *var_r1_4;
    void *var_r1_5;
    void *var_r1_6;
    void *var_r1_8;
    void *var_r1_9;
    void *var_r2_2;
    void *var_r2_3;
    void *var_r2_5;
    void *var_r2_6;
    void *var_r3;
    void *var_r3_2;
    void *var_r3_3;
    void *var_r5_2;

    CallInitializeScenePromptControls();
    LoadMessageBank(&target_021a2760, 0xE);
    LoadMessageBank(&target_021a2760, 0xF);
    temp_r0 = IsSceneModeInRange3To5();
    if (temp_r0 != 0) {
        LoadMessageBank(&target_021a2760, 0x34);
        LoadMessageBank(&target_021a2760, 0x35);
    }
    if ((target_021a2c94 != 1) && (target_021a2c94 != 4)) {

    } else {
        M2C_FIELD(arg0, s32 *, 0x1CD90) = GetObjectAnimationByte(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2bcc);
    }
    M2C_FIELD(arg0, s8 *, 0x24C4) = 0;
    if (M2C_FIELD(&target_021cc990, s32 *, 0xD0) == 0x43) {
        M2C_FIELD(arg0, s8 *, 0x1CDCF) = 1;
    }
    DestructSceneBase(&target_020c94f4);
    M2C_FIELD(&target_020c94f4, s32 *, 0x10) = 0x1B;
    var_r1 = 3;
    M2C_FIELD(&target_020c94f4, s32 *, 4) = 3;
    M2C_FIELD(&target_020c94f4, s32 *, 0x130) = 3;
    M2C_FIELD(&target_020c94f4, s32 *, 0x60) = 5;
    M2C_FIELD(&target_020c94f4, s32 *, 0x158) = 3;
    M2C_FIELD(&target_020c94f4, s32 *, 0x170) = 3;
    M2C_FIELD(&target_020c94f4, s32 *, 0x188) = 5;
    M2C_FIELD(&target_020c94f4, s32 *, 0x240) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x244) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x248) = 0x1F;
    M2C_FIELD(&target_020c94f4, s32 *, 0x24C) = 0xC;
    M2C_FIELD(&target_020c94f4, s32 *, 0x250) = 3;
    M2C_FIELD(&target_020c94f4, s32 *, 0x68) = 2;
    M2C_FIELD(&target_020c94f4, s32 *, 0x70) = 2;
    if (target_021a2c94 != 1) {
        var_r1 = 1;
    }
    M2C_FIELD(&target_020c94f4, s32 *, 0x198) = var_r1;
    ApplyDisplaySettings();
    ResetBackgroundLayers((s32) &target_021a0ad0);
    ResetAllBackgroundLayers(&target_021a0ad0);
    LoadTwoResources((s32) &target_022052c4);
    LoadCharacterGraphicsFile(0x34, (s32) &target_022052d0, 0, 1);
    LoadBackgroundDefault((s32) &target_021a0a6c, 0x34, (s32) &target_022052e0, 0);
    LoadBackgroundDefault((s32) &target_021a0a6c, 0x38, (s32) &target_022052ec, 0);
    LoadSceneCharResource(0x10, &target_022052f8, 0, 1);
    LoadSceneCharResource(0x20, &target_02205308, 0, 1);
    M2C_FIELD(arg0, s32 *, 0x24C8) = LoadAndRegisterPaletteFile((s32) (((u8 *)arg0) + 0x24D0), (s32) &target_02205318, 1);
    M2C_FIELD(arg0, s32 *, 0x24CC) = LoadAndRegisterTextureFile((s32) (((u8 *)arg0) + 0x24D4), (s32) &target_02205328, 1);
    M2C_FIELD(arg0, s32 *, 0x24D8) = LoadAndRegisterPaletteFile((s32) (((u8 *)arg0) + 0x24E0), (s32) &target_02205338, 0);
    M2C_FIELD(arg0, s32 *, 0x24DC) = LoadAndRegisterTextureFile((s32) (((u8 *)arg0) + 0x24E4), (s32) &target_02205344, 0);
    M2C_FIELD(arg0, s32 *, 0x24E8) = LoadAndRegisterPaletteFile((s32) (((u8 *)arg0) + 0x24F0), (s32) &target_02205350, 0);
    M2C_FIELD(arg0, s32 *, 0x24EC) = LoadAndRegisterTextureFile((s32) (((u8 *)arg0) + 0x24F4), (s32) &target_0220535c, 0);
    ConstructWidgetList_02011758((s32) sp1C8);
    SetSpriteAnimParams(sp1C8, M2C_FIELD(arg0, s32 *, 0x24D0), M2C_FIELD(arg0, s32 *, 0x24D4), 0);
    SetSpriteAnimationIndex(sp290, 0x12C);
    temp_r0_2 = GetSpriteTileNumber(sp290);
    var_r2 = 1;
    if ((target_021a2c94 != 2) && (target_021a2c94 != 5)) {
        var_r2 = 0;
    }
    if (var_r2 != 0) {
        var_r1_2 = &target_02205368;
    } else {
        var_r1_2 = &target_0220537c;
    }
    LoadSceneCharResource(0x10, var_r1_2, temp_r0_2 << 7, 0);
    DoNothing_02009ec8();
    DestroySoundHandle((s32) sp288);
    DestroyMemberAt20((s32) sp1EC);
    M2C_FIELD(&target_021a0ad0, s8 *, 0x10) = 1;
    M2C_FIELD(&target_021a0ad0, s8 *, 0x24) = 1;
    M2C_FIELD(&target_021a0ad0, s8 *, 0x60) = 1;
    M2C_FIELD(&target_021a0ad0, s8 *, 0x74) = 1;
    M2C_FIELD(&target_021a0ad0, s8 *, 0x88) = 1;
    FillTilemapRange(&target_021a0ae4, 0U);
    FillTilemapRange(&target_021a0b0c, 0U);
    FillTilemapRange(&target_021a0b20, 0U);
    FillTilemapRange(&target_021a0b5c, 0U);
    if (target_021a2c94 != 2) {
        var_r1_3 = &target_02205390;
    } else {
        var_r1_3 = &target_022053a8;
    }
    LoadCanvasCharFileWithFormat(((u8 *)arg0) + 0x2524, (s32) var_r1_3, 0, 0);
    LoadScreenTilemap(((u8 *)arg0) + 0x2A4C, &target_022053c0, 0, 0);
    LoadScreenTilemap(((u8 *)arg0) + 0x2A74, &target_022053cc, 0, 0);
    LoadScreenTilemap(((u8 *)arg0) + 0x2A9C, &target_022053d8, 0, 0);
    LoadScreenTilemap(((u8 *)arg0) + 0x2AB0, &target_022053ec, 0, 0);
    LoadScreenTilemap(((u8 *)arg0) + 0x2AC4, &target_02205400, 0, 0);
    LoadScreenTilemap(((u8 *)arg0) + 0x2AD8, &target_02205414, 0, 0);
    LoadScreenTilemap(((u8 *)arg0) + 0x2B28, &target_02205428, 0, 0);
    LoadSceneCommonResources();
    LoadGraphicsEditorResourceSet(arg0);
    LoadTwoResources((s32) &target_02205438);
    LoadCanvasCharFileWithFormat(((u8 *)arg0) + 0x25C4, (s32) &target_02205444, 0, 0);
    LoadCanvasCharFileWithFormat(((u8 *)arg0) + 0x25EC, (s32) &target_02205458, 0, 1);
    LoadScreenTilemap(((u8 *)arg0) + 0x2AEC, &target_02205470, 0, 0);
    LoadScreenTilemap(((u8 *)arg0) + 0x2B00, &target_02205484, 0, 0);
    LoadScreenTilemap(((u8 *)arg0) + 0x2B14, &target_02205498, 0, 0);
    LoadScreenTilemap(((u8 *)arg0) + 0x2B3C, &target_022054ac, 0, 0);
    LoadScreenTilemap(((u8 *)arg0) + 0x2B50, &target_022054c0, 0, 0);
    var_r0 = arg0;
    if (arg0 != NULL) {
        var_r0 = ((u8 *)arg0) + 0x38;
    }
    outgoing_0 = var_r0;
    outgoing_4 = M2C_FIELD(arg0, s32 *, 0x24D0);
    outgoing_8 = M2C_FIELD(arg0, s32 *, 0x24D4);
    outgoing_c = 0;
    AttachSpriteWidgetWithCallbacks(((u8 *)arg0) + 0x2B8C, ((u8 *)arg0) + 0x2C74, &target_022007e8, 0xA, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    var_r0_2 = arg0;
    if (arg0 != NULL) {
        var_r0_2 = ((u8 *)arg0) + 0x38;
    }
    outgoing_0 = var_r0_2;
    outgoing_4 = M2C_FIELD(arg0, s32 *, 0x24D0);
    outgoing_8 = M2C_FIELD(arg0, s32 *, 0x24D4);
    outgoing_c = 0;
    AttachSpriteWidgetWithCallbacks(((u8 *)arg0) + 0x3AFC, ((u8 *)arg0) + 0x3BE4, &target_02200368, 9, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    var_r0_3 = arg0;
    if (arg0 != NULL) {
        var_r0_3 = ((u8 *)arg0) + 0x38;
    }
    outgoing_0 = var_r0_3;
    outgoing_4 = M2C_FIELD(arg0, s32 *, 0x24D0);
    outgoing_8 = M2C_FIELD(arg0, s32 *, 0x24D4);
    outgoing_c = 0;
    AttachSpriteWidgetWithCallbacks(((u8 *)arg0) + 0x48F8, ((u8 *)arg0) + 0x49E0, &target_021ffe28, 5, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    var_r0_4 = arg0;
    if (arg0 != NULL) {
        var_r0_4 = ((u8 *)arg0) + 0x38;
    }
    outgoing_0 = var_r0_4;
    outgoing_4 = M2C_FIELD(arg0, s32 *, 0x24D0);
    outgoing_8 = M2C_FIELD(arg0, s32 *, 0x24D4);
    outgoing_c = 0;
    AttachSpriteWidgetWithCallbacks(((u8 *)arg0) + 0x5124, ((u8 *)arg0) + 0x520C, &target_021fff68, 5, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    var_r0_5 = arg0;
    if (arg0 != NULL) {
        var_r0_5 = ((u8 *)arg0) + 0x38;
    }
    outgoing_0 = var_r0_5;
    outgoing_4 = M2C_FIELD(arg0, s32 *, 0x24D0);
    outgoing_8 = M2C_FIELD(arg0, s32 *, 0x24D4);
    outgoing_c = 0;
    AttachSpriteWidgetWithCallbacks(((u8 *)arg0) + 0x5950, ((u8 *)arg0) + 0x5A38, &target_021ff9a8, 2, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    var_r0_6 = arg0;
    if (arg0 != NULL) {
        var_r0_6 = ((u8 *)arg0) + 0x38;
    }
    outgoing_0 = var_r0_6;
    outgoing_4 = M2C_FIELD(arg0, s32 *, 0x24D0);
    outgoing_8 = M2C_FIELD(arg0, s32 *, 0x24D4);
    outgoing_c = 0;
    AttachSpriteWidgetWithCallbacks(((u8 *)arg0) + 0x5D20, ((u8 *)arg0) + 0x5E08, &target_022000a8, 5, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    var_r0_7 = arg0;
    if (arg0 != NULL) {
        var_r0_7 = ((u8 *)arg0) + 0x38;
    }
    outgoing_0 = var_r0_7;
    outgoing_4 = M2C_FIELD(arg0, s32 *, 0x24D0);
    outgoing_8 = M2C_FIELD(arg0, s32 *, 0x24D4);
    outgoing_c = 0;
    AttachSpriteWidgetToVector(((u8 *)arg0) + 0x8E50, ((u8 *)arg0) + 0x8F28, &target_02204184, 0x20, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    var_r0_8 = arg0;
    if (arg0 != NULL) {
        var_r0_8 = ((u8 *)arg0) + 0x38;
    }
    outgoing_0 = var_r0_8;
    outgoing_4 = M2C_FIELD(arg0, s32 *, 0x24D0);
    outgoing_8 = M2C_FIELD(arg0, s32 *, 0x24D4);
    outgoing_c = 0;
    AttachSpriteWidgetToVector(((u8 *)arg0) + 0xBD28, ((u8 *)arg0) + 0xBE00, &target_02203d04, 0x12, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    var_r0_9 = arg0;
    if (arg0 != NULL) {
        var_r0_9 = ((u8 *)arg0) + 0x38;
    }
    outgoing_0 = var_r0_9;
    outgoing_4 = M2C_FIELD(arg0, s32 *, 0x24E0);
    outgoing_8 = M2C_FIELD(arg0, s32 *, 0x24E4);
    outgoing_c = 0;
    AttachSpriteWidgetToVector(((u8 *)arg0) + 0xD7E0, ((u8 *)arg0) + 0xD8B8, &target_022005a8, 9, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    var_r0_10 = arg0;
    if (arg0 != NULL) {
        var_r0_10 = ((u8 *)arg0) + 0x38;
    }
    outgoing_0 = var_r0_10;
    outgoing_4 = M2C_FIELD(arg0, s32 *, 0x24E0);
    outgoing_8 = M2C_FIELD(arg0, s32 *, 0x24E4);
    outgoing_c = 0;
    AttachSpriteWidgetToVector(((u8 *)arg0) + 0xE5A8, ((u8 *)arg0) + 0xE680, &target_022001e8, 6, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    var_r0_11 = arg0;
    if (arg0 != NULL) {
        var_r0_11 = ((u8 *)arg0) + 0x38;
    }
    outgoing_0 = var_r0_11;
    outgoing_4 = M2C_FIELD(arg0, s32 *, 0x24D0);
    outgoing_8 = M2C_FIELD(arg0, s32 *, 0x24D4);
    outgoing_c = 0;
    AttachSpriteWidgetToVector(((u8 *)arg0) + 0x115D8, ((u8 *)arg0) + 0x116B0, &target_0220328c, 3, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    var_r0_12 = arg0;
    if (arg0 != NULL) {
        var_r0_12 = ((u8 *)arg0) + 0x38;
    }
    outgoing_0 = var_r0_12;
    outgoing_4 = M2C_FIELD(arg0, s32 *, 0x24D0);
    outgoing_8 = M2C_FIELD(arg0, s32 *, 0x24D4);
    outgoing_c = 0;
    AttachSpriteWidgetToVector(((u8 *)arg0) + 0x11B00, ((u8 *)arg0) + 0x11BD8, &target_02203944, 0xF, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    var_r0_13 = arg0;
    if (arg0 != NULL) {
        var_r0_13 = ((u8 *)arg0) + 0x38;
    }
    outgoing_0 = var_r0_13;
    outgoing_4 = M2C_FIELD(arg0, s32 *, 0x24D0);
    outgoing_8 = M2C_FIELD(arg0, s32 *, 0x24D4);
    outgoing_c = 0;
    AttachSpriteWidgetToVector(((u8 *)arg0) + 0x13168, ((u8 *)arg0) + 0x13240, &target_02203704, 9, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    var_r0_14 = arg0;
    if (arg0 != NULL) {
        var_r0_14 = ((u8 *)arg0) + 0x38;
    }
    outgoing_0 = var_r0_14;
    outgoing_4 = M2C_FIELD(arg0, s32 *, 0x24D0);
    outgoing_8 = M2C_FIELD(arg0, s32 *, 0x24D4);
    outgoing_c = 0;
    AttachSpriteWidgetToVector(((u8 *)arg0) + 0x13F30, ((u8 *)arg0) + 0x14008, &target_02203544, 7, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    var_r0_15 = arg0;
    if (arg0 != NULL) {
        var_r0_15 = ((u8 *)arg0) + 0x38;
    }
    outgoing_0 = var_r0_15;
    outgoing_4 = M2C_FIELD(arg0, s32 *, 0x24D0);
    outgoing_8 = M2C_FIELD(arg0, s32 *, 0x24D4);
    var_r4 = 0;
    outgoing_c = 0;
    AttachSpriteWidgetToVector(((u8 *)arg0) + 0x14A18, ((u8 *)arg0) + 0x14AF0, &TransitionEditorMode, 0x25, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    do {
        SetControlOffsetY((void *) ((var_r4 * 0x174) + (s32) (((u8 *)arg0) + 0x2C74)), 0x20);
        var_r4 += 1;
    } while (var_r4 < 0xA);
    var_r1_4 = arg0;
    sp120 = M2C_FIELD(&target_02202600, s32 *, 0x3CC) - 0x70;
    sp11C = M2C_FIELD(&target_02202600, s32 *, 0x3C8);
    if (arg0 != NULL) {
        var_r1_4 = ((u8 *)arg0) + 0x38;
    }
    SetWidgetHandler(((u8 *)arg0) + 0x2B8C, var_r1_4, sp11C, sp120);
    SetControlOffsetY(((u8 *)arg0) + 0x2B8C, 0x20);
    var_r1_5 = arg0;
    sp118 = M2C_FIELD(&target_02202600, s32 *, 0xEC) - 0x70;
    sp114 = M2C_FIELD(&target_02202600, s32 *, 0xE8);
    if (arg0 != NULL) {
        var_r1_5 = ((u8 *)arg0) + 0x38;
    }
    SetWidgetHandler(((u8 *)arg0) + 0x3AFC, var_r1_5, sp114, sp118);
    SetWidgetPositionY((s32) (((u8 *)arg0) + 0x3AFC), 0x20);
    var_r1_6 = arg0;
    sp110 = M2C_FIELD(&target_02202600, s32 *, 0x104) - 0x70;
    sp10C = M2C_FIELD(&target_02202600, s32 *, 0x100);
    if (arg0 != NULL) {
        var_r1_6 = ((u8 *)arg0) + 0x38;
    }
    SetWidgetHandler(((u8 *)arg0) + 0x48F8, var_r1_6, sp10C, sp110);
    SetWidgetPositionY((s32) (((u8 *)arg0) + 0x48F8), 0x20);
    var_r1_7 = 1;
    if ((target_021a2c94 != 2) && (target_021a2c94 != 5)) {
        var_r1_7 = 0;
    }
    SetControlVisibility(((u8 *)arg0) + 0x4FB0, var_r1_7);
    var_r1_8 = arg0;
    sp108 = M2C_FIELD(&target_02202600, s32 *, 0x40C) - 0x70;
    sp104 = M2C_FIELD(&target_02202600, s32 *, 0x408);
    if (arg0 != NULL) {
        var_r1_8 = ((u8 *)arg0) + 0x38;
    }
    SetWidgetHandler(((u8 *)arg0) + 0x5124, var_r1_8, sp104, sp108);
    SetWidgetPositionY((s32) (((u8 *)arg0) + 0x5124), 0x20);
    var_r1_9 = arg0;
    spFC = M2C_FIELD(&target_02202600, s32 *, 0x380);
    sp100 = M2C_FIELD(&target_02202600, s32 *, 0x384) - 0x70;
    if (arg0 != NULL) {
        var_r1_9 = ((u8 *)arg0) + 0x38;
    }
    SetWidgetHandler(((u8 *)arg0) + 0x5950, var_r1_9, spFC, sp100);
    StartSlideInVertical((s32) (((u8 *)arg0) + 0x5950), 0x20);
    SetScrollY(((u8 *)arg0) + 0x5A38, 0x20);
    SetScrollY(((u8 *)arg0) + 0x5BAC, 0x20);
    var_r1_10 = arg0;
    spF8 = M2C_FIELD(&target_02202600, s32 *, 0x35C) - 0x70;
    spF4 = M2C_FIELD(&target_02202600, s32 *, 0x358);
    if (arg0 != NULL) {
        var_r1_10 = ((u8 *)arg0) + 0x38;
    }
    SetWidgetHandler(((u8 *)arg0) + 0x5D20, var_r1_10, spF4, spF8);
    StartSlideInVertical((s32) (((u8 *)arg0) + 0x5D20), 0x20);
    var_r8 = 0;
    temp_r7 = ((u8 *)arg0) + 0x6634;
    do {
        SetSpriteAnimParams((void *) ((var_r8 * 0x174) + (s32) temp_r7), M2C_FIELD(arg0, s32 *, 0x24D0), M2C_FIELD(arg0, s32 *, 0x24D4), 0);
        temp_r6 = var_r8 * 0x174;
        temp_r0_3 = (void **)(((u8 *)temp_r7) + temp_r6);
        var_r2_2 = arg0;
        if (arg0 != NULL) {
            var_r2_2 = ((u8 *)arg0) + 0x38;
        }
        M2C_FIELD(*temp_r0_3, M2C_UNK (**)(void **, void *, void *), 0x38)(temp_r0_3, (u8 *)&target_02200d28 + (var_r8 << 6), var_r2_2);
        outgoing_0 = 0;
        AttachWidgetWithCallbacks((s32) (((u8 *)arg0) + 0x654C), ((u8 *)temp_r7) + temp_r6, (s32 *)1, 1, (u8) outgoing_0);
        var_r8 += 1;
    } while (var_r8 < 0xE);
    var_r1_11 = arg0;
    spF0 = M2C_FIELD(&target_02202600, s32 *, 0x354) - 0x70;
    spEC = M2C_FIELD(&target_02202600, s32 *, 0x350);
    if (arg0 != NULL) {
        var_r1_11 = ((u8 *)arg0) + 0x38;
    }
    SetWidgetHandler(((u8 *)arg0) + 0x654C, var_r1_11, spEC, spF0);
    M2C_FIELD(arg0, s8 *, 0x6626) = 1;
    M2C_FIELD(arg0, s16 *, 0x6560) = 0x80;
    M2C_FIELD(arg0, s16 *, 0x6562) = 0x10;
    M2C_FIELD(arg0, s16 *, 0x6566) = 0x72;
    M2C_FIELD(arg0, s16 *, 0x6568) = 0xA;
    SetScrollY(((u8 *)arg0) + 0x654C, 0x20);
    SetSpriteAnimParams(((u8 *)arg0) + 0x7A8C, M2C_FIELD(arg0, s32 *, 0x24D0), M2C_FIELD(arg0, s32 *, 0x24D4), 0);
    SetSpriteAnimationIndex(((u8 *)arg0) + 0x7B54, 0x6C);
    SetScrollY(((u8 *)arg0) + 0x7A8C, 0x20);
    var_r8_2 = 0;
    temp_r7_2 = ((u8 *)arg0) + 0x7CE4;
    do {
        SetSpriteAnimParams((void *) ((var_r8_2 * 0x174) + (s32) temp_r7_2), M2C_FIELD(arg0, s32 *, 0x24D0), M2C_FIELD(arg0, s32 *, 0x24D4), 0);
        temp_r6_2 = var_r8_2 * 0x174;
        temp_r0_4 = (void **)(((u8 *)temp_r7_2) + temp_r6_2);
        var_r2_3 = arg0;
        if (arg0 != NULL) {
            var_r2_3 = ((u8 *)arg0) + 0x38;
        }
        M2C_FIELD(*temp_r0_4, M2C_UNK (**)(void **, void *, void *), 0x38)(temp_r0_4, (u8 *)&target_02200a68 + (var_r8_2 << 6), var_r2_3);
        outgoing_0 = 0;
        AttachWidgetWithCallbacks((s32) (((u8 *)arg0) + 0x7BFC), ((u8 *)temp_r7_2) + temp_r6_2, (s32 *)1, 1, (u8) outgoing_0);
        var_r8_2 += 1;
    } while (var_r8_2 < 0xB);
    var_r1_12 = arg0;
    spE8 = M2C_FIELD(&target_02202600, s32 *, 0x34C) - 0x70;
    spE4 = M2C_FIELD(&target_02202600, s32 *, 0x348);
    if (arg0 != NULL) {
        var_r1_12 = ((u8 *)arg0) + 0x38;
    }
    SetWidgetHandler(((u8 *)arg0) + 0x7BFC, var_r1_12, spE4, spE8);
    M2C_FIELD(arg0, s8 *, 0x7CD6) = 1;
    M2C_FIELD(arg0, s16 *, 0x7C10) = 0x80;
    M2C_FIELD(arg0, s16 *, 0x7C12) = 0x10;
    M2C_FIELD(arg0, s16 *, 0x7C16) = 0x72;
    M2C_FIELD(arg0, s16 *, 0x7C18) = 0xA;
    StartSlideInVertical((s32) (((u8 *)arg0) + 0x7BFC), 0x20);
    SetSpriteAnimParams(((u8 *)arg0) + 0x8CE0, M2C_FIELD(arg0, s32 *, 0x24D0), M2C_FIELD(arg0, s32 *, 0x24D4), 0);
    SetSpriteAnimationIndex(((u8 *)arg0) + 0x8DA8, 0x6D);
    StartSlideInVertical((s32) (((u8 *)arg0) + 0x8CE0), 0x20);
    StartSlideInDiagonal((s32) (((u8 *)arg0) + 0x8F28), 0x20);
    SetScrollXY(((u8 *)arg0) + 0x9098, 0x20);
    StartSlideInDiagonal((s32) (((u8 *)arg0) + 0x9208), 0x20);
    StartSlideInDiagonal((s32) (((u8 *)arg0) + 0x9378), 0x20);
    SetBgScrollY((s32) (((u8 *)arg0) + 0xAD58), 0x20);
    SetControlOffsetYAndRefresh((s32) (((u8 *)arg0) + 0x9658), 0x20);
    SetControlOffsetYAndRefresh((s32) (((u8 *)arg0) + 0xB1A8), 0x20);
    SetBgScrollY((s32) (((u8 *)arg0) + 0xAA78), 0x20);
    SetControlOffsetX(((u8 *)arg0) + 0xABE8, 0x20);
    StartSlideInVertical((s32) (((u8 *)arg0) + 0x97C8), 0x20);
    StartSlideInVertical((s32) (((u8 *)arg0) + 0x9938), 0x20);
    StartSlideInVertical((s32) (((u8 *)arg0) + 0x9AA8), 0x20);
    StartSlideInVertical((s32) (((u8 *)arg0) + 0x9C18), 0x20);
    StartSlideInVertical((s32) (((u8 *)arg0) + 0x9D88), 0x20);
    StartSlideInVertical((s32) (((u8 *)arg0) + 0x9EF8), 0x20);
    StartSlideInVertical((s32) (((u8 *)arg0) + 0xA068), 0x20);
    StartSlideInVertical((s32) (((u8 *)arg0) + 0xA1D8), 0x20);
    StartSlideInVertical((s32) (((u8 *)arg0) + 0xA348), 0x20);
    StartSlideInVertical((s32) (((u8 *)arg0) + 0xA4B8), 0x20);
    SetControlOffsetYAndRefresh((s32) (((u8 *)arg0) + 0xA628), 0x20);
    SetControlOffsetYAndRefresh((s32) (((u8 *)arg0) + 0xA798), 0x20);
    SetControlOffsetYAndRefresh((s32) (((u8 *)arg0) + 0xA908), 0x20);
    spDC = M2C_FIELD(&target_02202600, s32 *, 0x340);
    temp_r2 = M2C_FIELD(&target_02202600, s32 *, 0x344) - 0x70;
    M2C_FIELD(arg0, s32 *, 0xAB14) = (s32) M2C_FIELD(&target_02202600, s32 *, 0x340);
    M2C_FIELD(arg0, s32 *, 0xAB18) = temp_r2;
    spE0 = temp_r2;
    spD4 = M2C_FIELD(&target_02202600, s32 *, 0x338);
    temp_r2_2 = M2C_FIELD(&target_02202600, s32 *, 0x33C) - 0x70;
    M2C_FIELD(arg0, s32 *, 0xAC84) = (s32) M2C_FIELD(&target_02202600, s32 *, 0x338);
    M2C_FIELD(arg0, s32 *, 0xAC88) = temp_r2_2;
    spD8 = temp_r2_2;
    temp_r2_3 = M2C_FIELD(&target_02202600, s32 *, 0x334) - 0x70;
    M2C_FIELD(arg0, s32 *, 0xB524) = (s32) M2C_FIELD(&target_02202600, s32 *, 0x330);
    M2C_FIELD(arg0, s32 *, 0xB528) = temp_r2_3;
    spD0 = temp_r2_3;
    spCC = M2C_FIELD(&target_02202600, s32 *, 0x330);
    temp_r1 = M2C_FIELD(&target_02202600, s32 *, 0x32C) - 0x70;
    M2C_FIELD(arg0, s32 *, 0xB694) = (s32) M2C_FIELD(&target_02202600, s32 *, 0x328);
    M2C_FIELD(arg0, s32 *, 0xB698) = temp_r1;
    spC8 = temp_r1;
    spC4 = M2C_FIELD(&target_02202600, s32 *, 0x328);
    SetControlOffsetX(((u8 *)arg0) + 0xAEC8, 0x20);
    SetControlOffsetX(((u8 *)arg0) + 0xB038, 0x20);
    SetEntryAnimation(((u8 *)arg0) + 0xB038, 1, 0);
    if (temp_r0 != 0) {
        M2C_FIELD(arg0, s8 *, 0x23E55) = 1;
    }
    var_r6 = 0;
    do {
        temp_r7_3 = (var_r6 * 0x170) + (s32) (((u8 *)arg0) + 0xBE00);
        UpdateAnimationTimer(temp_r7_3 + 0x24);
        outgoing_0 = 0;
        outgoing_4 = 4;
        StartWidgetMotionDefault(temp_r7_3 + 0x24, 0U, -1, 0x58, (s32) outgoing_0, outgoing_4);
        outgoing_0 = 0;
        outgoing_4 = 0;
        StartWidgetMotionDefault(temp_r7_3 + 0x24, 8U, -1, 0, (s32) outgoing_0, outgoing_4);
        var_r6 += 1;
    } while (var_r6 < 2);
    temp_r4 = M2C_FIELD(&target_02202600, s32 *, 0x324) - 0x70;
    M2C_FIELD(arg0, s32 *, 0xCFDC) = (s32) M2C_FIELD(&target_02202600, s32 *, 0x320);
    M2C_FIELD(arg0, s32 *, 0xCFE0) = temp_r4;
    spBC = M2C_FIELD(&target_02202600, s32 *, 0x320);
    temp_r0_5 = M2C_FIELD(&target_02202600, s32 *, 0x31C) - 0x70;
    M2C_FIELD(arg0, s32 *, 0xD14C) = (s32) M2C_FIELD(&target_02202600, s32 *, 0x318);
    spC0 = temp_r4;
    spB4 = M2C_FIELD(&target_02202600, s32 *, 0x318);
    spB8 = temp_r0_5;
    M2C_FIELD(arg0, s32 *, 0xD150) = temp_r0_5;
    var_r7 = 0xE;
    do {
        SetControlVisibility((void *) ((var_r7 * 0x170) + (s32) (((u8 *)arg0) + 0xBE00)), 0);
        var_r7 += 1;
    } while (var_r7 <= 0x11);
    M2C_FIELD(arg0, u8 *, 0xE5C8) = (u8) (M2C_FIELD(arg0, u8 *, 0xE5C8) & ~0x20);
    if ((target_021a2c94 == 1) || (temp_r0 != 0)) {
        var_r4_2 = 1;
    } else {
        var_r4_2 = 0;
    }
    SetControlVisibility(((u8 *)arg0) + 0xE7F0, var_r4_2);
    SetControlVisibility(((u8 *)arg0) + 0xE960, var_r4_2);
    SetEntryAnimation(((u8 *)arg0) + 0xEDB0, 0, target_021a2c24);
    var_r2_4 = 1;
    if ((target_021a2c94 != 2) && (target_021a2c94 != 5)) {
        var_r2_4 = 0;
    }
    SetEntryAnimation(((u8 *)arg0) + 0xE680, 0, var_r2_4);
    var_r3 = arg0;
    spAC = M2C_FIELD(&target_02202600, s32 *, 0x310);
    spB0 = M2C_FIELD(&target_02202600, s32 *, 0x314) - 0x70;
    outgoing_0 = (void *)spAC;
    if (arg0 != NULL) {
        var_r3 = ((u8 *)arg0) + 0x38;
    }
    outgoing_4 = spB0;
    StartSlideInFromLeft(((u8 *)arg0) + 0xDE78, 0x20, 8U, (s32) var_r3, (s32) outgoing_0, outgoing_4);
    outgoing_0 = (void *)(M2C_FIELD(&target_020bfc00, s32 *, 0));
    var_r3_2 = arg0;
    if (arg0 != NULL) {
        var_r3_2 = ((u8 *)arg0) + 0x38;
    }
    outgoing_4 = M2C_FIELD(&target_020bfc00, s32 *, 4);
    StartSlideInFromLeft(((u8 *)arg0) + 0xDFE8, 0x20, 8U, (s32) var_r3_2, (s32) outgoing_0, outgoing_4);
    var_r3_3 = arg0;
    if (arg0 != NULL) {
        var_r3_3 = ((u8 *)arg0) + 0x38;
    }
    outgoing_0 = (void *)(M2C_FIELD(&target_020bfc00, s32 *, 0));
    outgoing_4 = M2C_FIELD(&target_020bfc00, s32 *, 4);
    StartSlideInFromLeft(((u8 *)arg0) + 0xDA28, 0x20, 8U, (s32) var_r3_3, (s32) outgoing_0, outgoing_4);
    ClearFlagAndRefresh_0200d49c(((u8 *)arg0) + 0xDA4C);
    SetControlVisibility(((u8 *)arg0) + 0xE158, 0);
    SetControlVisibility(((u8 *)arg0) + 0x115D8, 0);
    M2C_FIELD(arg0, u16 *, 0x1315C) = (u16) ((M2C_FIELD(arg0, u16 *, 0x1315C) & ~0xC00) | 0xC00);
    SetControlVisibility(((u8 *)arg0) + 0x11B00, 0);
    SetControlVisibility(((u8 *)arg0) + 0x13168, 0);
    M2C_FIELD(arg0, u8 *, 0x13D2F) = (u8) ((M2C_FIELD(arg0, u8 *, 0x13D2F) & ~1) | 1);
    SetWidgetSpritePriority(((u8 *)arg0) + 0x13D18);
    temp_r4_2 = ((u8 *)arg0) + 0x13DC0;
    M2C_FIELD(arg0, u16 *, 0x13C44) = (u16) ((M2C_FIELD(arg0, u16 *, 0x13C44) & ~0xC00) | 0xC00);
    UpdateAnimationTimer(((u8 *)temp_r4_2) + 0x24);
    outgoing_0 = (void *)(-0x28);
    outgoing_4 = 4;
    outgoing_8 = 1;
    StartWidgetMotion((((u8 *)temp_r4_2) + 0x24), 0U, 0x1A5U, -0x50, (s32) outgoing_0, outgoing_4, outgoing_8);
    outgoing_0 = 0;
    outgoing_4 = 0;
    outgoing_8 = 1;
    StartWidgetMotion((((u8 *)temp_r4_2) + 0x24), 0xAU, 0x1A6U, 0, (s32) outgoing_0, outgoing_4, outgoing_8);
    outgoing_0 = 0;
    outgoing_4 = 0;
    outgoing_8 = 1;
    StartWidgetMotion((((u8 *)temp_r4_2) + 0x24), 0xEU, 0x1A6U, 0, (s32) outgoing_0, outgoing_4, outgoing_8);
    outgoing_0 = 0;
    outgoing_4 = 1;
    outgoing_8 = 9;
    StartWidgetMotion((((u8 *)temp_r4_2) + 0x24), 0x10U, 0x1A6U, 0x10, (s32) outgoing_0, outgoing_4, outgoing_8);
    outgoing_0 = 0;
    outgoing_4 = 1;
    outgoing_8 = 9;
    StartWidgetMotion((((u8 *)temp_r4_2) + 0x24), 0x12U, 0x1A6U, 0x20, (s32) outgoing_0, outgoing_4, outgoing_8);
    outgoing_0 = 0;
    outgoing_4 = 1;
    outgoing_8 = 9;
    StartWidgetMotion((((u8 *)temp_r4_2) + 0x24), 0x14U, 0x1A6U, 0x30, (s32) outgoing_0, outgoing_4, outgoing_8);
    outgoing_0 = 0;
    outgoing_4 = 1;
    outgoing_8 = 9;
    StartWidgetMotion((((u8 *)temp_r4_2) + 0x24), 0x16U, 0x1A6U, 0x40, (s32) outgoing_0, outgoing_4, outgoing_8);
    outgoing_0 = 0;
    outgoing_4 = 1;
    outgoing_8 = 9;
    StartWidgetMotion((((u8 *)temp_r4_2) + 0x24), 0x18U, 0x1A6U, 0x50, (s32) outgoing_0, outgoing_4, outgoing_8);
    outgoing_0 = 0;
    outgoing_4 = 1;
    outgoing_8 = 9;
    StartWidgetMotion((((u8 *)temp_r4_2) + 0x24), 0x1AU, 0x1A6U, 0x60, (s32) outgoing_0, outgoing_4, outgoing_8);
    outgoing_0 = 0;
    outgoing_4 = 1;
    outgoing_8 = 9;
    StartWidgetMotion((((u8 *)temp_r4_2) + 0x24), 0x1CU, 0x1A6U, 0x70, (s32) outgoing_0, outgoing_4, outgoing_8);
    outgoing_0 = 0;
    outgoing_4 = 1;
    outgoing_8 = 9;
    StartWidgetMotion((((u8 *)temp_r4_2) + 0x24), 0x1EU, 0x1A6U, 0x80, (s32) outgoing_0, outgoing_4, outgoing_8);
    outgoing_0 = 0;
    outgoing_4 = 1;
    outgoing_8 = 9;
    StartWidgetMotion((((u8 *)temp_r4_2) + 0x24), 0x20U, 0x1A6U, 0x90, (s32) outgoing_0, outgoing_4, outgoing_8);
    outgoing_0 = 0;
    outgoing_4 = 1;
    outgoing_8 = 9;
    StartWidgetMotion((((u8 *)temp_r4_2) + 0x24), 0x22U, 0x1A6U, 0xA0, (s32) outgoing_0, outgoing_4, outgoing_8);
    outgoing_0 = 0;
    outgoing_4 = 1;
    outgoing_8 = 9;
    StartWidgetMotion((((u8 *)temp_r4_2) + 0x24), 0x24U, 0x1A6U, 0xA0, (s32) outgoing_0, outgoing_4, outgoing_8);
    outgoing_0 = 0;
    outgoing_4 = 2;
    outgoing_8 = 1;
    StartWidgetMotion((((u8 *)temp_r4_2) + 0x24), 0x26U, 0x1A5U, 0xA0, (s32) outgoing_0, outgoing_4, outgoing_8);
    outgoing_0 = (void *)(-0x28);
    outgoing_4 = 0;
    outgoing_8 = 1;
    StartWidgetMotion((((u8 *)temp_r4_2) + 0x24), 0x30U, 0x1A5U, 0xF0, (s32) outgoing_0, outgoing_4, outgoing_8);
    SetControlVisibility(((u8 *)arg0) + 0x13F30, 0);
    M2C_FIELD(arg0, u16 *, 0x1489C) = (u16) ((M2C_FIELD(arg0, u16 *, 0x1489C) & ~0xC00) | 0xC00);
    SetControlVisibility(((u8 *)arg0) + 0x14A18, 0);
    SetControlVisibility(((u8 *)arg0) + 0x18020, 0);
    SetControlVisibility(((u8 *)arg0) + 0x19CC8, 0);
    var_r6_2 = 0;
    M2C_FIELD(arg0, u8 *, 0x18041) = (u8) ((M2C_FIELD(arg0, u8 *, 0x18041) & ~1) | 1);
    sp2C = ((u8 *)arg0) + 0x19598;
    sp30 = ((u8 *)arg0) + 0x1A100;
    sp58 = ((u8 *)arg0) + 0x20;
    sp68 = 0x18B84;
    sp64 = 0x19144;
    sp38 = ((u8 *)arg0) + 0x1AC80;
    sp3C = ((u8 *)arg0) + 0x1B240;
    sp5C = ((u8 *)arg0) + 0xC8;
    sp24 = ((u8 *)arg0) + 0x18458;
    sp34 = ((u8 *)arg0) + 0x1A6C0;
    temp_r10 = ((u8 *)arg0) + 0x19DA0;
    sp28 = ((u8 *)arg0) + 0x18A18;
    temp_r11 = ((u8 *)arg0) + 0x18FD8;
    temp_r5 = ((u8 *)arg0) + 0x180F8;
    sp60 = 0x19704;
    do {
        temp_r7_4 = var_r6_2 * 0x170;
        temp_r0_6 = ((u8 *)sp24) + temp_r7_4;
        sp20 = temp_r0_6;
        SetSpriteAnimParams(temp_r0_6, M2C_FIELD(arg0, s32 *, 0x24E0), M2C_FIELD(arg0, s32 *, 0x24E4), 0);
        SetSpriteAnimationIndex(((u8 *)temp_r0_6) + 0xC8, 0x66);
        temp_r8 = ((u8 *)arg0) + temp_r7_4;
        M2C_FIELD(temp_r8, s16 *, 0x185C4) = 0x28;
        temp_r0_7 = ((u8 *)sp28) + temp_r7_4;
        sp1C = temp_r0_7;
        SetSpriteAnimParams(temp_r0_7, M2C_FIELD(arg0, s32 *, 0x24E0), M2C_FIELD(arg0, s32 *, 0x24E4), 0);
        SetSpriteAnimationIndex(((u8 *)temp_r0_7) + 0xC8, (s16) (var_r6_2 + 0x99));
        *(s16 *)(((u8 *)temp_r8) + sp68) = 0x28;
        SetSpriteAnimParams(((u8 *)temp_r11) + temp_r7_4, M2C_FIELD(arg0, s32 *, 0x24E0), M2C_FIELD(arg0, s32 *, 0x24E4), 0);
        *(s16 *)(((u8 *)temp_r8) + sp64) = 0x28;
        SetSpriteAnimParams(((u8 *)sp2C) + temp_r7_4, M2C_FIELD(arg0, s32 *, 0x24E0), M2C_FIELD(arg0, s32 *, 0x24E4), 0);
        *(s16 *)(((u8 *)temp_r8) + sp60) = 0x28;
        temp_r8_2 = var_r6_2 * 0xD8;
        AttachChildToVector_02010eb0(((u8 *)temp_r5) + temp_r8_2, sp20);
        AttachChildToVector_02010eb0(((u8 *)temp_r5) + temp_r8_2, ((u8 *)temp_r11) + temp_r7_4);
        AttachChildToVector_02010eb0(((u8 *)temp_r5) + temp_r8_2, sp1C);
        AttachChildToVector_02010eb0(((u8 *)temp_r5) + temp_r8_2, ((u8 *)sp2C) + temp_r7_4);
        AttachChildToVector_02010eb0(((u8 *)sp58) + 0x18000, ((u8 *)temp_r5) + temp_r8_2);
        temp_r0_8 = ((u8 *)sp30) + temp_r7_4;
        sp18 = temp_r0_8;
        SetSpriteAnimParams(temp_r0_8, M2C_FIELD(arg0, s32 *, 0x24D0), M2C_FIELD(arg0, s32 *, 0x24D4), 0);
        SetSpriteAnimationIndex(((u8 *)temp_r0_8) + 0xC8, 0x66);
        temp_r0_9 = ((u8 *)sp34) + temp_r7_4;
        sp14 = temp_r0_9;
        SetSpriteAnimParams(temp_r0_9, M2C_FIELD(arg0, s32 *, 0x24D0), M2C_FIELD(arg0, s32 *, 0x24D4), 0);
        SetSpriteAnimationIndex(((u8 *)temp_r0_9) + 0xC8, (s16) (var_r6_2 + 0x99));
        SetSpriteAnimParams(((u8 *)sp38) + temp_r7_4, M2C_FIELD(arg0, s32 *, 0x24D0), M2C_FIELD(arg0, s32 *, 0x24D4), 0);
        SetSpriteAnimParams(((u8 *)sp3C) + temp_r7_4, M2C_FIELD(arg0, s32 *, 0x24D0), M2C_FIELD(arg0, s32 *, 0x24D4), 0);
        AttachChildToVector_02010eb0(((u8 *)temp_r10) + temp_r8_2, sp18);
        AttachChildToVector_02010eb0(((u8 *)temp_r10) + temp_r8_2, ((u8 *)sp38) + temp_r7_4);
        AttachChildToVector_02010eb0(((u8 *)temp_r10) + temp_r8_2, sp14);
        AttachChildToVector_02010eb0(((u8 *)temp_r10) + temp_r8_2, ((u8 *)sp3C) + temp_r7_4);
        temp_r3 = ((u8 *)arg0) + temp_r8_2;
        temp_r1_2 = M2C_FIELD(&target_02202600, s32 *, 0x30C) - 0x70;
        M2C_FIELD(temp_r3, s32 *, 0x19E0C) = (s32) M2C_FIELD(&target_02202600, s32 *, 0x308);
        M2C_FIELD(temp_r3, s32 *, 0x19E10) = temp_r1_2;
        spA8 = temp_r1_2;
        var_r1_13 = arg0;
        M2C_FIELD(temp_r3, s8 *, 0x19E5C) = var_r6_2;
        if (arg0 != NULL) {
            var_r1_13 = ((u8 *)arg0) + 0x38;
        }
        M2C_FIELD(temp_r3, void **, 0x19DF8) = var_r1_13;
        spA4 = M2C_FIELD(&target_02202600, s32 *, 0x308);
        AttachChildToVector_02010eb0(((u8 *)sp5C) + 0x19C00, ((u8 *)temp_r10) + temp_r8_2);
        var_r6_2 += 1;
    } while ((s32) var_r6_2 < 4);
    SetSpriteAnimParams(((u8 *)arg0) + 0x19B58, M2C_FIELD(arg0, s32 *, 0x24E0), M2C_FIELD(arg0, s32 *, 0x24E4), 0);
    SetSpriteAnimationIndex(((u8 *)arg0) + 0x19C20, 0x94);
    M2C_FIELD(arg0, s16 *, 0x19CC4) = 0x28;
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x18020, ((u8 *)arg0) + 0x19B58);
    SetSpriteAnimParams(((u8 *)arg0) + 0x1B800, M2C_FIELD(arg0, s32 *, 0x24D0), M2C_FIELD(arg0, s32 *, 0x24D4), 0);
    SetSpriteAnimationIndex(((u8 *)arg0) + 0x1B8C8, 0x94);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x19CC8, ((u8 *)arg0) + 0x1B800);
    SetBgScrollY((s32) (((u8 *)arg0) + 0x17BD0), 0x30);
    var_r8_3 = 0;
    temp_r7_5 = ((u8 *)arg0) + 0x14AF0;
    do {
        temp_r6_3 = (var_r8_3 + 0x23) * 0x170;
        outgoing_0 = (void *)(4);
        MoveWidgetToAbsolutePosition(((u8 *)temp_r7_5) + temp_r6_3, 0x48, 0, 8U, (u8) outgoing_0);
        SetAnimationActive(((u8 *)temp_r7_5) + temp_r6_3, 1);
        var_r8_3 += 1;
    } while (var_r8_3 < 2);
    var_r2_5 = arg0;
    if (arg0 != NULL) {
        var_r2_5 = ((u8 *)arg0) + 0x38;
    }
    M2C_FIELD(arg0, void **, 0x17F08) = var_r2_5;
    temp_r4_3 = M2C_FIELD(&target_02202600, s32 *, 0x304) - 0x70;
    M2C_FIELD(arg0, s32 *, 0x17F64) = (s32) M2C_FIELD(&target_02202600, s32 *, 0x300);
    M2C_FIELD(arg0, s32 *, 0x17F68) = temp_r4_3;
    sp9C = M2C_FIELD(&target_02202600, s32 *, 0x300);
    spA0 = temp_r4_3;
    SetSpriteAnimParams(((u8 *)arg0) + 0x1C380, M2C_FIELD(arg0, s32 *, 0x24E0), M2C_FIELD(arg0, s32 *, 0x24E4), 0);
    M2C_FIELD(arg0, u16 *, 0x1C4E4) = (u16) ((M2C_FIELD(arg0, u16 *, 0x1C4E4) & ~0xC00) | 0x400);
    SetControlVisibility(((u8 *)arg0) + 0x1C380, 0);
    M2C_FIELD(arg0, s16 *, 0x1C4EC) = 0x18;
    SetSpriteAnimParams(((u8 *)arg0) + 0x1C4F0, M2C_FIELD(arg0, s32 *, 0x24E0), M2C_FIELD(arg0, s32 *, 0x24E4), 0);
    M2C_FIELD(arg0, u16 *, 0x1C654) = (u16) ((M2C_FIELD(arg0, u16 *, 0x1C654) & ~0xC00) | 0x400);
    SetControlVisibility(((u8 *)arg0) + 0x1C4F0, 0);
    M2C_FIELD(arg0, s16 *, 0x1C65C) = 0x28;
    SetCanvasFrameSprites(arg0);
    SetSpriteAnimParams(((u8 *)arg0) + 0x1C660, M2C_FIELD(arg0, s32 *, 0x24D0), M2C_FIELD(arg0, s32 *, 0x24D4), 0);
    SetControlVisibility(((u8 *)arg0) + 0x1C660, 0);
    var_r1_14 = arg0;
    if (arg0 != NULL) {
        var_r1_14 = ((u8 *)arg0) + 0x38;
    }
    M2C_FIELD(arg0, void **, 0x1C6B8) = var_r1_14;
    M2C_FIELD(arg0, s16 *, 0x1C7CC) = 0x38;
    M2C_FIELD(arg0, u8 *, 0x1C680) = (u8) (M2C_FIELD(arg0, u8 *, 0x1C680) | 0x80);
    SetSpriteAnimationIndex(((u8 *)arg0) + 0x1C728, 0x2C);
    M2C_FIELD(arg0, u8 *, 0x1C73F) = (u8) ((M2C_FIELD(arg0, u8 *, 0x1C73F) & ~1) | 1);
    SetWidgetSpritePriority(((u8 *)arg0) + 0x1C728);
    temp_r4_4 = M2C_FIELD(&target_02202600, s32 *, 0x2FC) - 0x70;
    M2C_FIELD(arg0, s32 *, 0x1C704) = (s32) M2C_FIELD(&target_02202600, s32 *, 0x2F8);
    M2C_FIELD(arg0, s32 *, 0x1C708) = temp_r4_4;
    sp94 = M2C_FIELD(&target_02202600, s32 *, 0x2F8);
    sp98 = temp_r4_4;
    SetSpriteAnimParams(((u8 *)arg0) + 0x1C7D0, M2C_FIELD(arg0, s32 *, 0x24D0), M2C_FIELD(arg0, s32 *, 0x24D4), 0);
    SetControlVisibility(((u8 *)arg0) + 0x1C7D0, 0);
    var_r1_15 = arg0;
    if (arg0 != NULL) {
        var_r1_15 = ((u8 *)arg0) + 0x38;
    }
    M2C_FIELD(arg0, void **, 0x1C828) = var_r1_15;
    M2C_FIELD(arg0, s16 *, 0x1C93C) = 0x38;
    M2C_FIELD(arg0, u16 *, 0x1C934) = (u16) ((M2C_FIELD(arg0, u16 *, 0x1C934) & ~0xC00) | 0xC00);
    M2C_FIELD(arg0, u8 *, 0x1C7F0) = (u8) (M2C_FIELD(arg0, u8 *, 0x1C7F0) | 0x80);
    temp_r4_5 = M2C_FIELD(&target_02202600, s32 *, 0x2F4) - 0x70;
    M2C_FIELD(arg0, s32 *, 0x1C884) = (s32) M2C_FIELD(&target_02202600, s32 *, 0x2F0);
    M2C_FIELD(arg0, s32 *, 0x1C888) = temp_r4_5;
    sp8C = M2C_FIELD(&target_02202600, s32 *, 0x2F0);
    sp90 = temp_r4_5;
    SetSpriteAnimParams(((u8 *)arg0) + 0x1C940, M2C_FIELD(arg0, s32 *, 0x24D0), M2C_FIELD(arg0, s32 *, 0x24D4), 0);
    SetControlVisibility(((u8 *)arg0) + 0x1C940, 0);
    M2C_FIELD(arg0, s16 *, 0x1CAAC) = 0x38;
    var_r5 = 0;
    M2C_FIELD(arg0, u8 *, 0x1C960) = (u8) (M2C_FIELD(arg0, u8 *, 0x1C960) | 0x80);
    do {
        temp_r6_4 = var_r5 * 0x170;
        temp_r7_6 = ((u8 *)arg0) + 0x1CAB0 + temp_r6_4;
        if (var_r5 == 0) {
            var_r8_4 = 0x10;
        } else {
            var_r8_4 = 0x20;
        }
        SetSpriteAnimParams(temp_r7_6, M2C_FIELD(arg0, s32 *, 0x24D0), M2C_FIELD(arg0, s32 *, 0x24D4), 0);
        SetControlVisibility(temp_r7_6, 0);
        M2C_FIELD((((u8 *)arg0) + temp_r6_4), s16 *, 0x1CC1C) = (s16) (var_r8_4 | 8);
        var_r5 += 1;
        M2C_FIELD(temp_r7_6, u8 *, 0x20) = (u8) (M2C_FIELD(temp_r7_6, u8 *, 0x20) | 0x80);
    } while (var_r5 < 2);
    sp54 = ((u8 *)arg0) + 0x10A58;
    sp40 = ((u8 *)arg0) + 0xF358;
    sp70 = ((u8 *)arg0) + 0x1C000;
    sp78 = 0x10BC4;
    sp50 = -0xCU;
    sp44 = ((u8 *)arg0) + 0xF918;
    sp48 = ((u8 *)arg0) + 0xFED8;
    sp4C = ((u8 *)arg0) + 0x10498;
    var_r8_5 = 0;
    temp_r5_2 = ((u8 *)arg0) + 0xEFF8;
    sp6C = ((u8 *)arg0) + 0xF20;
    sp74 = 0x10A6E;
    do {
        temp_r6_5 = var_r8_5 * 0x170;
        temp_r10_2 = ((u8 *)sp40) + temp_r6_5;
        SetSpriteAnimParams(temp_r10_2, M2C_FIELD(arg0, s32 *, 0x24E0), M2C_FIELD(arg0, s32 *, 0x24E4), 0);
        SetSpriteAnimationIndex(((u8 *)temp_r10_2) + 0xC8, 0x66);
        M2C_FIELD(temp_r10_2, u16 *, 0x164) = (u16) ((M2C_FIELD(temp_r10_2, u16 *, 0x164) & ~0xC00) | 0xC00);
        M2C_FIELD((((u8 *)arg0) + temp_r6_5), s16 *, 0xF4C4) = 0x28;
        ResetWidgetListFlags(sp124);
        sp124[6] = M2C_FIELD(arg0, s32 *, 0x24D0);
        temp_r0_10 = M2C_FIELD(arg0, s32 *, 0x24D4);
        sp124[7] = temp_r0_10;
        if (temp_r0_10 != 0) {
            ApplyIndexedResourceFrame((s32) sp124);
            SetSpriteAnimationIndex(sp124, 0);
        }
        SetSpriteAnimationIndex(sp124, 0x99);
        temp_r6_6 = var_r8_5 * 0x170;
        temp_r11_2 = ((u8 *)sp44) + temp_r6_6;
        SetSpriteAnimParams(temp_r11_2, M2C_FIELD(arg0, s32 *, 0x24F0), M2C_FIELD(arg0, s32 *, 0x24F4), (s32) (u16) GetSpriteTileNumber(sp124, 0, ((u8 *)arg0) + temp_r6_5 + 0xF400)); /* r2: retail leaves the strh base there; the input scan counts it as read */
        DoNothing_02009ec8();
        SetSpriteAnimationIndex(((u8 *)temp_r11_2) + 0xC8, var_r8_5);
        temp_r7_7 = ((u8 *)arg0) + temp_r6_6;
        M2C_FIELD(temp_r7_7, s16 *, 0xFA84) = 0x28;
        SetSpriteAnimParams(((u8 *)sp48) + temp_r6_6, M2C_FIELD(arg0, s32 *, 0x24E0), M2C_FIELD(arg0, s32 *, 0x24E4), 0);
        M2C_FIELD(temp_r7_7, s16 *, 0x10044) = 0x28;
        temp_r0_11 = ((u8 *)sp4C) + temp_r6_6;
        sp10 = temp_r0_11;
        SetSpriteAnimParams(temp_r0_11, M2C_FIELD(arg0, s32 *, 0x24E0), M2C_FIELD(arg0, s32 *, 0x24E4), 0);
        SetSpriteAnimationIndex(((u8 *)temp_r0_11) + 0xC8, (s16) (var_r8_5 + 0x88));
        M2C_FIELD(temp_r7_7, s16 *, 0x10604) = 0x28;
        SetSpritePosition_021e30a0((u32) temp_r0_11, (u32) (s16) (sp50 - ((M2C_FIELD(sp70, s32 *, 0xD90) + 1) * 8)), sp50);
        temp_r10_3 = var_r8_5 * 0xD8;
        AttachChildToVector_02010eb0(((u8 *)temp_r5_2) + temp_r10_3, temp_r10_2);
        AttachChildToVector_02010eb0(((u8 *)temp_r5_2) + temp_r10_3, ((u8 *)sp48) + temp_r6_6);
        AttachChildToVector_02010eb0(((u8 *)temp_r5_2) + temp_r10_3, temp_r11_2);
        AttachChildToVector_02010eb0(((u8 *)temp_r5_2) + temp_r10_3, sp10);
        AttachChildToVector_02010eb0(((u8 *)sp6C) + 0xE000, ((u8 *)temp_r5_2) + temp_r10_3);
        SetSpriteAnimParams(((u8 *)sp54) + temp_r6_6, M2C_FIELD(arg0, s32 *, 0x24E0), M2C_FIELD(arg0, s32 *, 0x24E4), 0);
        *(s16 *)(((u8 *)temp_r7_7) + sp78) = 0x28;
        M2C_FIELD(temp_r7_7, s16 *, 0x10A6C) = (s16) ((var_r8_5 * 0xB) + 0xA9);
        *(s16 *)(((u8 *)temp_r7_7) + sp74) = 0x7A;
        SetControlVisibility(((u8 *)sp54) + temp_r6_6, 0);
        var_r8_5 += 1;
    } while ((s32) var_r8_5 < 4);
    var_r7_2 = 0;
    do {
        AttachChildToVector_02010eb0(((u8 *)arg0) + 0xEF20, (void *) ((var_r7_2 * 0x170) + (s32) (((u8 *)arg0) + 0x10A58)));
        var_r7_2 += 1;
    } while (var_r7_2 < 4);
    var_r1_16 = arg0;
    if (arg0 != NULL) {
        var_r1_16 = ((u8 *)arg0) + 0x38;
    }
    M2C_FIELD(arg0, void **, 0xEF78) = var_r1_16;
    M2C_FIELD(arg0, u8 *, 0xEF40) = (u8) (M2C_FIELD(arg0, u8 *, 0xEF40) | 0x80);
    SetSpriteAnimParams(((u8 *)arg0) + 0x11018, M2C_FIELD(arg0, s32 *, 0x24E0), M2C_FIELD(arg0, s32 *, 0x24E4), 0);
    M2C_FIELD(arg0, s16 *, 0x11184) = 0x28;
    M2C_FIELD(arg0, s16 *, 0x1102C) = 0xB8;
    M2C_FIELD(arg0, s16 *, 0x1102E) = 0x68;
    SetControlVisibility(((u8 *)arg0) + 0x11018, 0);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0xEF20, ((u8 *)arg0) + 0x11018);
    SetSpriteAnimParams(((u8 *)arg0) + 0x11188, M2C_FIELD(arg0, s32 *, 0x24E0), M2C_FIELD(arg0, s32 *, 0x24E4), 0);
    M2C_FIELD(arg0, s16 *, 0x112F4) = 0x28;
    SetSpriteAnimationIndex(((u8 *)arg0) + 0x11250, 0xCA);
    M2C_FIELD(arg0, s16 *, 0x1119C) = 0x80;
    M2C_FIELD(arg0, s16 *, 0x1119E) = 0x36;
    SetControlVisibility(((u8 *)arg0) + 0x11188, 0);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0xEF20, ((u8 *)arg0) + 0x11188);
    SetSpriteAnimParams(((u8 *)arg0) + 0x112F8, M2C_FIELD(arg0, s32 *, 0x24E0), M2C_FIELD(arg0, s32 *, 0x24E4), 0);
    M2C_FIELD(arg0, s16 *, 0x11464) = 0x28;
    SetSpriteAnimationIndex(((u8 *)arg0) + 0x113C0, 0x94);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0xEF20, ((u8 *)arg0) + 0x112F8);
    SetSpriteAnimParams(((u8 *)arg0) + 0x11468, M2C_FIELD(arg0, s32 *, 0x24E0), M2C_FIELD(arg0, s32 *, 0x24E4), 0);
    M2C_FIELD(arg0, s16 *, 0x115D4) = 0x28;
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0xEF20, ((u8 *)arg0) + 0x11468);
    var_r0_16 = arg0;
    if (arg0 != NULL) {
        var_r0_16 = ((u8 *)arg0) + 0x38;
    }
    M2C_FIELD(arg0, void **, 0x1BE80) = var_r0_16;
    M2C_FIELD(arg0, u8 *, 0x1BE49) = (u8) ((M2C_FIELD(arg0, u8 *, 0x1BE49) & ~1) | 1);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x1B970);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x7BFC);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x654C);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x5D20);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x5950);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x48F8);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x5124);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x3AFC);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x2B8C);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x7A8C);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x8CE0);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x8E50);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0xBD28);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0xD7E0);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x19C);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x115D8);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x11B00);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x13168);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x13F30);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x1C380);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x1C4F0);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x18020);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x19CC8);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x14A18);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x1C660);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x1C7D0);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x1C940);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0xEF20);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0xE5A8);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x1CAB0);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x1CC20);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0xC84);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x1BF04);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0xEDC);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x1BA38);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x1BE28);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x1C074);
    if (CheckScriptSceneReady(((u8 *)arg0) + 0x1C074) != 0) {
        InitSceneScriptControls(arg0);
        HideControlAndRefresh((s32) (((u8 *)arg0) + 0x1BA38));
        var_r1_17 = arg0;
        if (arg0 != NULL) {
            var_r1_17 = ((u8 *)arg0) + 0x38;
        }
        M2C_FIELD(arg0, void **, 0x1BA90) = var_r1_17;
        SetSpriteAnimParams(((u8 *)arg0) + 0x1BF04, M2C_FIELD(arg0, s32 *, 0x24D0), M2C_FIELD(arg0, s32 *, 0x24D4), 0);
        var_r2_6 = arg0;
        if (arg0 != NULL) {
            var_r2_6 = ((u8 *)arg0) + 0x38;
        }
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x1BF04), M2C_UNK (**)(void *, M2C_UNK *, void *), 0x38)(((u8 *)arg0) + 0x1BF04, &ResetChannelIfMode4, var_r2_6);
        SetControlVisibility(((u8 *)arg0) + 0x1BF04, 0);
        M2C_FIELD(arg0, s8 *, 0x1BF1C) = 1;
        outgoing_0 = (void *)(0xBE);
        InitSceneScriptSpriteControl(((u8 *)arg0) + 0x1C074, M2C_FIELD(arg0, s32 *, 0x24D0), M2C_FIELD(arg0, s32 *, 0x24D4), 0, (s32) outgoing_0);
        var_r5_2 = arg0;
        if (arg0 != NULL) {
            var_r5_2 = ((u8 *)arg0) + 0x38;
        }
        M2C_FIELD(arg0, void **, 0x1C0CC) = var_r5_2;
        M2C_FIELD(arg0, void **, 0x1C18C) = (void *) (((u8 *)arg0) + 0x1BE28);
        M2C_FIELD(arg0, void **, 0x1C190) = (void *) (((u8 *)arg0) + 0xEDC);
        M2C_FIELD(arg0, void **, 0x1C194) = (void *) (((u8 *)arg0) + 0x1BF04);
        M2C_FIELD(arg0, void **, 0x1C198) = (void *) (((u8 *)arg0) + 0x1BA38);
        M2C_FIELD(arg0, void **, 0x1C188) = (void *) (((u8 *)arg0) + 0x19C);
        M2C_FIELD(arg0, void **, 0x1C184) = (void *) (((u8 *)arg0) + 0x2B00);
        M2C_FIELD(arg0, s16 *, 0x1C14C) = 0x200;
        sp84 = M2C_FIELD(&target_02202600, s32 *, 0x2E8);
        temp_r3_2 = M2C_FIELD(&target_02202600, s32 *, 0x2EC) - 0x70;
        M2C_FIELD(arg0, s32 *, 0x1C36C) = (s32) M2C_FIELD(&target_02202600, s32 *, 0x2E8);
        M2C_FIELD(arg0, s32 *, 0x1C370) = temp_r3_2;
        sp88 = temp_r3_2;
        temp_r0_12 = M2C_FIELD(&target_02202600, s32 *, 0x2E4) - 0x70;
        M2C_FIELD(arg0, s32 *, 0x1C354) = (s32) M2C_FIELD(&target_02202600, s32 *, 0x2E0);
        sp7C = M2C_FIELD(&target_02202600, s32 *, 0x2E0);
        sp80 = temp_r0_12;
        M2C_FIELD(arg0, s32 *, 0x1C358) = temp_r0_12;
    }
    var_r1_18 = 1;
    if ((target_021a2c94 != 2) && (target_021a2c94 != 5)) {
        var_r1_18 = 0;
    }
    temp_r0_13 = M2C_FIELD(arg0, u32 *, 0x2534);
    if (var_r1_18 != 0) {
        var_r4_3 = 1;
    } else {
        var_r4_3 = 2;
    }
    M2C_FIELD(arg0, s32 *, 0x1DE04) = (s32) (((target_021a2bb4 - (((s32) (temp_r0_13 + (temp_r0_13 >> 0x1F)) >> 1) - var_r4_3)) * 0xE) + target_021a2b78);
    InitCanvasSurface(((u8 *)arg0) + 0x2574, 4, 4U);
    M2C_FIELD(arg0, M2C_UNK **, 0x1DE48) = &target_021ffb28;
    M2C_FIELD(arg0, void **, 0x1DE4C) = (void *) (((u8 *)arg0) + 0x1DE54);
    M2C_FIELD(arg0, s16 *, 0x1DE50) = 0x10;
    M2C_FIELD(arg0, s16 *, 0x1DE52) = 0x10;
    var_r2_7 = 0;
    temp_r1_3 = ((u8 *)arg0) + 0x1DE48;
    do {
        temp_r0_14 = ((u8 *)arg0) + (var_r2_7 << 8);
        M2C_FIELD(temp_r0_14, void **, 0x1CE68) = temp_r1_3;
        var_r2_7 += 1;
        M2C_FIELD(temp_r0_14, void **, 0x1CEE8) = temp_r1_3;
    } while (var_r2_7 < 4);
    M2C_FIELD(arg0, u32 *, 0x1DDF4) = (u32) target_021a2bb4;
    M2C_FIELD(arg0, s8 *, 0x1DDFC) = 0;
    M2C_FIELD(arg0, s32 *, 0x1DE00) = 0;
    PositionGraphicsToolCursor_021f35e0(arg0);
    target_021efc38(arg0, 0x38);
    RenderStampListIcons(arg0, 0, 0, &target_021ffb28); /* r3: retail leftover, counted as read by the input scan */
    if ((target_021a2c94 != 0) && (target_021a2c94 != 3)) {

    } else {
        target_021a2c88 = 0;
    }
    switch (target_021a2c94) {
    default:
        break;
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
        ResetGraphicsCanvasForAssetType(arg0, target_021a2c88, GetGraphicsEditTargetData((u32) arg0, target_021a2c94, target_021a2c88));
        SetupSpriteTileOffset((void *) ((target_021a2c88 * 0xC) + (s32) (((u8 *)arg0) + 0x1CDD4)));
        SetupSpriteTileOffset((void *) ((target_021a2c88 * 0xC) + (s32) (((u8 *)arg0) + 0x1CE04)));
        break;
    case 1:
        var_r7_3 = 0;
        do {
            ResetGraphicsCanvasForAssetType(arg0, var_r7_3, GetGraphicsEditTargetData((u32) arg0, target_021a2c94, var_r7_3));
            SetupSpriteTileOffset((void *) ((var_r7_3 * 0xC) + (s32) (((u8 *)arg0) + 0x1CE04)));
            var_r7_3 += 1;
        } while (var_r7_3 < 4);
        SetupSpriteTileOffset((void *) ((target_021a2c88 * 0xC) + (s32) (((u8 *)arg0) + 0x1CDD4)));
        CopyCanvasLayerBuffer(((u8 *)arg0) + 0x1D8C0, ((u8 *)arg0) + 0x1D240 + (target_021a2c88 << 7));
        break;
    }
    switch (target_021a2c94) {
    case 3:
        LoadGraphicsSelectionRegion(arg0, target_020c0b6c);
        break;
    case 4:
        outgoing_0 = (void *)(target_021a2c88);
        LoadObjectFrameIntoCanvas(arg0, target_020c0b6c, (s32) target_021a2bcc, target_021a2c8c, (u32) outgoing_0);
        break;
    }
    temp_r1_4 = M2C_FIELD(arg0, u32 *, 0x1DD54);
    M2C_FIELD(arg0, s32 *, 0x1DD4C) = (s32) ((s32) (temp_r1_4 + (temp_r1_4 >> 0x1F)) >> 1);
    temp_r1_5 = M2C_FIELD(arg0, u32 *, 0x1DD58);
    M2C_FIELD(arg0, s32 *, 0x1DD50) = (s32) ((s32) (temp_r1_5 + (temp_r1_5 >> 0x1F)) >> 1);
    ClampCanvasScrollAndUpdateArrows(arg0);
    DrawSelectionFrame(arg0);
    target_021f311c(arg0);
    switch (target_021a2c94) {
    default:
        break;
    case 0:
        M2C_FIELD(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), s8 *, 0x34) = 0;
        DrawSpriteText_0203753c((s32) (((u8 *)arg0) + 0xEC40), M2C_FIELD(&target_021cad24, s32 *, 0xB2C) + 0x1C, 0); /* r2 = 0 left from the strb, counted as read */
        break;
    case 1:
        M2C_FIELD(target_021cb850, s8 *, 0x34) = 0;
        DrawSpriteText_0203753c((s32) (((u8 *)arg0) + 0xEC40), ((u8 *)target_021cb850) + 0x1C, 0); /* r2 = 0 left from the strb, counted as read */
        DrawSpriteText_020375f0(((u8 *)arg0) + 0xE960, (s32 *) ClearObjectNameEntry((s32) target_021cb850, target_021a2bcc), ((u8 *)arg0) + 0x960); /* r2: retail address temp, counted as read */
        DrawSelectedObjectName_021f29d0((s32) arg0);
        InitFirstFramePreview(arg0);
        RenderPreviousFrameOnionSkin(arg0);
        UpdateFrameIndicator((s32) arg0);
        UpdateGraphicsToolControls(arg0);
        UpdateGraphicsToolFrame(arg0, 1);
        UpdateFrameAnimationControls(arg0);
        UpdateGraphicsFrameCountButton(arg0);
        UpdateGraphicsMenuObjects(arg0, 1);
        break;
    case 2:
    case 5:
        M2C_FIELD((((u8 *)target_021cb850) + target_021a2c88), s8 *, 0x3100) = 1;
        M2C_FIELD(target_021cb850, s8 *, 0x34) = 0;
        DrawSpriteText_0203753c((s32) (((u8 *)arg0) + 0xEC40), ((u8 *)target_021cb850) + 0x1C, 0); /* r2 = 0 left from the strb, counted as read */
        break;
    case 3:
    case 4:
        M2C_FIELD(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), s8 *, 0x34) = 0;
        DrawSpriteText_0203753c((s32) (((u8 *)arg0) + 0xEC40), M2C_FIELD(&target_021cad24, s32 *, 0xB2C) + 0x1C, 0); /* r2 = 0 left from the strb, counted as read */
        SetSpriteAnimationIndex(((u8 *)arg0) + 0xE8B8, 0xC0);
        DrawSpriteText_020375f0(((u8 *)arg0) + 0xE960, (s32 *) GetMessageString((s32) &target_021a2760, target_021a2bbc), ((u8 *)arg0) + 0x960); /* r2: retail address temp, counted as read */
        break;
    }
    M2C_FIELD(arg0, s16 *, 0x1CD98) = (s16) target_020c0b5c;
    if ((s32) target_020c0b5c >= 5) {
        M2C_FIELD(arg0, s16 *, 0x1CD98) = 1;
    }
    InitializePromptTextLayers(arg0, (s32) GetMessageString((s32) &target_021a2760, *(s32 *)((u8 *)&target_022007f8 + (M2C_FIELD(arg0, s16 *, 0x1CD98) << 6))), 1U, 1);
    if (target_021a2c24 != 3) {
        switch (target_021a2c94) {
        default:
            break;
        case 0:
            SetPromptTextImmediate((s32) arg0, GetMessageString((s32) &target_021a2760, 0xF009E));
            break;
        case 1:
            SetPromptTextImmediate((s32) arg0, GetMessageString((s32) &target_021a2760, 0xF00A1));
            break;
        case 2:
            SetPromptTextImmediate((s32) arg0, GetMessageString((s32) &target_021a2760, 0xF00A0));
            break;
        case 3:
        case 4:
        case 5:
            SetPromptTextImmediate((s32) arg0, GetMessageString((s32) &target_021a2760, 0xF009F));
            break;
        }
    } else {
        ResetPromptText((s32) arg0);
        HideElementAtD4C((s32) arg0);
        InitSceneSubobjectD4C((s32) arg0);
        SetControlVisibility(((u8 *)arg0) + 0xD8B8, 0);
        SetAnimationActive(((u8 *)arg0) + 0xDFE8, 0);
        SeekControlAnimationToEnd(((u8 *)arg0) + 0xDFE8);
    }
    if (CheckGraphicsToolRestriction(arg0) != 0) {
        HideElementAtD4C((s32) arg0);
        InitSceneSubobjectD4C((s32) arg0);
    }
    LoadBgPaletteSlot(0x14, 0);
    LoadBgPaletteSlot(0x15, 0);
    LoadBgPaletteSlot(0x17, 0);
    LoadBgPaletteSlot(0x17, 1);
    LoadBgPaletteSlot(0x24, 0);
    LoadBgPaletteSlot(0x27, 0);
    LoadBgPaletteSlot(0x27, 1);
    SelectNodeEntry(((u8 *)arg0) + 0x2B8C, M2C_FIELD(arg0, s16 *, 0x1CD98));
    SelectNodeEntry(((u8 *)arg0) + 0x3AFC, 0);
    SelectNodeEntry(((u8 *)arg0) + 0x48F8, 0);
    SelectNodeEntry(((u8 *)arg0) + 0x5124, 0);
    SelectNodeEntry(((u8 *)arg0) + 0x5950, 0);
    SelectNodeEntry(((u8 *)arg0) + 0x5D20, 0);
    SelectNodeEntry(((u8 *)arg0) + 0x654C, target_021a2b78);
    SelectNodeEntry(((u8 *)arg0) + 0x7BFC, M2C_FIELD(arg0, s16 *, 0x1DE20));
    RefreshGraphicsCanvasControls(arg0);
    temp_r0_15 = M2C_FIELD(arg0, s16 *, 0x2C62);
    switch (temp_r0_15) {
    default:
        break;
    case 0:
        M2C_FIELD(arg0, M2C_UNK **, 0x1DE48) = &target_021ffa28;
        break;
    case 1:
        M2C_FIELD(arg0, M2C_UNK **, 0x1DE48) = &target_021ffb28;
        break;
    case 2:
        M2C_FIELD(arg0, M2C_UNK **, 0x1DE48) = &target_021ffc28;
        break;
    case 3:
        M2C_FIELD(arg0, M2C_UNK **, 0x1DE48) = &target_021ffd28;
        break;
    case 6:
        M2C_FIELD(arg0, M2C_UNK **, 0x1DE48) = NULL;
        break;
    }
    SetSpriteAnimationIndex(((u8 *)arg0) + 0xD980, *(s16 *)((u8 *)&target_022007f0 + (M2C_FIELD(arg0, s16 *, 0x1CD98) << 6)));
    if (target_021a2c94 == 2) {
        var_r1_19 = 1;
    } else {
        var_r1_19 = 0;
    }
    SetControlVisibility(((u8 *)arg0) + 0xE438, var_r1_19);
    SetEntryAnimation(((u8 *)arg0) + 0xE438, 0, target_021a2c88);
    HideRestrictedGraphicsControls((s32) arg0);
    outgoing_0 = (void *)(1);
    ShowControlWithParams((s32) (((u8 *)arg0) + 0x1BE28), 1, 0x10, 1, (s8) outgoing_0);
    M2C_FIELD(arg0, s32 *, 0x1BEDC) = (s32) M2C_FIELD(&target_020bfc00, s32 *, 0);
    M2C_FIELD(arg0, s32 *, 0x1BEE0) = (s32) M2C_FIELD(&target_020bfc00, s32 *, 4);
    temp_r1_6 = (unsigned char *)(GetMessageString((s32) &target_021a2760, 0xE0022));
    if ((target_021a2c94 != 2) && (target_021a2c94 != 5)) {

    }
    M2C_FIELD(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), s8 *, 0x34) = 0;
    if (strcmp(M2C_FIELD(&target_021cad24, s32 *, 0xB2C) + 0x1C, temp_r1_6) == 0) {
        var_r1_20 = 1;
    } else {
        var_r1_20 = 0;
    }
    M2C_FIELD(arg0, u8 *, 0x1CDC4) = var_r1_20;
    if (var_r1_20 & 0xFF) {
        var_r1_21 = 0x1B;
    } else {
        var_r1_21 = 0x19;
    }
    CheckFileExistsWhenIdle(&target_020ca010, var_r1_21);
    if (IsSceneEnabled() != 0) {
        if (M2C_FIELD(arg0, u8 *, 0x1CDC4) != 0) {
            var_r1_22 = 0x10F;
        } else {
            var_r1_22 = 0x164;
        }
        StartScreenFadeOnce(&target_020ca010, var_r1_22);
    }
    SeekControlAnimationToEnd(((u8 *)arg0) + 0xAEC8);
    SeekControlAnimationToEnd(((u8 *)arg0) + 0xB038);
}

