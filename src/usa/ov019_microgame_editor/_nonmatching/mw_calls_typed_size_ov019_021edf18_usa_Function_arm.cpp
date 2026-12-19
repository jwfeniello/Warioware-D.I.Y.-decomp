/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepBackEditorRuleWizard ov019_021edf18_usa_Function
#define OpenEditorRowChoice target_021feafc
#define LoadEditorChoiceGrid target_021fe0d0
#define OpenEditorObjectChoice target_021ffe5c
#define LoadEditorObjectPosition target_022008d0
#define OpenEditorArtChoice target_0220044c
#define OpenEditorSetupConfirmation target_02202038
#define LoadEditorRegionBounds target_02201284
#define SetMotionReverse target_0200ee2c
#define JumpObjectMotionToForwardEnd target_0200e4a4
#define LoadEditorRecordControls target_021fdb88
#define OpenEditorListPanel target_021fde10
#define OpenEditorSpeedChoice target_02201d1c
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
#define RefreshEditorObjectToolbar target_021fd5b0
#define JumpObjectMotionToMiddle target_0200e460
#define GetObjectArtFrameCount target_02031458
#define OpenEditorArtPlaybackChoice target_02200694
#define ReadRuleBits target_0202d690
#define ShowConditionKindIcon target_021f7470
#define OpenWinConditionGroupList target_02202c3c
#define gScreens target_020c94f4
#define gSound target_020ca010
#define gSaveManagerHigh target_021cad24
#define SetEditorPanelInputDisabled target_021e31d0
#define PlaceDisplayObject target_0200ef44
#define StopSoundPlayer target_02005be0
#define NNS_SndPlayerSetVolume target_0208c368
#define JumpObjectMotionToEnd target_0200e360
#define LoadScreenSoundGroup target_0200604c
#define AdvanceStepSequence target_02001c50
#define IsSaveFlag2ClearOrEditLocked target_02039dbc
#define PlaySoundIfEnabled target_02005b84
#define SelectEditorStageTab target_021e8274
#define ReturnMessageBar target_02039864
#define LoadEditorPanelTiles3480 target_021f7684
#define ClampRuleValue target_021e389c
#define CountRuleConditions target_0202dde8
#define CountRuleActions target_0202de40
#define CountWinConditions target_0202de9c
#define OpenEditorTimeCondition target_0220197c
#define ShowActionKindIcon target_021f750c
#define DrawMoveModeIconSprite target_021f75ac
#define LoadEditorPanelTiles1180 target_021f73c0
#define OpenEditorDirectionChoice target_02201c10
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
extern u8 gNoCallback[];
extern u8 gScreens[];
extern u8 gSound[];
extern u8 gSaveManagerHigh[];
void SetEditorPanelInputDisabled(u8 *, int);
void SetControlVisibility(u8 *, int);
void PlaceDisplayObject(u8 *, int, int);
void StopSoundPlayer(u8 *, int);
void NNS_SndPlayerSetVolume(u8 *, int);
void SetMotionReverse(u8 *, int);
void JumpObjectMotionToEnd(u8 *);
void LoadScreenSoundGroup(u8 *, int);
void AdvanceStepSequence(u8 *, int);
void RefreshEditorObjectToolbar(u8 *, int, int, int);
int IsSaveFlag2ClearOrEditLocked(void);
void PlaySoundIfEnabled(u8 *, int);
void SelectEditorStageTab(u8 *, int);
void ReturnMessageBar(u8 *);
void JumpObjectMotionToForwardEnd(u8 *);
void JumpObjectMotionToMiddle(u8 *);
void LoadEditorRecordControls(u8 *, int);
void OpenEditorArtChoice(u8 *, int);
int GetObjectArtFrameCount(u32, int, int);
void OpenEditorArtPlaybackChoice(u8 *, int);
void LoadEditorPanelTiles3480(u8 *);
void OpenEditorRowChoice(u8 *, int);
void OpenEditorObjectChoice(u8 *, int);
int ReadRuleBits(u8 *, int, int);
int ClampRuleValue(int, int, int);
void LoadEditorObjectPosition(u8 *, int);
void LoadEditorRegionBounds(u8 *, int);
int CountRuleConditions(u8 *);
int CountRuleActions(u8 *);
int CountWinConditions(u8 *);
void OpenEditorSetupConfirmation(u8 *, int);
void ShowConditionKindIcon(u8 *);
void OpenEditorListPanel(u8 *, int);
void LoadEditorChoiceGrid(u8 *, int);
void OpenEditorTimeCondition(u8 *, int);
void ShowActionKindIcon(u8 *);
void DrawMoveModeIconSprite(u8 *);
void LoadEditorPanelTiles1180(u8 *);
void OpenEditorDirectionChoice(u8 *, int);
void OpenEditorSpeedChoice(u8 *, int);
void OpenWinConditionGroupList(u8 *, int);
}

#define W(o) (*(int *)(self + (o)))
#define B(o) (*(u8 *)(self + (o)))
#define STATE W(0x2b730)
#define NEXT W(0x2b734)
#define COPY8(dst)                                                             \
  do {                                                                         \
    ((u32 *)(dst))[0] = ((u32 *)gNoCallback)[0];                           \
    ((u32 *)(dst))[1] = ((u32 *)gNoCallback)[1];                           \
  } while (0)
#define GO(st) (NEXT = (st), AdvanceStepSequence(self + 0x2b730, 0))
#define SET(st, fn)                                                            \
  do {                                                                         \
    GO(st);                                                                    \
    fn(self, 1);                                                               \
  } while (0)
#define SEL12(a, b) ReadRuleBits(self + 0x2b7a0 + W(0x2b7ec) * 12, a, b)
#define SEL8(a, b) ReadRuleBits(self + 0x2b770 + W(0x2b7e8) * 8, a, b)
#define PICK(r, n) ClampRuleValue(r, 0, n)
#define GLOBAL (*(u32 *)(gSaveManagerHigh + 0xb2c))
#define SOUND(id)                                                              \
  do {                                                                         \
    if (IsSaveFlag2ClearOrEditLocked())                                                     \
      PlaySoundIfEnabled(self + 0x29e8, id);                                      \
  } while (0)

/* Goes back a question, once the panel of the current one has slid away:
 * puts the timers and the music back to normal and opens the question
 * before, which may depend on the answers so far (an art of one frame has no
 * animation question, for instance). From the first one it returns to the
 * object or the rule view. */
extern "C" void StepBackEditorRuleWizard(u8 *self, u8 *obj) {
  if (STATE == 0x1d) {
    SetEditorPanelInputDisabled(self, 0);
  } else {
    COPY8(obj + 0x5c);
    COPY8(obj + 0xb4);
    SetControlVisibility(obj, 0);
    PlaceDisplayObject(obj, 0, 0);
  }
  *(int *)(gScreens + 0x188) = 5;
  COPY8(self + 0xf3cc);
  COPY8(self + 0xf844);
  COPY8(self + 0x11044);
  SetControlVisibility(self + 0x11c80, 0);
  StopSoundPlayer(self + 0x29e0, 0);
  NNS_SndPlayerSetVolume(self + 0x29e8, 0x7f);
  {
    int s = STATE;
    if (s == 0x1c || s == 0xc || s == 0x3f || s == 0x44) {
      SetMotionReverse(self + 0x41c8, 0);
      JumpObjectMotionToEnd(self + 0x41c8);
    }
  }

  int r;
  switch (STATE) {
  case 1:
  case 0x40:
    if (STATE == 0x40)
      LoadScreenSoundGroup(gSound, 0x1e);
    GO(0);
    RefreshEditorObjectToolbar(self, 1, 1, 0);
    SOUND(0x168);
    SelectEditorStageTab(self, 0);
    ReturnMessageBar(self);
    JumpObjectMotionToForwardEnd(self + 0x3a98);
    JumpObjectMotionToForwardEnd(self + 0x2ac8);
    SetMotionReverse(self + 0x2ac8, 1);
    JumpObjectMotionToMiddle(self + 0x2ac8);
    JumpObjectMotionToForwardEnd(self + 0x2c38);
    SetMotionReverse(self + 0x2c38, 1);
    JumpObjectMotionToMiddle(self + 0x2c38);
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
    SET(3, OpenEditorArtChoice);
    return;
  case 5:
    if (GetObjectArtFrameCount(GLOBAL, W(0x2b768), W(0x2b7f4)) == 1)
      SET(3, OpenEditorArtChoice);
    else
      SET(4, OpenEditorArtPlaybackChoice);
    LoadEditorPanelTiles3480(self);
    return;
  case 6:
  case 10:
    SET(5, OpenEditorRowChoice);
    return;
  case 7:
  case 8:
    SET(6, OpenEditorRowChoice);
    return;
  case 9:
    SET(7, OpenEditorRowChoice);
    return;
  case 11:
    SET(0xa, OpenEditorObjectChoice);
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
    r = CountRuleConditions(p);
    u8 b0 = B(0x2b7f0);
    if ((b0 != 0 || B(0x2b7f1) != 0) && W(0x2b7e8) >= r) {
      SET(0x1c, OpenEditorSetupConfirmation);
      ShowConditionKindIcon(self);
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
    SET(0x10, OpenEditorRowChoice);
    return;
  case 19:
  case 20:
    SET(0x12, OpenEditorRowChoice);
    return;
  case 21:
  case 22:
    r = PICK(SEL8(4, 2), 1);
    if (r == 0)
      GO(0x13);
    else if (r == 1)
      GO(0x14);
    OpenEditorRowChoice(self, 1);
    return;
  case 24:
    SET(0x17, OpenEditorObjectChoice);
    return;
  case 26:
    SET(0x19, OpenEditorRowChoice);
    return;
  case 28:
    switch (PICK(SEL8(0, 4), 6)) {
    case 1:
      SET(0xf, OpenEditorRowChoice);
      break;
    case 2:
      SET(0x11, OpenEditorTimeCondition);
      break;
    case 3:
      r = PICK(SEL8(0x32, 2), 1);
      if (r == 0)
        SET(0x15, OpenEditorObjectChoice);
      else if (r == 1)
        SET(0x16, LoadEditorRegionBounds);
      break;
    case 4:
      SET(0x18, OpenEditorRowChoice);
      break;
    case 5:
      r = PICK(SEL8(4, 8), 1);
      if (r == 0)
        SET(0x1a, OpenEditorArtChoice);
      else if (r == 1)
        SET(0x19, OpenEditorRowChoice);
      break;
    case 6:
      SET(0x1b, LoadEditorChoiceGrid);
      break;
    }
    return;
  case 29:
    SET(0x1c, OpenEditorSetupConfirmation);
    SOUND(0x16c);
    return;
  case 30: {
    u8 *p = (u8 *)GLOBAL + 0xbb89 + W(0x2b768) * 0x2d0 + W(0x2b76c) * 0x78;
    r = CountRuleActions(p);
    u8 b0 = B(0x2b7f0);
    if ((b0 != 0 || B(0x2b7f1) != 0) && W(0x2b7ec) >= r) {
      SET(0x3f, OpenEditorSetupConfirmation);
      ShowActionKindIcon(self);
      DrawMoveModeIconSprite(self);
      return;
    }
    if (b0 != 0) {
      B(0x2b7f3) = 1;
      SET(0x1c, OpenEditorSetupConfirmation);
      LoadEditorPanelTiles1180(self);
      ShowConditionKindIcon(self);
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
    SET(0x20, OpenEditorRowChoice);
    return;
  case 34:
  case 35:
    SET(0x21, OpenEditorRowChoice);
    return;
  case 36:
    SET(0x23, OpenEditorObjectChoice);
    return;
  case 37:
    r = PICK(SEL12(8, 2), 1);
    if (r == 0) {
      SET(0x20, OpenEditorRowChoice);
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
    SET(0x25, OpenEditorRowChoice);
    return;
  case 40:
    r = PICK(SEL12(0x24, 2), 2);
    if (r == 0)
      SET(0x27, OpenEditorDirectionChoice);
    else if (r == 1)
      SET(0x25, OpenEditorRowChoice);
    else if (r == 2)
      SET(0x26, LoadEditorObjectPosition);
    return;
  case 42:
  case 46:
    SET(0x29, OpenEditorRowChoice);
    return;
  case 43:
  case 44:
    SET(0x2a, OpenEditorRowChoice);
    return;
  case 45:
    SET(0x2b, OpenEditorRowChoice);
    return;
  case 47:
    SET(0x2e, OpenEditorObjectChoice);
    return;
  case 50:
    SET(0x31, LoadEditorChoiceGrid);
    return;
  case 51:
    SET(0x32, OpenEditorRowChoice);
    return;
  case 52:
    SET(0x33, LoadEditorRegionBounds);
    return;
  case 54:
    SET(0x35, OpenEditorObjectChoice);
    return;
  case 55:
    SET(0x36, LoadEditorObjectPosition);
    return;
  case 58:
    SET(0x39, OpenEditorRowChoice);
    return;
  case 59:
    r = PICK(SEL12(4, 8), 1);
    if (r == 0)
      SET(0x3a, OpenEditorArtChoice);
    else if (r == 1)
      SET(0x39, OpenEditorRowChoice);
    return;
  case 61:
    SET(0x3c, LoadEditorChoiceGrid);
    return;
  case 63:
    switch (PICK(SEL12(0, 4), 7)) {
    case 1:
      switch (PICK(SEL12(4, 4), 5)) {
      case 0:
        SET(0x28, OpenEditorSpeedChoice);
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
        SET(0x30, OpenEditorObjectChoice);
        break;
      case 4:
        SET(0x34, OpenEditorSpeedChoice);
        break;
      case 5:
        SET(0x37, OpenEditorSpeedChoice);
        break;
      }
      break;
    case 2:
      SET(0x38, OpenEditorRowChoice);
      break;
    case 3:
      SET(0x1e, LoadEditorChoiceGrid);
      break;
    case 4:
      if (PICK(SEL12(4, 8), 2) != 0) {
        SET(0x39, OpenEditorRowChoice);
      } else {
        u32 g = GLOBAL;
        r = PICK(SEL12(0xc, 8), 3);
        if (GetObjectArtFrameCount(g, W(0x2b768), r) == 1)
          SET(0x3a, OpenEditorArtChoice);
        else
          SET(0x3b, OpenEditorArtPlaybackChoice);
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
    SET(0x40, OpenWinConditionGroupList);
    return;
  case 66: {
    u8 *p = (u8 *)GLOBAL + 0xe5b9 + W(0x2b76c) * 6;
    r = CountWinConditions(p);
    u8 b0 = B(0x2b7f0);
    if ((b0 != 0 || B(0x2b7f1) != 0) && W(0x2b7e8) >= r)
      SET(0x44, OpenEditorSetupConfirmation);
    else if (b0 != 0)
      SET(0x40, OpenWinConditionGroupList);
    else
      SET(0x41, OpenEditorListPanel);
    return;
  }
  case 67:
    SET(0x42, OpenEditorObjectChoice);
    return;
  case 68:
    SET(0x43, OpenEditorRowChoice);
    return;
  }
}
