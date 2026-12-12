/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRecordCardLabels ov007_021e30b0_usa_DrawRecordCardLabels
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define NNS_G2dTextCanvasInit target_0203734c
#define DrawOrientedText target_020175e4
#define CopyCanvasToVram target_01ff8724
#define GetSpriteTileNumber target_0200aa84
#define gFont target_021a0a38
#define DrawSpriteText_0203753c target_0203753c
#define SetEntryAnimation target_02011960
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define FormatRecordLabelText target_02042e48
#define DestructImageBuffer target_01ff81fc
/* NAMES END */
typedef unsigned char u8;
typedef void (*Clear)(u8 *, int);
extern "C" {
extern u8 gFont[], target_021a0a30[];
void DrawSpriteText_0203753c(u8 *, u8 *), NNS_G2dCharCanvasInitForOBJ1D(u8 *, u8 *, int, int, int),
    NNS_G2dTextCanvasInit(u8 *, u8 *, u8 *, int, int),
    DrawOrientedText(u8 *, int, int, int, int, u8 *),
    SetSpriteAnimationIndex(u8 *, short), SetControlVisibility(u8 *, int),
    SetEntryAnimation(u8 *, int, int), ConstructImageBuffer(u8 *),
    InitCanvasSurface(u8 *, int, int), FormatRecordLabelText(u8 *, u8 *, int),
    CopyCanvasToVram(u8 *, int, int), DestructImageBuffer(u8 *);
int GetSpriteTileNumber(u8 *);
}

extern "C" void DrawRecordCardLabels(u8 *s) {
  u8 *rec = *(u8 **)(s + 0x11fb0);
  rec[0x34] = 0;
  DrawSpriteText_0203753c(s + 0xe9ac, rec + 0x1c);
  int t = GetSpriteTileNumber(s + 0xebe4);
  u8 outer[24];
  NNS_G2dCharCanvasInitForOBJ1D(outer, (u8 *)0x6600000 + t * 128, 8, 2, 4);
  (*(Clear **)(outer + 20))[1](outer, 0);
  u8 context[16];
  NNS_G2dTextCanvasInit(context, outer, gFont, 0, 1);
  rec = *(u8 **)(s + 0x11fb0);
  rec[0x5a] = 0;
  DrawOrientedText(context, 32, 9, 1, 0x212, rec + 0x48);
  SetSpriteAnimationIndex(s + 0xf034, (short)((*(u8 **)(s + 0x11fb0))[0x101] + 52));
  if ((*(u8 **)(s + 0x11fb0))[0x100]) {
    SetSpriteAnimationIndex(s + 0xf1a4, 71);
    SetControlVisibility(s + 0xf0dc, 1);
  } else {
    SetSpriteAnimationIndex(s + 0xf1a4, 72);
    SetControlVisibility(s + 0xf0dc, 0);
  }
  SetEntryAnimation(s + 0xec8c, (*(u8 **)(s + 0x11fb0))[0xa5], 0);
  if (!(*(u8 **)(s + 0x11fb0))[0xa5]) {
    u8 buffer[40];
    ConstructImageBuffer(buffer);
    InitCanvasSurface(buffer, 8, 4);
    int tile = GetSpriteTileNumber(s + 0xeec4);
    u8 inner[24];
    NNS_G2dCharCanvasInitForOBJ1D(inner, *(u8 **)(buffer + 4), 8, 4, 4);
    (*(Clear **)(inner + 20))[1](inner, 0);
    u8 label[16];
    NNS_G2dTextCanvasInit(label, inner, target_021a0a30, 0, 2);
    rec = *(u8 **)(s + 0x11fb0);
    rec[0x47] = 0;
    u8 text[256];
    FormatRecordLabelText(text, rec + 0x35, 1);
    DrawOrientedText(label, 32, 16, 14, 0x412, text);
    CopyCanvasToVram(buffer, 40, tile * 128);
    SetControlVisibility(s + 0xedfc, 1);
    DestructImageBuffer(buffer);
  } else
    SetControlVisibility(s + 0xedfc, 0);
  int row = *(int *)(s + 0x11c40);
  int group = *(int *)((s + row * 4) + 0x11c44);
  u8 *item = s + group * 8;
  int slot = *(int *)(item + 0x11388) * 18 + *(int *)(item + 0x1138c);
  CopyCanvasToVram(s + 0x17418 + slot * 40, 36, 0x3000);
}
