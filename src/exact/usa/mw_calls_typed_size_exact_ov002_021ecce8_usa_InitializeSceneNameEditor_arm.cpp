/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeSceneNameEditor_021ecce8 ov002_021ecce8_usa_InitializeSceneNameEditor
#define SetControlVisibility target_0200ea20
#define gPalettes target_021a0a6c
#define gBgLayers target_021a0ad0
#define PickRandomMessageFromBank54 target_0203a708
#define LoadTwoResources target_0200136c
#define LoadBackgroundDefault target_02007f08
#define LoadCharacterGraphicsFile target_020088e0
#define LoadScreenTilemap target_02009380
#define SetMenuPanelControlsVisibility target_021e751c
#define MemFill32 target_02095568
#define InitializeNameKeyboardLayout target_0203ac8c
#define OpenTextEditorField target_0203cd4c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetTextEditorModeClamped target_0203b2b8
#define ResetTextEditorState target_0203b330
#define OpenTextInputEditor target_0203b350
#define ShowControlWithParams target_02012198
#define SetWidgetListVisibility target_020116a4
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 gPalettes[], gBgLayers[], target_021f268c[],
    target_021f269c[], target_021f26a8[], target_021f26b8[];
extern MemberCallbackRecord target_021ef7c0[];
void PickRandomMessageFromBank54(), LoadTwoResources(u8 *),
    LoadBackgroundDefault(u8 *, int, u8 *, int), LoadCharacterGraphicsFile(int, u8 *, int, int),
    LoadScreenTilemap(u8 *, u8 *, int, int), SetMenuPanelControlsVisibility(u8 *),
    SetWidgetListVisibility(u8 *, int), MemFill32(int, u8 *, int),
    InitializeNameKeyboardLayout(u8 *, int, int, int, int), OpenTextEditorField(u8 *, int),
    SetSpriteAnimationIndex(u8 *, int), SetControlVisibility(u8 *, int),
    SetTextEditorModeClamped(u8 *, int), ResetTextEditorState(u8 *),
    OpenTextInputEditor(u8 *, u8 *), ShowControlWithParams(u8 *, int, int, int, int);
}

struct Primary {
  char bytes[56];
};
struct Secondary {
  int tag;
};
struct Scene : Primary, Secondary {};
typedef void (Scene::*SceneCallback)();
typedef void (Secondary::*BaseCallback)();

extern "C" void InitializeSceneNameEditor_021ecce8(u8 *s) {
  LoadTwoResources(target_021f268c);
  LoadBackgroundDefault(gPalettes, 20, target_021f269c, 0);
  LoadCharacterGraphicsFile(20, target_021f26a8, 0, 1);
  LoadScreenTilemap(gBgLayers, target_021f26b8, 0, 0);
  SetMenuPanelControlsVisibility(s);
  MemFill32(0, s + 187440, 19);
  *(u8 **)(s + 140860) = (u8 *)static_cast<Secondary *>((Scene *)s);
  InitializeNameKeyboardLayout(s + 140772, 880, 9, 104, 52);
  s[187402] = 0;
  OpenTextEditorField(s + 140772, 1);
  SetSpriteAnimationIndex(s + 185420, *(short *)(s + 187406) = 2);
  SetControlVisibility(s + 140772, 0);
  SetTextEditorModeClamped(s + 140772, 0);
  SetControlVisibility(s + 185220, 0);
  MemberCallbackRecord cb = target_021ef7c0[147];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 187412) = cb;
  SetControlVisibility(s + 140772, 1);
  ResetTextEditorState(s + 140772);
  OpenTextInputEditor(s + 140772, s + 187440);
  *(void (**)())(s + 187436) = PickRandomMessageFromBank54;
  ShowControlWithParams(s + 139404, 1, 16, 1, 1);
  *(MemberCallbackRecord *)(s + 139584) = gNoCallback;
}