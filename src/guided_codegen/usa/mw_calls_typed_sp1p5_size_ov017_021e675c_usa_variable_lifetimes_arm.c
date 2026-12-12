/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnGraphicsCanvasTouchDrag ov017_021e675c_usa_variable_lifetimes
#define ApplySpriteOnce target_02005bbc
#define DrawCanvasBrushLine target_02013418
#define GetTouchYRelative_021e5dbc target_021e5dbc
#define GetClampedRowOffsetX target_021f5cd8
#define GetClampedRowOffsetY target_021f5d20
#define ClampGraphicsSelectionX target_021f5d68
#define ClampGraphicsSelectionY target_021f5da8
#define GetGraphicsToolPaletteOffset target_021f5de8
#define GetTouchHistoryEntry target_02005950
#define ResetEditorIdleTimer target_02039d3c
#define CheckGraphicsToolRestriction target_021f5f7c
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define ConstructResourceHandle target_0200138c
#define FreeHeapLocked target_0200274c
#define OperatorDelete_02002878 target_02002878
#define InitSoundHandle target_02005b54
#define DestroySoundHandle target_02005b70
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define ConstructSceneControlBase target_02008c18
#define DestructImageBufferC target_02008c44
#define SetSpriteAnimationIndex target_0200aa2c
#define FreeResourceSlot target_0200c390
#define DestroyMemberAt20 target_0200cd04
#define ConstructWidget_0200dcd0 target_0200dcd0
#define SetControlVisibility target_0200ea20
#define StartSlideInVertical target_0200f5a4
#define ConstructMenuControlBaseB target_0200feb4
#define GetEntryAt target_0201168c
#define ConstructWidgetList_02011758 target_02011758
#define SetEntryAnimation target_02011960
#define InitCallbackWidget target_02011bc0
#define ConstructListControl target_02011f90
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define DestructWidgetBase_02012a18 target_02012a18
#define ConstructMenuWidget target_02012a90
#define FreeImageBufferB target_02012b0c
#define CopyCanvasLayerBuffer target_02012c1c
#define BlitCanvasBrush target_0201308c
#define SampleCanvasBrush target_0201318c
#define ComputeAbsDistanceStep target_02013630
#define SetLineEndpoints_020138d0 target_020138d0
#define FillCanvasRectangle target_02013a84
#define SetLineEndpoints_02013ae8 target_02013ae8
#define InitCanvasShapeBounds target_02014218
#define InitAlternateCanvasShapeBounds target_02014a08
#define CopyCanvasPixelRegion target_02014d5c
#define InitWidgetArray target_0201683c
#define InitPreviewDescriptor target_02016854
#define GetSpriteTileOffsetForEngine target_020168f8
#define ConstructSceneBaseControls target_02035084
#define DestructSceneControlBaseMembers target_0203553c
#define SetPromptTextFromTable target_02037cb4
#define ConstructSceneTextWidget target_02045d24
#define DestroySceneObject target_02045da8
#define InitPromptSprite target_02046ad8
#define DestructTextPanel target_02046c20
#define ConstructArrayElements target_020b5f70
#define DestroyArray target_020b6020
#define ClampInt_021e4664 target_021e4664
#define SetupGraphicsCanvasView target_021e495c
#define SwapWords_021e5de4 target_021e5de4
#define MoveGraphicsToolHighlight target_021e7b9c
#define ClearFieldAndResetCastSprite_021ea254 target_021ea254
#define ClearFieldAndResetCastSprite_021ea334 target_021ea334
#define ClearFieldAndResetCastSprite_021ea418 target_021ea418
#define ClearFieldAndResetCastSprite_021ea4f8 target_021ea4f8
#define BuildRotatedStampImage target_021f0180
#define SaveCanvasUndoSnapshot target_021f1a80
#define CommitCanvasRectFill target_021f1d0c
#define ApplyGraphicsSelection target_021f1dd4
#define PlayGraphicsEditorChangeSound target_021f3434
#define PositionScrollWidget_021f34d0 target_021f34d0
#define PositionGraphicsToolCursor_021f35e0 target_021f35e0
#define PositionGraphicsToolCursor_021f3650 target_021f3650
#define PositionGraphicsToolCursor_021f36b8 target_021f36b8
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define LoadGraphicsEditorBuffers target_021f605c
#define SaveGraphicsEditorRecord_021f61d4 target_021f61d4
#define SnapSelectionRect target_021f6358
#define ConstructDerivedObject target_02011b58
#define DestructWidget_020129c0 target_020129c0
#define RefreshEditorActionFocus target_021ff8c8
#define GetCanvasPixel target_01ff8a38
#define Abs_020a7c48 target_020a7c48
#define IsCanvasPixelDifferentFromColor target_021f50a8
#define DivideRowOffsetX target_021f5c98
#define DivideRowOffsetY target_021f5cb8
#define GetSpriteTileNumber target_0200aa84
#define _s32_div_f target_020b3f68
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 ConstructImageBuffer();
 DestructImageBuffer();
 ConstructResourceHandle();
 FreeHeapLocked();
 OperatorDelete_02002878();
 InitSoundHandle();
 DestroySoundHandle();
 PlaySoundEffect();
 ApplySpriteOnce();
 StopSoundHandle_02005be0();
 ConstructSceneControlBase();
 DestructImageBufferC();
 SetSpriteAnimationIndex();
 FreeResourceSlot();
 DestroyMemberAt20();
 ConstructWidget_0200dcd0();
 SetControlVisibility();
 StartSlideInVertical();
 ConstructMenuControlBaseB();
 GetEntryAt();
 ConstructWidgetList_02011758();
 SetEntryAnimation();
 InitCallbackWidget();
 ConstructListControl();
 DestructWidget_02012898();
 DestructWidgetList_02012908();
 DestructWidgetBase_02012a18();
 ConstructMenuWidget();
 FreeImageBufferB();
 CopyCanvasLayerBuffer();
 BlitCanvasBrush();
 SampleCanvasBrush();
 DrawCanvasBrushLine();
 ComputeAbsDistanceStep();
 SetLineEndpoints_020138d0();
 FillCanvasRectangle();
 SetLineEndpoints_02013ae8();
 InitCanvasShapeBounds();
 InitAlternateCanvasShapeBounds();
 CopyCanvasPixelRegion();
 InitWidgetArray();
 InitPreviewDescriptor();
 GetSpriteTileOffsetForEngine();
 ConstructSceneBaseControls();
 DestructSceneControlBaseMembers();
 SetPromptTextFromTable();
 ResetEditorIdleTimer();
 ConstructSceneTextWidget();
 DestroySceneObject();
 InitPromptSprite();
 DestructTextPanel();
 ConstructArrayElements();
 DestroyArray();
 ClampInt_021e4664();
 SetupGraphicsCanvasView();
 SwapWords_021e5de4();
 target_021e69cc();
 MoveGraphicsToolHighlight();
 ClearFieldAndResetCastSprite_021ea254();
 ClearFieldAndResetCastSprite_021ea334();
 ClearFieldAndResetCastSprite_021ea418();
 ClearFieldAndResetCastSprite_021ea4f8();
 target_021efc38();
 BuildRotatedStampImage();
 target_021f0d50();
 SaveCanvasUndoSnapshot();
 CommitCanvasRectFill();
 ApplyGraphicsSelection();
 PlayGraphicsEditorChangeSound();
 PositionScrollWidget_021f34d0();
 PositionGraphicsToolCursor_021f35e0();
 PositionGraphicsToolCursor_021f3650();
 PositionGraphicsToolCursor_021f36b8();
 FinishGraphicsToolStep_021f4ea4();
 LoadGraphicsEditorBuffers();
 SaveGraphicsEditorRecord_021f61d4();
 SnapSelectionRect();
M2C_UNK ConstructDerivedObject();
M2C_UNK DestructWidget_020129c0();
extern M2C_UNK target_020c975c;
extern M2C_UNK target_020c97d8;
extern M2C_UNK target_021a2760;
extern M2C_UNK RefreshEditorActionFocus;
extern M2C_UNK target_021ffa28;
extern M2C_UNK target_021ffb28;
extern M2C_UNK target_021ffc28;
extern M2C_UNK target_021ffd28;
extern M2C_UNK target_02200a7c;
extern M2C_UNK target_02200d3c;
extern M2C_UNK target_02202600;
extern M2C_UNK target_02202c28;
extern M2C_UNK target_02203358;
extern M2C_UNK target_022033b8;
extern M2C_UNK target_02203428;
extern s16 target_021a2b78;
extern s32 target_021a2bc0;
extern s32 target_021a2c84;
extern s32 target_021a2c88;
extern u32 target_021a2bb4;
extern u32 target_021a2c94;
s16 GetTouchYRelative_021e5dbc();
s32 GetCanvasPixel();
s32 Abs_020a7c48();
s32 IsCanvasPixelDifferentFromColor();
s32 DivideRowOffsetX();
s32 DivideRowOffsetY();
s32 GetClampedRowOffsetX();
s32 GetClampedRowOffsetY();
s32 ClampGraphicsSelectionX();
s32 ClampGraphicsSelectionY();
s32 GetGraphicsToolPaletteOffset();
s32 CheckGraphicsToolRestriction();
u16 * GetTouchHistoryEntry();
u16 GetSpriteTileNumber();
u32 _s32_div_f();

void OnGraphicsCanvasTouchDrag(void *arg0, void *arg1) {
    s16 temp_r0;
    s16 temp_r1;
    s16 temp_r4;

    s32 var_r0;
    s32 var_r4;
    s32 var_r5;
    s32 var_r6;
    s32 var_r9;
    u8 temp_r6;

    if ((CheckGraphicsToolRestriction() == 0) && (M2C_FIELD(arg0, u8 *, 0x1CDA0) != 0)) {
        temp_r6 = M2C_FIELD(arg1, u8 *, 0x1E);
        temp_r4 = M2C_FIELD(arg1, s16 *, 0x10);
        var_r4 = GetClampedRowOffsetX(arg0, (s16) (*GetTouchHistoryEntry(&target_020c97d8, temp_r6 + 1) - temp_r4));
        var_r5 = GetClampedRowOffsetY(arg0, GetTouchYRelative_021e5dbc(arg1, temp_r6 + 1));
        temp_r4 = M2C_FIELD(arg1, s16 *, 0x10);
        var_r6 = GetClampedRowOffsetX(arg0, (s16) (*GetTouchHistoryEntry(&target_020c97d8, temp_r6) - temp_r4));
        var_r9 = GetClampedRowOffsetY(arg0, GetTouchYRelative_021e5dbc(arg1, temp_r6));
        if (M2C_FIELD(&target_020c975c, u8 *, 0x78) != 0) {
            var_r0 = M2C_FIELD(&target_020c975c, s32 *, 0);
        } else {
            var_r0 = 0;
        }
        if (var_r0 & 0x300) {
            var_r4 = ClampGraphicsSelectionX(arg0, (var_r4 + 4) & ~7);
            var_r5 = ClampGraphicsSelectionY(arg0, (var_r5 + 4) & ~7);
            var_r6 = ClampGraphicsSelectionX(arg0, (var_r6 + 4) & ~7);
            var_r9 = ClampGraphicsSelectionY(arg0, (var_r9 + 4) & ~7);
        }
        temp_r1 = M2C_FIELD(arg0, s16 *, 0x2C62);
        switch (temp_r1) {
        default:
            break;
        case 0:
        case 1:
        case 2:
            if (M2C_FIELD(arg0, s32 *, 0x1CD94) == 1) {
                ApplySpriteOnce(arg0 + 0x2B74, (s16) (temp_r1 + 0xB0));
                DrawCanvasBrushLine(arg0 + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7), var_r4, var_r5, var_r6, var_r9, GetGraphicsToolPaletteOffset(arg0));
            }
            break;
        case 9:
            temp_r0 = M2C_FIELD(arg0, s16 *, 0x5DF6);
            if ((temp_r0 != 3) && (temp_r0 != 4)) {
                if (M2C_FIELD(arg0, s32 *, 0x1CD94) == 0x12) {
                    ApplySpriteOnce(arg0 + 0x2B74, 0xA0);
                    DrawCanvasBrushLine(arg0 + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7), var_r4, var_r5, var_r6, var_r9, GetGraphicsToolPaletteOffset(arg0));
                }
            }
            break;
        }
        ResetEditorIdleTimer(arg0);
        target_021e69cc(arg0, arg1);
    }
}
