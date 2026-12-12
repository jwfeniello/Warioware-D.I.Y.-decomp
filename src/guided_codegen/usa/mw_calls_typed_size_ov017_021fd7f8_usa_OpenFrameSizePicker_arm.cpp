/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenFrameSizePicker ov017_021fd7f8_usa_OpenFrameSizePicker
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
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
struct Widget {
  u8 bytes[368];
};
extern "C" {
extern u8 target_021cad24[], gMessageBank[], target_021a0b20[];
unsigned short GetFreeObjectTileCount(u8 *);
unsigned SquarePlusOne16(int);
u8 *GetMessageString(u8 *, int);
void SetEntryAnimation(void *, int, int), DrawEditorPromptBackground(u8 *, u8 *, u8 *),
    DrawFrameSizePickerTilemap_021fe378(u8 *), GetSpriteTileOffsetForEngine(u8 *),
    DrawTileGraphicToLayers(u8 *, int, int, int, int, int, int),
    DrawTiledWindow(u8 *, int, int, int, int, u8 *),
    MoveControlToControl(u8 *, void *), SetControlVisibility(u8 *, int),
    SetModeIfChanged(u8 *, u8 *);
}
extern "C" u8 *target_021cb850;

extern "C" void OpenFrameSizePicker(u8 *s) {
  int i;
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  for (i = 0; i < 4; i++) {
    unsigned have = GetFreeObjectTileCount(*owner);
    bool enough = (have >= SquarePlusOne16(i)) ? 1 : 0;
    if (!enough)
      SetEntryAnimation(&((Widget *)(s + 0x8018))[i], 1, 0);
  }
  DrawEditorPromptBackground(s, s + 0x24d8, GetMessageString(gMessageBank, 0x100012));
  DrawFrameSizePickerTilemap_021fe378(s);
  if (!(*owner)[0x3101]) {
    GetSpriteTileOffsetForEngine(s + 0x1b224);
    DrawTileGraphicToLayers(s + 0x1b224, 4, 4, 1, 1, 0, 0);
    DrawTiledWindow(target_021a0b20, 3, 3, 26, 18, s + 0x2654);
  }
  SetEntryAnimation(s + 0x85d8, 0, s[0xfbc0]);
  MoveControlToControl(s + 0x85d8, &((Widget *)(s + 0x8018))[s[0xfbc0]]);
  SetEntryAnimation(s + 0xf108, 0, s[0xfbc0]);
  SetControlVisibility(s + 64472, 0);
  SetControlVisibility(s + 9848, 0);
  SetControlVisibility(s + 13744, 0);
  SetControlVisibility(s + 26472, 0);
  SetControlVisibility(s + 35368, 0);
  SetControlVisibility(s + 32576, 1);
  SetControlVisibility(s + 36688, 1);
  SetControlVisibility(s + 39112, 1);
  SetControlVisibility(s + 39696, 1);
  SetControlVisibility(s + 40648, 1);
  SetControlVisibility(s + 41600, 1);
  SetControlVisibility(s + 43288, 0);
  SetControlVisibility(s + 44976, 0);
  SetControlVisibility(s + 50104, 0);
  SetControlVisibility(s + 61488, 1);
  SetModeIfChanged(s + 0x22e4, GetMessageString(gMessageBank, 0x110007));
}
