/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenObjectSizePicker ov017_021fd7f8_usa_OpenFrameSizePicker
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define gSaveManagerHigh target_021cad24
#define GetFreeObjectTileCount target_0203135c
#define SquarePlusOne16 target_02031868
#define DrawEditorPromptBackground target_02038ca0
#define DrawFrameSizePickerTilemap_021fe378 target_021fe378
#define GetSpriteTileOffsetForEngine target_020168f8
#define DrawTileGraphicToLayers target_020169b0
#define DrawTiledWindow target_0200910c
#define MoveControlToControl target_0200ef78
#define SetModeIfChanged target_020176c4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern u8 gMessageBank[];
extern u8 target_021a0b20[]; /* the tilemap the background's window frame is drawn into */
unsigned short GetFreeObjectTileCount(u8 *);
/* (n + 1) squared: the 16x16 cells of one frame of an object of size n. */
unsigned SquarePlusOne16(int);
u8 *GetMessageString(u8 *, int);
void SetEntryAnimation(void *, int, int), DrawEditorPromptBackground(GraphicsObjectMenu *, GraphicsSurface *, u8 *),
    DrawFrameSizePickerTilemap_021fe378(GraphicsObjectMenu *), GetSpriteTileOffsetForEngine(GraphicsTileLayer *),
    DrawTileGraphicToLayers(GraphicsTileLayer *, int, int, int, int, int, int),
    DrawTiledWindow(u8 *, int, int, int, int, GraphicsImageC *),
    MoveControlToControl(GraphicsWidget *, void *), SetControlVisibility(void *, int),
    SetModeIfChanged(u8 *, u8 *);
}

#define GAME_BYTE_3101 0x3101          /* as in wwdiy/microgame.h; meaning unknown */
#define PROMPT_CHOOSE_SIZE 0x100012
#define HELP_SIZE_PICKER 0x110007
#define OBJECT_SIZES 4

/* Opens the object size picker: greys out (animation 1) each size whose
 * frame does not fit the free object tiles, draws prompt 0x100012 and the
 * picker's tilemap, and while game byte 0x3101 is 0 redraws the background
 * layer with a window frame around it. Moves the cursor onto objectSize,
 * shows it on sizeIcon, shows the picker with the name and counter panels
 * and hides the other screens, and sets help message 0x110007. */
extern "C" void OpenObjectSizePicker(GraphicsObjectMenu *menu) {
  int i;
  u8 **owner = &gSaveManagerHigh.game;
  for (i = 0; i < OBJECT_SIZES; i++) {
    unsigned have = GetFreeObjectTileCount(*owner);
    /* A bool set from a conditional: testing the comparison directly
     * compiles differently. */
    bool enough = (have >= SquarePlusOne16(i)) ? 1 : 0;
    if (!enough)
      SetEntryAnimation(&menu->sizePickerWidgets[i], 1, 0);
  }
  DrawEditorPromptBackground(menu, &menu->promptImage, GetMessageString(gMessageBank, PROMPT_CHOOSE_SIZE));
  DrawFrameSizePickerTilemap_021fe378(menu);
  if (!(*owner)[GAME_BYTE_3101]) {
    GetSpriteTileOffsetForEngine(&menu->backgroundLayer);
    DrawTileGraphicToLayers(&menu->backgroundLayer, 4, 4, 1, 1, 0, 0);
    DrawTiledWindow(target_021a0b20, 3, 3, 26, 18, &menu->tilemaps[5]);
  }
  SetEntryAnimation(&menu->sizePickerWidgets[SIZE_PICKER_CURSOR], 0, menu->objectSize);
  MoveControlToControl(&menu->sizePickerWidgets[SIZE_PICKER_CURSOR], &menu->sizePickerWidgets[menu->objectSize]);
  SetEntryAnimation(&menu->sizeIcon, 0, menu->objectSize);
  SetControlVisibility(&menu->nameEditor, 0);
  SetControlVisibility(&menu->menuList, 0);
  SetControlVisibility(&menu->animationList, 0);
  SetControlVisibility(&menu->objectList, 0);
  SetControlVisibility(&menu->resizePanel, 0);
  SetControlVisibility(&menu->sizePickerList, 1);
  SetControlVisibility(&menu->slidePanel, 1);
  SetControlVisibility(&menu->modeIconList, 1);
  SetControlVisibility(&menu->sourceNameList, 1);
  SetControlVisibility(&menu->framePanel, 1);
  SetControlVisibility(&menu->costList, 1);
  SetControlVisibility(&menu->digitList, 0);
  SetControlVisibility(&menu->previewList, 0);
  SetControlVisibility(&menu->listC3B8, 0);
  SetControlVisibility(&menu->sizeIconList, 1);
  SetModeIfChanged(menu->helpText, GetMessageString(gMessageBank, HELP_SIZE_PICKER));
}
