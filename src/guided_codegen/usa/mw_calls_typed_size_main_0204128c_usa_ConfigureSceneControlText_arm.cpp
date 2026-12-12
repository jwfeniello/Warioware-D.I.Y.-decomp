/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureSceneControlText main_0204128c_usa_ConfigureSceneControlText
#define GetCharacterSpriteWidth target_020406a0
#define SetLetterAndNumberSprites target_02041808
#define DrawDateTimeSprites target_020419f4
#define GetControlTextId target_02042cfc
#define gFont target_021a0a38
#define LayoutTextControlTilemap target_02041be4
#define DrawAlignedSpriteLabel target_02041598
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define SetTextPositionOffset target_020424a0
#define GetTextMaxLineWidth target_0200b738
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern signed char target_020b8038[];
extern u8 gFont[];
void LayoutTextControlTilemap(u8 *), SetLetterAndNumberSprites(u8 *, int, int, u8 *),
    DrawDateTimeSprites(u8 *, void *, int, int, int),
    DrawAlignedSpriteLabel(u8 *, void *, u8 *, int, int, int, int, int, int, int),
    SetControlVisibility(void *, int), SetEntryAnimation(void *, int, int),
    SetTextPositionOffset(u8 *, void *, int);
int GetControlTextId(u8 *, u8 *), GetCharacterSpriteWidth(int),
    GetTextMaxLineWidth(u8 *, int, u8 *);
}

extern "C" void ConfigureSceneControlText(u8 *control,
                                                            u8 *data) {
  if (!data)
    return;
  control[0x1d0] = data[0xa8] % 8;
  control[0x1d1] = data[0xa9] % 8;
  control[0x1d2] = data[0xa6] % 9;
  control[0x1d3] = data[0xa7] % 8;
  if (control[0x1d2] == 8) {
    control[0x1d0] = 8;
    control[0x1d1] = 8;
    control[0x1d3] = 8;
  }
  LayoutTextControlTilemap(control);
  switch (*(int *)(control + 0x1c8)) {
  case 0: {
    SetLetterAndNumberSprites(control, control[0x1d1],
                    target_020b8038[*(int *)(control + 0x1c8)], data);
    int count = GetControlTextId(control, data);
    int alternate = GetCharacterSpriteWidth(control[0x1d1]) == 1;
    DrawDateTimeSprites(control, control + 0x270, count, (u8)alternate, 1);
    break;
  }
  case 2: {
    int style = GetCharacterSpriteWidth(control[0x1d0]);
    if (*(void **)(control + 0x224)) {
      data[0x5a] = 0;
      DrawAlignedSpriteLabel(control, *(void **)(control + 0x224), data + 0x48, 8, 2,
                      style, 0, 0, 1, 0);
    }
    if (*(void **)(control + 0x228)) {
      SetControlVisibility(*(void **)(control + 0x228), 1);
      SetEntryAnimation(*(void **)(control + 0x228), 0, style == 1);
      data[0x5a] = 0;
      int width = GetTextMaxLineWidth(gFont, 0, data + 0x48);
      SetTextPositionOffset(control, *(void **)(control + 0x228), 56 - width);
    }
    SetLetterAndNumberSprites(control, control[0x1d0],
                    target_020b8038[*(int *)(control + 0x1c8)], data);
    int count = GetControlTextId(control, data);
    int alternate = GetCharacterSpriteWidth(control[0x1d0]) == 1;
    DrawDateTimeSprites(control, control + 0x270, count, (u8)alternate, 1);
    break;
  }
  }
}
