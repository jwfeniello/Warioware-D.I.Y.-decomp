/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeSceneNameEditor_021e8b80 ov004_021e8b80_usa_InitializeSceneNameEditor
#define SetControlVisibility target_0200ea20
#define gPalettes target_021a0a6c
#define gBgLayers target_021a0ad0
#define PickRandomMessageFromBank55 target_0203a7c8
#define LoadTwoResources target_0200136c
#define LoadBackgroundDefault target_02007f08
#define LoadCharacterGraphicsFile target_020088e0
#define LoadScreenTilemap target_02009380
#define SetWidgetListVisibility target_020116a4
#define MemFill32 target_02095568
#define InitializeNameKeyboardLayout target_0203ac8c
#define OpenTextEditorField target_0203cd4c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetTextEditorModeClamped target_0203b2b8
#define ResetTextEditorState target_0203b330
#define OpenTextInputEditor target_0203b350
#define ShowControlWithParams target_02012198
#define SetMenuPanelControlsVisibility target_021e751c
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 gPalettes[], gBgLayers[], target_021f10b0[],
    target_021f10c0[], target_021f10cc[], target_021f10dc[];
extern MemberCallbackRecord target_021eb480[];
void PickRandomMessageFromBank55(), LoadTwoResources(u8 *),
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

struct L {
  u8 pad0[0x3fa8];
  u8 obj[0x58];
  u8* owner;
  u8 pad1[0xad44];
  u8 w1[1];
  u8 pad2[0xc7];
  u8 w2[1];
  u8 pad3[0x7bd];
  u8 flag[1];
  u8 pad4[0x3];
  short mode;
  u8 pad5[0x4];
  MemberCallbackRecord cb;
  u8 pad6[0x10];
  void (*fn)();
  u8 name[1];
  u8 pad7[0x44b];
  u8 list[1];
  u8 pad8[0x599f];
  u8 s0[1];
  u8 pad9[0x16f];
  u8 s1[1];
  u8 pad10[0x16f];
  u8 s2[1];
  u8 pad11[0xe31f];
  u8 btn[1];
  u8 pad12[0xb3];
  MemberCallbackRecord btncb;
};
extern "C" void InitializeSceneNameEditor_021e8b80(L *s) {
  LoadTwoResources(target_021f10b0);
  LoadBackgroundDefault(gPalettes, 20, target_021f10c0, 0);
  LoadCharacterGraphicsFile(20, target_021f10cc, 0, 1);
  LoadScreenTilemap(gBgLayers, target_021f10dc, 0, 0);
  SetWidgetListVisibility(s->list, 0);
  SetControlVisibility(s->s0, 1);
  SetControlVisibility(s->s1, 1);
  SetControlVisibility(s->s2, 1);
  MemFill32(0, s->name, 19);
  s->owner = (u8 *)static_cast<Secondary *>((Scene *)s);
  InitializeNameKeyboardLayout(s->obj, 880, 9, 104, 52);
  s->flag[0] = 0;
  OpenTextEditorField(s->obj, 1);
  SetSpriteAnimationIndex(s->w2, s->mode = 2);
  SetControlVisibility(s->obj, 0);
  SetTextEditorModeClamped(s->obj, 0);
  SetControlVisibility(s->w1, 0);
  MemberCallbackRecord cb = target_021eb480[157];
  cb.encodedThisAdjustment -= 112;
  s->cb = cb;
  SetControlVisibility(s->obj, 1);
  ResetTextEditorState(s->obj);
  OpenTextInputEditor(s->obj, s->name);
  s->fn = PickRandomMessageFromBank55;
  ShowControlWithParams(s->btn, 1, 16, 1, 1);
  s->btncb = gNoCallback;
}