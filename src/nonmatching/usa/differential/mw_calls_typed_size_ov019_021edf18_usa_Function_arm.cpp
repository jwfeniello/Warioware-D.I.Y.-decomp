/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditorActionChoices target_021feafc
#define LoadEditorChoiceGrid target_021fe0d0
#define OpenEditorChoiceGridPanel target_021ffe5c
#define LoadEditorObjectPosition target_022008d0
#define LoadEditorFramePicker target_0220044c
#define LoadEditorRecordTimeline target_02202038
#define LoadEditorRegionBounds target_02201284
#define SetAnimationActive target_0200ee2c
#define CloseControlIfOpen target_0200e4a4
#define LoadEditorRecordControls target_021fdb88
#define OpenEditorListPanel target_021fde10
#define LoadEditorRegionMode target_02201d1c
#define SetControlVisibility target_0200ea20
#define RefreshEditorObjectToolbar target_021fd5b0
#define ResetAnimationIfActive target_0200e460
#define GetObjectAnimationByte16 target_02031458
#define LoadEditorOptionFields target_02200694
#define ReadRuleBits target_0202d690
#define UpdateRuleTypeIconSprite target_021f7470
#define OpenEditorObjectSlotPanel target_02202c3c
#define SetEditorPanelInputDisabled target_021e31d0
#define SetControlPositionAndRefresh target_0200ef44
#define StopSoundHandle_02005be0 target_02005be0
#define NNS_SndPlayerSetVolume target_0208c368
#define SeekControlAnimationToEnd target_0200e360
#define CheckFileExistsWhenIdle target_0200604c
#define AdvanceSequenceCounter target_02001c50
#define IsSceneEnabled target_02039dbc
#define ApplySpriteIfEnabled target_02005b84
#define SelectFirstEditorTab target_021e8274
#define HideEditorPanelWithMotion target_02039864
#define LoadEditorPanelTiles3480 target_021f7684
#define ClampUnsigned_021e389c target_021e389c
#define CountActiveRuleEntries_0202dde8 target_0202dde8
#define CountActiveRuleEntries target_0202de40
#define CountPackedEntries target_0202de9c
#define RefreshEditorCoordinateControls target_0220197c
#define DrawRuleTypeIconSprite target_021f750c
#define DrawRuleSubtypeIconSprite target_021f75ac
#define LoadEditorPanelTiles1180 target_021f73c0
#define OpenEditorRuleValuePanel target_02201c10
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
extern u8 target_020bfc00[];
extern u8 target_020c94f4[];
extern u8 target_020ca010[];
extern u8 target_021cad24[];
void SetEditorPanelInputDisabled(u8 *, int);
void SetControlVisibility(u8 *, int);
void SetControlPositionAndRefresh(u8 *, int, int);
void StopSoundHandle_02005be0(u8 *, int);
void NNS_SndPlayerSetVolume(u8 *, int);
void SetAnimationActive(u8 *, int);
void SeekControlAnimationToEnd(u8 *);
void CheckFileExistsWhenIdle(u8 *, int);
void AdvanceSequenceCounter(u8 *, int);
void RefreshEditorObjectToolbar(u8 *, int, int, int);
int IsSceneEnabled(void);
void ApplySpriteIfEnabled(u8 *, int);
void SelectFirstEditorTab(u8 *, int);
void HideEditorPanelWithMotion(u8 *);
void CloseControlIfOpen(u8 *);
void ResetAnimationIfActive(u8 *);
void LoadEditorRecordControls(u8 *, int);
void LoadEditorFramePicker(u8 *, int);
int GetObjectAnimationByte16(u32, int, int);
void LoadEditorOptionFields(u8 *, int);
void LoadEditorPanelTiles3480(u8 *);
void LoadEditorActionChoices(u8 *, int);
void OpenEditorChoiceGridPanel(u8 *, int);
int ReadRuleBits(u8 *, int, int);
int ClampUnsigned_021e389c(int, int, int);
void LoadEditorObjectPosition(u8 *, int);
void LoadEditorRegionBounds(u8 *, int);
int CountActiveRuleEntries_0202dde8(u8 *);
int CountActiveRuleEntries(u8 *);
int CountPackedEntries(u8 *);
void LoadEditorRecordTimeline(u8 *, int);
void UpdateRuleTypeIconSprite(u8 *);
void OpenEditorListPanel(u8 *, int);
void LoadEditorChoiceGrid(u8 *, int);
void RefreshEditorCoordinateControls(u8 *, int);
void DrawRuleTypeIconSprite(u8 *);
void DrawRuleSubtypeIconSprite(u8 *);
void LoadEditorPanelTiles1180(u8 *);
void OpenEditorRuleValuePanel(u8 *, int);
void LoadEditorRegionMode(u8 *, int);
void OpenEditorObjectSlotPanel(u8 *, int);
}

#define W(o) (*(int *)(self + (o)))
#define B(o) (*(u8 *)(self + (o)))
#define STATE W(0x2b730)
#define NEXT W(0x2b734)
#define COPY8(dst)                                                             \
  do {                                                                         \
    ((u32 *)(dst))[0] = ((u32 *)target_020bfc00)[0];                           \
    ((u32 *)(dst))[1] = ((u32 *)target_020bfc00)[1];                           \
  } while (0)
#define GO(st) (NEXT = (st), AdvanceSequenceCounter(self + 0x2b730, 0))
#define SET(st, fn)                                                            \
  do {                                                                         \
    GO(st);                                                                    \
    fn(self, 1);                                                               \
  } while (0)
#define SEL12(a, b) ReadRuleBits(self + 0x2b7a0 + W(0x2b7ec) * 12, a, b)
#define SEL8(a, b) ReadRuleBits(self + 0x2b770 + W(0x2b7e8) * 8, a, b)
#define PICK(r, n) ClampUnsigned_021e389c(r, 0, n)
#define GLOBAL (*(u32 *)(target_021cad24 + 0xb2c))
#define SOUND(id)                                                              \
  do {                                                                         \
    if (IsSceneEnabled())                                                     \
      ApplySpriteIfEnabled(self + 0x29e8, id);                                      \
  } while (0)

extern "C" void ov019_021edf18_usa_Function(u8 *self, u8 *obj) {
  if (STATE == 0x1d) {
    SetEditorPanelInputDisabled(self, 0);
  } else {
    COPY8(obj + 0x5c);
    COPY8(obj + 0xb4);
    SetControlVisibility(obj, 0);
    SetControlPositionAndRefresh(obj, 0, 0);
  }
  *(int *)(target_020c94f4 + 0x188) = 5;
  COPY8(self + 0xf3cc);
  COPY8(self + 0xf844);
  COPY8(self + 0x11044);
  SetControlVisibility(self + 0x11c80, 0);
  StopSoundHandle_02005be0(self + 0x29e0, 0);
  NNS_SndPlayerSetVolume(self + 0x29e8, 0x7f);
  {
    int s = STATE;
    if (s == 0x1c || s == 0xc || s == 0x3f || s == 0x44) {
      SetAnimationActive(self + 0x41c8, 0);
      SeekControlAnimationToEnd(self + 0x41c8);
    }
  }

  int r;
  switch (STATE) {
  case 1:
  case 0x40:
    if (STATE == 0x40)
      CheckFileExistsWhenIdle(target_020ca010, 0x1e);
    GO(0);
    RefreshEditorObjectToolbar(self, 1, 1, 0);
    SOUND(0x168);
    SelectFirstEditorTab(self, 0);
    HideEditorPanelWithMotion(self);
    CloseControlIfOpen(self + 0x3a98);
    CloseControlIfOpen(self + 0x2ac8);
    SetAnimationActive(self + 0x2ac8, 1);
    ResetAnimationIfActive(self + 0x2ac8);
    CloseControlIfOpen(self + 0x2c38);
    SetAnimationActive(self + 0x2c38, 1);
    ResetAnimationIfActive(self + 0x2c38);
    return;
  case 3:
    if (B(0x2b7f0)) {
      GO(0);
      RefreshEditorObjectToolbar(self, 1, 1, 0);
      SOUND(0x168);
    } else {
      SET(1, LoadEditorRecordControls);
    }
    return;
  case 4:
    SET(3, LoadEditorFramePicker);
    return;
  case 5:
    if (GetObjectAnimationByte16(GLOBAL, W(0x2b768), W(0x2b7f4)) == 1)
      SET(3, LoadEditorFramePicker);
    else
      SET(4, LoadEditorOptionFields);
    LoadEditorPanelTiles3480(self);
    return;
  case 6:
  case 10:
    SET(5, LoadEditorActionChoices);
    return;
  case 7:
  case 8:
    SET(6, LoadEditorActionChoices);
    return;
  case 9:
    SET(7, LoadEditorActionChoices);
    return;
  case 11:
    SET(0xa, OpenEditorChoiceGridPanel);
    return;
  case 12:
    r = PICK(SEL12(4, 3), 1);
    if (r == 0) {
      r = PICK(SEL12(7, 3), 1);
      if (r == 0)
        SET(8, LoadEditorObjectPosition);
      else if (r == 1)
        SET(9, LoadEditorRegionBounds);
    } else if (r == 1) {
      SET(0xb, LoadEditorObjectPosition);
    }
    return;
  case 13:
    SET(1, LoadEditorRecordControls);
    return;
  case 14: {
    u8 *p = (u8 *)GLOBAL + 0xbb89 + W(0x2b768) * 0x2d0 + W(0x2b76c) * 0x78;
    r = CountActiveRuleEntries_0202dde8(p);
    u8 b0 = B(0x2b7f0);
    if ((b0 != 0 || B(0x2b7f1) != 0) && W(0x2b7e8) >= r) {
      SET(0x1c, LoadEditorRecordTimeline);
      UpdateRuleTypeIconSprite(self);
      return;
    }
    if (b0 != 0 || W(0x2b76c) == 0)
      SET(1, LoadEditorRecordControls);
    else
      SET(0xd, OpenEditorListPanel);
    return;
  }
  case 15:
  case 16:
  case 18:
  case 23:
  case 25:
  case 27:
    SET(0xe, LoadEditorChoiceGrid);
    return;
  case 17:
    SET(0x10, LoadEditorActionChoices);
    return;
  case 19:
  case 20:
    SET(0x12, LoadEditorActionChoices);
    return;
  case 21:
  case 22:
    r = PICK(SEL8(4, 2), 1);
    if (r == 0)
      GO(0x13);
    else if (r == 1)
      GO(0x14);
    LoadEditorActionChoices(self, 1);
    return;
  case 24:
    SET(0x17, OpenEditorChoiceGridPanel);
    return;
  case 26:
    SET(0x19, LoadEditorActionChoices);
    return;
  case 28:
    switch (PICK(SEL8(0, 4), 6)) {
    case 1:
      SET(0xf, LoadEditorActionChoices);
      break;
    case 2:
      SET(0x11, RefreshEditorCoordinateControls);
      break;
    case 3:
      r = PICK(SEL8(0x32, 2), 1);
      if (r == 0)
        SET(0x15, OpenEditorChoiceGridPanel);
      else if (r == 1)
        SET(0x16, LoadEditorRegionBounds);
      break;
    case 4:
      SET(0x18, LoadEditorActionChoices);
      break;
    case 5:
      r = PICK(SEL8(4, 8), 1);
      if (r == 0)
        SET(0x1a, LoadEditorFramePicker);
      else if (r == 1)
        SET(0x19, LoadEditorActionChoices);
      break;
    case 6:
      SET(0x1b, LoadEditorChoiceGrid);
      break;
    }
    return;
  case 29:
    SET(0x1c, LoadEditorRecordTimeline);
    SOUND(0x16c);
    return;
  case 30: {
    u8 *p = (u8 *)GLOBAL + 0xbb89 + W(0x2b768) * 0x2d0 + W(0x2b76c) * 0x78;
    r = CountActiveRuleEntries(p);
    u8 b0 = B(0x2b7f0);
    if ((b0 != 0 || B(0x2b7f1) != 0) && W(0x2b7ec) >= r) {
      SET(0x3f, LoadEditorRecordTimeline);
      DrawRuleTypeIconSprite(self);
      DrawRuleSubtypeIconSprite(self);
      return;
    }
    if (b0 != 0) {
      B(0x2b7f3) = 1;
      SET(0x1c, LoadEditorRecordTimeline);
      LoadEditorPanelTiles1180(self);
      UpdateRuleTypeIconSprite(self);
      SOUND(0x16c);
    } else {
      SET(0xd, OpenEditorListPanel);
    }
    return;
  }
  case 31:
  case 56:
  case 57:
  case 60:
  case 62:
    SET(0x1e, LoadEditorChoiceGrid);
    return;
  case 32:
  case 41:
  case 48:
  case 49:
  case 53:
    SET(0x1f, LoadEditorChoiceGrid);
    return;
  case 33:
    SET(0x20, LoadEditorActionChoices);
    return;
  case 34:
  case 35:
    SET(0x21, LoadEditorActionChoices);
    return;
  case 36:
    SET(0x23, OpenEditorChoiceGridPanel);
    return;
  case 37:
    r = PICK(SEL12(8, 2), 1);
    if (r == 0) {
      SET(0x20, LoadEditorActionChoices);
    } else if (r == 1) {
      r = PICK(SEL12(0xa, 2), 1);
      if (r == 0)
        SET(0x22, LoadEditorObjectPosition);
      else if (r == 1)
        SET(0x24, LoadEditorObjectPosition);
    }
    return;
  case 38:
  case 39:
    SET(0x25, LoadEditorActionChoices);
    return;
  case 40:
    r = PICK(SEL12(0x24, 2), 2);
    if (r == 0)
      SET(0x27, OpenEditorRuleValuePanel);
    else if (r == 1)
      SET(0x25, LoadEditorActionChoices);
    else if (r == 2)
      SET(0x26, LoadEditorObjectPosition);
    return;
  case 42:
  case 46:
    SET(0x29, LoadEditorActionChoices);
    return;
  case 43:
  case 44:
    SET(0x2a, LoadEditorActionChoices);
    return;
  case 45:
    SET(0x2b, LoadEditorActionChoices);
    return;
  case 47:
    SET(0x2e, OpenEditorChoiceGridPanel);
    return;
  case 50:
    SET(0x31, LoadEditorChoiceGrid);
    return;
  case 51:
    SET(0x32, LoadEditorActionChoices);
    return;
  case 52:
    SET(0x33, LoadEditorRegionBounds);
    return;
  case 54:
    SET(0x35, OpenEditorChoiceGridPanel);
    return;
  case 55:
    SET(0x36, LoadEditorObjectPosition);
    return;
  case 58:
    SET(0x39, LoadEditorActionChoices);
    return;
  case 59:
    r = PICK(SEL12(4, 8), 1);
    if (r == 0)
      SET(0x3a, LoadEditorFramePicker);
    else if (r == 1)
      SET(0x39, LoadEditorActionChoices);
    return;
  case 61:
    SET(0x3c, LoadEditorChoiceGrid);
    return;
  case 63:
    switch (PICK(SEL12(0, 4), 7)) {
    case 1:
      switch (PICK(SEL12(4, 4), 5)) {
      case 0:
        SET(0x28, LoadEditorRegionMode);
        break;
      case 1:
        SET(0x1f, LoadEditorChoiceGrid);
        break;
      case 2:
        r = PICK(SEL12(8, 4), 1);
        if (r == 0) {
          r = PICK(SEL12(0xc, 3), 1);
          if (r == 0)
            SET(0x2c, LoadEditorObjectPosition);
          else if (r == 1)
            SET(0x2d, LoadEditorRegionBounds);
        } else if (r == 1) {
          SET(0x2f, LoadEditorObjectPosition);
        }
        break;
      case 3:
        SET(0x30, OpenEditorChoiceGridPanel);
        break;
      case 4:
        SET(0x34, LoadEditorRegionMode);
        break;
      case 5:
        SET(0x37, LoadEditorRegionMode);
        break;
      }
      break;
    case 2:
      SET(0x38, LoadEditorActionChoices);
      break;
    case 3:
      SET(0x1e, LoadEditorChoiceGrid);
      break;
    case 4:
      if (PICK(SEL12(4, 8), 2) != 0) {
        SET(0x39, LoadEditorActionChoices);
      } else {
        u32 g = GLOBAL;
        r = PICK(SEL12(0xc, 8), 3);
        if (GetObjectAnimationByte16(g, W(0x2b768), r) == 1)
          SET(0x3a, LoadEditorFramePicker);
        else
          SET(0x3b, LoadEditorOptionFields);
      }
      break;
    case 5:
      SET(0x3d, LoadEditorChoiceGrid);
      break;
    case 6:
      SET(0x3e, LoadEditorChoiceGrid);
      break;
    }
    return;
  case 65:
    SET(0x40, OpenEditorObjectSlotPanel);
    return;
  case 66: {
    u8 *p = (u8 *)GLOBAL + 0xe5b9 + W(0x2b76c) * 6;
    r = CountPackedEntries(p);
    u8 b0 = B(0x2b7f0);
    if ((b0 != 0 || B(0x2b7f1) != 0) && W(0x2b7e8) >= r)
      SET(0x44, LoadEditorRecordTimeline);
    else if (b0 != 0)
      SET(0x40, OpenEditorObjectSlotPanel);
    else
      SET(0x41, OpenEditorListPanel);
    return;
  }
  case 67:
    SET(0x42, OpenEditorChoiceGridPanel);
    return;
  case 68:
    SET(0x43, LoadEditorActionChoices);
    return;
  }
}
