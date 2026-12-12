/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditorRecordControls ov019_021fdb88_usa_LoadEditorRecordControls
#define SetAnimationActive target_0200ee2c
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define ReadSignedRuleBits target_0202d6f8
#define GetAbsoluteX target_0200eed4
#define IsObjectRuleSlotUsed target_02030a34
#define IsSceneEnabled target_02039dbc
#define SetEditorInputMode1 target_022043bc
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define ShowSlidingEditorControl_02203498 target_02203498
#define ShowEditorCursorWidget target_02203568
#define SeekControlAnimationToEnd target_0200e360
#define LoadEditorBackgrounds target_021f168c
#define ApplySpriteIfEnabled target_02005b84
#define DrawMenuRowMessages_021f6a54 target_021f6a54
#define LoadEditorToolbarTilesTop target_021f72fc
#define LoadEditorRowTilesNext target_021f7370
#define LoadEditorModePanelTilemapA target_021f7d38
#define RefreshObjectSlotEditButtons target_021fab54
#define RefreshObjectAnimationSlotPreviews target_021f8e24
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 *target_021cb850;
int ReadRuleBits(u8 *, int, int), ClampUnsigned_021e389c(int, int, int),
    ReadSignedRuleBits(u8 *, int, int), GetAbsoluteX(u8 *),
    IsObjectRuleSlotUsed(u8 *, int, int), IsSceneEnabled();
void SetEditorInputMode1(u8 *), SetControlVisibility(u8 *, int),
    MoveControlToControl(u8 *, u8 *), ShowSlidingEditorControl_02203498(u8 *, u8 *, int, int),
    ShowEditorCursorWidget(u8 *), SetAnimationActive(u8 *, int), SeekControlAnimationToEnd(u8 *),
    LoadEditorBackgrounds(u8 *, int), ApplySpriteIfEnabled(u8 *, int),
    DrawMenuRowMessages_021f6a54(u8 *), LoadEditorToolbarTilesTop(u8 *), LoadEditorRowTilesNext(u8 *),
    LoadEditorModePanelTilemapA(u8 *), RefreshObjectSlotEditButtons(u8 *), RefreshObjectAnimationSlotPreviews(u8 *);
}

template <class Out, class A0, class A1, class A2>
inline void storeClampedValue(Out &output, A0 arg0, A1 arg1, A2 arg2) {
  output = ClampUnsigned_021e389c(arg0, arg1, arg2);
}

extern "C" void LoadEditorRecordControls(u8 *s,
                                                            int refresh) {
  u8 *rec;
  u8 **const model = &target_021cb850;
  u8 *fieldBase = s + 0x2b768;
  rec = *model + 0xbb89 + *(int *)(fieldBase) * 720;
  *(int *)(s + 178164) =
      ClampUnsigned_021e389c(ReadRuleBits(rec + 48, 12, 8), 0, 3);
  *(int *)(s + 178168) =
      ClampUnsigned_021e389c(ReadRuleBits(rec + 48, 20, 8), 0, 2);
  storeClampedValue(*(int *)(s + 178172), ReadRuleBits(rec + 48, 28, 8), 0,
                    4);
  *(short *)(s + 178176) = ReadSignedRuleBits(rec + 60, 17, 10);
  *(short *)(s + 178178) = ReadSignedRuleBits(rec + 60, 27, 10);
  *(int *)(s + 0x2b808) = 0;
  *(int *)(s + 0x2b850) = 0;
  *(int *)(s + 0x2b814) = *(int *)(fieldBase);
  s[0x58] |= 128;
  SetEditorInputMode1(s);
  SetControlVisibility(s + 0x15158, 1);
  MoveControlToControl(s + 0x15158, s + 0x148b8 + *(int *)(s + 0x2b76c) * 368);
  ShowSlidingEditorControl_02203498(s, s + 0x147e0, refresh, 1);
  if (GetAbsoluteX(s + 0xd8d0) == 256)
    ShowEditorCursorWidget(s);
  SetAnimationActive(s + 0x2da8, 1);
  SetAnimationActive(s + 0x2f18, IsObjectRuleSlotUsed(*model, *(int *)(s + 0x2b768),
                                              *(int *)(s + 0x2b76c)));
  SetAnimationActive(s + 14264, 0);
  SetAnimationActive(s + 15000, 0);
  SetAnimationActive(s + 16472, 0);
  SetAnimationActive(s + 16840, 0);
  SetAnimationActive(s + 17208, 0);
  SetAnimationActive(s + 17576, 0);
  SetAnimationActive(s + 21256, 0);
  SetAnimationActive(s + 21624, 0);
  SeekControlAnimationToEnd(s + 0x4058);
  LoadEditorBackgrounds(s, 0);
  DrawMenuRowMessages_021f6a54(s);
  LoadEditorToolbarTilesTop(s);
  LoadEditorRowTilesNext(s);
  LoadEditorModePanelTilemapA(s);
  RefreshObjectSlotEditButtons(s);
  if (refresh)
    RefreshObjectAnimationSlotPreviews(s);
  if (IsSceneEnabled())
    ApplySpriteIfEnabled(s + 0x29e8, 362);
}