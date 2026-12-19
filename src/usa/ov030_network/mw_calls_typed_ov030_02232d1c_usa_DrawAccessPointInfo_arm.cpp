/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetaplist_drawApInfo ov030_02232d1c_usa_DrawAccessPointInfo
#define FX_DivS32 target_0208f7e8
#define DWCi_FNTlClear target_022433a8
#define scenesetaplist_drawAp target_02232dc4
#define scenesetaplist_drapApObj target_02232f3c
#define scenesetaplist_setOffset target_02232fc8
#define PrepareAccessPointSprites_data_0224eaf8 target_0224eaf8
#define PrepareAccessPointSprites_data_0224eafc target_0224eafc
#define InitProfileSprites_data_0224ecac target_0224ecac
#define DWCi_CEINlSetExObj target_022427ac
#define DWCi_CEINlSet target_02242718
#define DWCi_SETTINGlGetSetType target_0223c9e4
#define DWCi_CEINlSetExCell target_022427d8
#define DWCi_CELLlSetPosition target_02242540
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
struct Pt {
  u16 x, y;
};
struct Oam {
  u16 xy[2], attr;
};
struct Screen {
  void *pad[3], *canvas;
  Oam *primary[5], *secondary[5];
  u8 gap[10];
  u16 primaryTiles[3], secondaryTiles[4];
  u8 pad2, count;
};
struct State {
  u16 pad, id;
  Screen *screen;
};
extern "C" {
extern State target_02255738;
extern u8 PrepareAccessPointSprites_data_0224eaf8[], PrepareAccessPointSprites_data_0224eafc[], InitProfileSprites_data_0224ecac[];
extern Pt target_0224ecce[];
extern void **target_0225576c[];
Oam *DWCi_CEINlSetExObj(int, int);
void DWCi_CEINlSet(int, int, Oam *);
int FX_DivS32(int, int);
void DWCi_FNTlClear(void *, int), scenesetaplist_drawAp(int, int),
    scenesetaplist_drapApObj(int, int), target_02243454(void *), scenesetaplist_setOffset();
int DWCi_SETTINGlGetSetType(int);
void *DWCi_CEINlSetExCell(int, int, int);
void DWCi_CELLlSetPosition(void *, int, int, int), target_02242630(void *, int, int);
}
extern "C" void scenesetaplist_drawApInfo() {
  int count, item, i, first, j;
  first = FX_DivS32(target_02255738.id, 28);
  count = target_02255738.screen->count;
  DWCi_FNTlClear(target_02255738.screen->canvas, 0);
  if (count > 5)
    count = 5;
  item = first;
  for (i = 0; i < count; i++, item++)
    scenesetaplist_drawAp(item, i);
  for (j = 0; j < count; j++, first++)
    scenesetaplist_drapApObj(first, j);
  target_02243454(target_02255738.screen->canvas);
  scenesetaplist_setOffset();
}
