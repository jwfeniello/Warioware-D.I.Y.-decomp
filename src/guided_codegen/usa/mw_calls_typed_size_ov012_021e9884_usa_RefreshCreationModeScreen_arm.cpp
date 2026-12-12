/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshCreationModeScreen ov012_021e9884_usa_RefreshCreationModeScreen
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
#define QueueCanvasToVram target_01ff87cc
#define GetSpriteTileNumber target_0200aa84
#define gSaveManagerHigh target_021cad24
#define UpdateCreationModeTabText target_021e9b10
#define LoadCreationObjectPreview target_021e7150
#define DrawEditorTextFieldSprites target_021e74ec
#define DrawCreatorNameText target_021e7594
#define DrawCreationModeBackgrounds target_021e787c
#define SelectCreationModeTab target_021e7b80
#define RefreshCreationModeStatusDisplay target_021e7c8c
#define DrawSongOverviewNotes target_021e8c5c
#define ShowCreationModeEntryControl target_021e8370
#define PositionCreationModeTabControls target_021e9280
#define LayoutCreationModePanels target_021e9324
#define ResetCreationPreviewControls target_021e2acc
/* NAMES END */
typedef unsigned char u8;
struct Owner {
  u8 pad[0xb2c];
  u8 *save;
};
struct Flags {
  unsigned short low : 10, priority : 2, high : 4;
};
extern "C" {
extern Owner gSaveManagerHigh;
extern int gScreens[], target_021a2cb0, target_021a2ca4;
void SetControlVisibility(u8 *, int), QueueCanvasToVram(u8 *, int, int);
int GetSpriteTileNumber(u8 *);
void UpdateCreationModeTabText(u8 *);
void LoadCreationObjectPreview(u8 *);
void DrawEditorTextFieldSprites(u8 *);
void DrawCreatorNameText(u8 *);
void DrawCreationModeBackgrounds(u8 *);
void SelectCreationModeTab(u8 *);
void RefreshCreationModeStatusDisplay(u8 *);
void DrawSongOverviewNotes(u8 *);
void ShowCreationModeEntryControl(u8 *, int);
void PositionCreationModeTabControls(u8 *, int);
void LayoutCreationModePanels(u8 *, int);
void ResetCreationPreviewControls(u8 *, int);
}
struct Slot {
  u8 pad[0x164];
  Flags flags;
  u8 rest[14];
};

extern "C" void RefreshCreationModeScreen(u8 *scene) {
  *(int *)(scene + 0x1e824) = gSaveManagerHigh.save[0xe605];
  for (int i = 0; i < 4; i++) {
    u8 priority = i == target_021a2cb0 ? 0 : 1;
    ((Slot *)(scene + 0x297c))[i].flags.priority = priority;
  }
  UpdateCreationModeTabText(scene);
  switch (*(short *)(scene + 0x296a)) {
  case 0:
  case 2:
    gScreens[76] = 0;
    gScreens[98] = 5;
    break;
  case 1:
    gScreens[76] = 0;
    gScreens[98] = 1;
    break;
  }
  LoadCreationObjectPreview(scene);
  switch (*(short *)(scene + 0x296a)) {
  case 2:
    DrawEditorTextFieldSprites(scene);
    break;
  case 3:
    DrawCreatorNameText(scene);
    break;
  }
  DrawCreationModeBackgrounds(scene);
  SelectCreationModeTab(scene);
  RefreshCreationModeStatusDisplay(scene);
  ShowCreationModeEntryControl(scene, 1);
  PositionCreationModeTabControls(scene, 1);
  LayoutCreationModePanels(scene, 1);
  DrawSongOverviewNotes(scene);
  ResetCreationPreviewControls(scene, 0);
  SetControlVisibility(scene + 39076, *(short *)(scene + 0x296a) == 0);
  SetControlVisibility(scene + 68100, *(short *)(scene + 0x296a) == 1);
  SetControlVisibility(scene + 96412, *(short *)(scene + 0x296a) == 2);
  SetControlVisibility(scene + 121780,
                  *(short *)(scene + 0x296a) == 2 && target_021a2ca4 == 1);
  SetControlVisibility(scene + 97732, *(short *)(scene + 0x296a) == 3);
  SetControlVisibility(scene + 0x182ec, 0);
  switch (*(short *)(scene + 0x296a)) {
  case 0:
    QueueCanvasToVram(scene + 0x25f0, 24, GetSpriteTileNumber(scene + 0x17a3c) << 7);
    break;
  case 2:
    QueueCanvasToVram(scene + 0x2618, 24, GetSpriteTileNumber(scene + 0x17a3c) << 7);
    break;
  }
}
