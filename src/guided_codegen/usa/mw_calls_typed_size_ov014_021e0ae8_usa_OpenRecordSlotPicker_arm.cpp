/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenRecordSlotPicker ov014_021e0ae8_usa_OpenRecordSlotPicker
#define SetControlVisibility target_0200ea20
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define gBgLayers target_021a0ad0
#define SetRecordSlotPickerVisibility target_021e180c
#define MoveControlToControl target_0200ef78
#define DrawEditorPromptBackground target_02038ca0
#define SelectRecordTabItem target_021e1c78
#define SetEntryAnimation target_02011960
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define SetModeIfChanged target_020176c4
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  u8 low : 3, visible : 1, other : 3, disabled : 1;
};
extern "C" {
extern u8 gMessageBank[], target_021e395c[], gBgLayers[],
    target_021e3a08[];
u8 *GetMessageString(u8 *, int);
void SetRecordSlotPickerVisibility(u8 *, int), SetControlVisibility(u8 *, int),
    MoveControlToControl(u8 *, u8 *), DrawEditorPromptBackground(u8 *, u8 *, u8 *),
    target_021e1f4c(u8 *), SelectRecordTabItem(u8 *, int),
    SetEntryAnimation(u8 *, int, int), LoadTwoResources(u8 *),
    LoadScreenTilemap(u8 *, u8 *, int, int), SetModeIfChanged(u8 *, u8 *);
}

extern "C" void OpenRecordSlotPicker(u8 *s, int mode) {
  SetRecordSlotPickerVisibility(s, mode);
  SetControlVisibility(s + 0x4eac, 1);
  SetControlVisibility(s + 0x630c, 0);
  SetControlVisibility(s + 0x647c, 0);
  SetControlVisibility(s + 0x5b04, 0);
  for (int i = 0; i < 4; i++) {
    u8 *widget = s + 0x4f84 + i * 0x170;
    if (!((Flags *)(widget + 32))->disabled) {
      SetControlVisibility(s + 0x5b04, 1);
      s[0x5bc0] = i;
      MoveControlToControl(s + 0x5b04, widget);
      *(int *)(s + 0x12968) = i;
      break;
    }
  }
  DrawEditorPromptBackground(s, s + 0x24d8, GetMessageString(gMessageBank, 0x1a0008));
  if (((Flags *)(s + 0x5b24))->visible) {
    SetControlVisibility(s + 0x5de4, 1);
    target_021e1f4c(s);
    SelectRecordTabItem(s, *(int *)(s + 0x12968));
  } else {
    for (int i = 0; i < 4; i++)
      SetEntryAnimation(s + 0x4f84 + (i + 4) * 0x170, 0, 0);
    SetControlVisibility(s + 0x5de4, 0);
  }
  LoadTwoResources(target_021e395c);
  LoadScreenTilemap(gBgLayers, target_021e3a08, 0, 0);
  SetModeIfChanged(s + 0x22e4, GetMessageString(gMessageBank, 0x1b0000));
}
