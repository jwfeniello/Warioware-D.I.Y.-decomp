/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditorActionChoices ov019_021feafc_usa_LoadEditorActionChoices
#define ReadRuleBits target_0202d690
#define DrawEditorPromptBackground target_02038ca0
#define GetMessageString target_0200c3cc
#define ClampUnsigned_021e389c target_021e389c
#define IsObjectRuleSlotUsed target_02030a34
#define CountActiveMicrogameObjects target_020313b4
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define ShowSlidingEditorControl_022032e4 target_022032e4
#define PositionEditorList target_02203818
#define ResetEditorPanelControlVisibility target_021fc9c0
#define ActivateEditorPanel_02203ea0 target_02203ea0
#define ActivateEditorPanel_02203d00 target_02203d00
#define RefreshEditorActionFocus target_021ff8c8
#define ReadSignedRuleBits target_0202d6f8
#define GetAbsoluteX target_0200eed4
#define IsSceneEnabled target_02039dbc
#define SetEditorInputMode1 target_022043bc
#define ShowSlidingEditorControl_02203498 target_02203498
#define ShowEditorCursorWidget target_02203568
#define SetAnimationActive target_0200ee2c
#define SeekControlAnimationToEnd target_0200e360
#define LoadEditorBackgrounds target_021f168c
#define ApplySpriteIfEnabled target_02005b84
#define DrawMenuRowMessages_021f6a54 target_021f6a54
#define LoadEditorToolbarTilesTop target_021f72fc
#define LoadEditorRowTilesNext target_021f7370
#define LoadEditorModePanelTilemapA target_021f7d38
#define RefreshObjectSlotEditButtons target_021fab54
#define RefreshObjectAnimationSlotPreviews target_021f8e24
#define RefreshEditorRangeControls target_021fb614
#define LoadEditorFrameTilemap target_021f80b0
#define SetEditorControlByIndex target_02206510
#define GetObjectAnimationByte15 target_020310a4
#define ActivateEditorPanel_02203dd0 target_02203dd0
#define DrawObjectAnimationName target_021f1790
#define DrawMenuLabels_021f6f14 target_021f6f14
#define LoadEditorOptionTilemap_021f80f8 target_021f80f8
#define RefreshAnimationFrameControls target_021f9654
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
struct Flags {
  unsigned char low : 7, active : 1;
};
extern "C" {
extern u8 target_021cad24[], target_021a2760[];
void ShowSlidingEditorControl_022032e4(u8 *, u8 *, int, int), RefreshEditorRangeControls(u8 *),
    PositionEditorList(u8 *), DrawEditorPromptBackground(u8 *, u8 *, int),
    ResetEditorPanelControlVisibility(u8 *), LoadEditorFrameTilemap(u8 *);
int GetMessageString(u8 *, int), SetEditorControlByIndex(u8 *, int, int, int);
}
extern "C" {
int GetObjectAnimationByte15(u8 *, int, int);
void ActivateEditorPanel_02203dd0(u8 *), DrawObjectAnimationName(u8 *, int, int),
    DrawMenuLabels_021f6f14(u8 *), LoadEditorOptionTilemap_021f80f8(u8 *), RefreshAnimationFrameControls(u8 *);
}
struct OptionFlag {
  unsigned char set : 1;
};
extern "C" {
void ActivateEditorPanel_02203ea0(u8 *), ActivateEditorPanel_02203d00(u8 *), RefreshEditorActionFocus(u8 *);
int CountActiveMicrogameObjects(u8 *);
}
struct ByteFlags {
  unsigned char low : 7;
  unsigned char high : 1;
};

extern "C" void LoadEditorActionChoices(u8 *s, int refresh) {
  if (!refresh && (s[0x2b7f0] || s[0x2b7f2])) {
    (*(int *)(s + 178192)) = 0;
  } else {
    switch ((*(int *)(s + 177968))) {
    case 5:
      (*(int *)(s + 178192)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 4, 3), 0,
          1);
      break;
    case 6:
      (*(int *)(s + 178192)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 7, 3), 0,
          1);
      break;
    case 7:
      (*(int *)(s + 178192)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 10, 3), 0,
          1);
      break;
    case 15:
      (*(int *)(s + 178192)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 4, 2), 0,
          1);
      break;
    case 16:
      (*(int *)(s + 178192)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 4, 8), 0,
          1);
      break;
    case 18:
      (*(int *)(s + 178192)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 4, 2), 0,
          1);
      break;
    case 19:
      (*(int *)(s + 178192)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 50, 2), 0,
          1);
      break;
    case 20:
      (*(int *)(s + 178192)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 50, 2), 0,
          1);
      break;
    case 24:
      (*(int *)(s + 178192)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 16, 8), 0,
          3);
      break;
    case 25:
      (*(int *)(s + 178192)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 4, 8), 0,
          1);
      break;
    case 41:
      (*(int *)(s + 178192)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 8, 4), 0,
          1);
      break;
    case 42:
      (*(int *)(s + 178192)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 12, 3), 0,
          1);
      break;
    case 43:
      (*(int *)(s + 178192)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 15, 3), 0,
          1);
      break;
    case 32:
      (*(int *)(s + 178192)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 8, 2), 0,
          1);
      break;
    case 33:
      (*(int *)(s + 178192)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 10, 2), 0,
          1);
      break;
    case 37:
      (*(int *)(s + 178192)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 36, 2), 0,
          2);
      break;
    case 50:
      (*(int *)(s + 178192)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 12, 3), 0,
          1);
      break;
    case 56:
      (*(int *)(s + 178192)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 4, 8), 0,
          1);
      break;
    case 57:
      (*(int *)(s + 178192)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 4, 8), 0,
          1);
      break;
    case 67:
      (*(int *)(s + 178192)) =
          ReadRuleBits(s + 0x2b848 + (*(int *)(s + 178152)), 0, 4) - 1;
      break;
    }
    if ((*(int *)(s + 178192)) < 0)
      (*(int *)(s + 178192)) = 0;
  }
  *(short *)(s + 0x2b82e) = 96;
  *(short *)(s + 0x2b830) = 64;
  int count = 0;
  switch ((*(int *)(s + 177968))) {
  case 5:
    count = 2;
    break;
  case 6:
    count = 2;
    break;
  case 7:
    count = 2;
    break;
  case 15:
    count = 2;
    break;
  case 16:
    count = 2;
    break;
  case 18:
    count = 2;
    break;
  case 19:
    count = 2;
    break;
  case 20:
    count = 2;
    break;
  case 24:
    count = 4;
    break;
  case 25:
    count = 2;
    break;
  case 32:
    count = 2;
    break;
  case 33:
    count = 2;
    break;
  case 37:
    count = 3;
    break;
  case 41:
    count = 2;
    break;
  case 42:
    count = 2;
    break;
  case 43:
    count = 2;
    break;
  case 50:
    count = 2;
    break;
  case 56:
    count = 2;
    break;
  case 57:
    count = 2;
    break;
  case 67:
    count = 2;
    break;
  }
  for (int i = 0; i < 4; i++) {
    u8 *b = s + 0x17940 + i * 368;
    {
      unsigned char flag = i >= count;
      ((ByteFlags *)(b + 32))->high = flag;
    }
    SetControlVisibility(b, i < count);
  }
  switch ((*(int *)(s + 177968))) {
  case 5:
  case 33:
  case 41: {
    int available;
    u8 **const model = &target_021cb850;
    available = CountActiveMicrogameObjects(*model);
    if (IsObjectRuleSlotUsed(*model, (*(int *)(s + 178024)), 0))
      available--;
    {
      unsigned char flag = available <= 0;
      ((ByteFlags *)(s + 96976))->high = flag;
    }
    break;
  }
  case 19:
  case 20: {
    int available;
    u8 **const model = &target_021cb850;
    available = CountActiveMicrogameObjects(*model);
    if (IsObjectRuleSlotUsed(*model, (*(int *)(s + 178024)), 0))
      available--;
    {
      unsigned char flag = available <= 0;
      ((ByteFlags *)(s + 96608))->high = flag;
    }
    if (available <= 0 && (*(int *)(s + 178192)) == 0)
      (*(int *)(s + 178192)) = 1;
    break;
  }
  }
  MoveControlToControl(s + 0x17f00, s + 0x17940 + (*(int *)(s + 178192)) * 368);
  ShowSlidingEditorControl_022032e4(s, s + 0x17868, refresh, 1);
  switch ((*(int *)(s + 177968))) {
  case 5:
  case 6:
  case 7:
  case 15:
  case 16:
  case 18:
  case 19:
  case 20:
  case 25:
  case 32:
  case 33:
  case 41:
  case 42:
  case 43:
  case 50:
  case 57:
    PositionEditorList(s);
    break;
  case 37:
    ActivateEditorPanel_02203ea0(s);
    break;
  case 24:
  case 56:
  case 67:
    ActivateEditorPanel_02203d00(s);
    break;
  }
  switch ((*(int *)(s + 177968))) {
  case 5:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310872));
    break;
  case 6:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310865));
    break;
  case 7:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310868));
    break;
  case 15:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310856));
    break;
  case 16:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310855));
    break;
  case 18:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310848));
    break;
  case 19:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310846));
    break;
  case 20:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310847));
    break;
  case 24:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310851));
    break;
  case 25:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310843));
    break;
  case 32:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310831));
    break;
  case 33:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310830));
    break;
  case 37:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310825));
    break;
  case 41:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310822));
    break;
  case 42:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310816));
    break;
  case 43:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310819));
    break;
  case 50:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310833));
    break;
  case 56:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310839));
    break;
  case 57:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310811));
    break;
  case 67:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310875));
    break;
  }
  ResetEditorPanelControlVisibility(s);
  RefreshEditorActionFocus(s);
}
