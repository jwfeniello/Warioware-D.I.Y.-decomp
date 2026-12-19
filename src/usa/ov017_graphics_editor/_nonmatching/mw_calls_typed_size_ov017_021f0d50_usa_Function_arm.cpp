/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildTextToolImage ov017_021f0d50_usa_Function
#define BuildTextToolImage_data_021ff8f0 target_021ff8f0
#define NNS_G2dFontGetCharWidthsFromIndex target_0208a060
#define FillWords_02095524 target_02095524
#define GetMessageString target_0200c3cc
#define NNS_G2dFontFindGlyphIndex target_0208a018
#define FillCanvas target_01ff8398
#define FillCanvasRect target_01ff842c
#define GetGlyphImage target_021f1290
#define SetCanvasPixel target_01ff89bc
#define BuildTextToolImage_data_021ff932 target_021ff932
#define gMessageBank target_021a2760
#define BuildTextToolImage_data_021ff958 target_021ff958
#define gGraphicsEditTarget target_021a2c94
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))

typedef int (*StepFn)(int *);

extern "C" void FillWords_02095524(int, void *, int);
extern "C" int GetMessageString(void *, int);
extern "C" int NNS_G2dFontFindGlyphIndex(void *, int);
extern "C" void FillCanvas(void *, int);
extern "C" void FillCanvasRect(void *, int, int, int, int, int);
extern "C" u8 *GetGlyphImage(void *, int);
extern "C" s8 *NNS_G2dFontGetCharWidthsFromIndex(void *, int);
extern "C" void SetCanvasPixel(void *, int, int, int);
extern "C" u8 BuildTextToolImage_data_021ff932[];
extern "C" u8 gMessageBank[];
extern "C" u8 BuildTextToolImage_data_021ff958[];
extern "C" s32 BuildTextToolImage_data_021ff8f0[4];
extern "C" s32 gGraphicsEditTarget;

/* The glyph block of a font: cell width and height in its first two bytes.
 * */
static inline u8 *hdr(u8 *obj) { return *(u8 **)(*(u8 **)obj + 8); }

/* Makes the chosen character the brush of the text tool: draws its glyph in
 * the font style, size and colour, turned and mirrored as the orientation
 * says (in a comic with an outline), and as the tool icon on the sprites of
 * `arg`. */
extern "C" void BuildTextToolImage(u8 *self, int arg) {
  u8 *d = self + 0x1d000;
  u16 sl = *(u16 *)(BuildTextToolImage_data_021ff932 + I32(d, 0xe34) * 6 + I32(d, 0xe38) * 2);
  U16(self, 0x1de50) = sl;
  U16(self, 0x1de52) = sl;
  u8 *buf = self + 0x1de54;
  I32(d, 0xe4c) = (s32)buf;
  I32(d, 0xe48) = 0;
  u8 *obj = self + 0x2504 + I32(d, 0xe38) * 8;
  FillWords_02095524(0, buf, U16(self, 0x1de50) * U16(self, 0x1de52));
  int st = GetMessageString(gMessageBank, S16(self, 0x51fa) + 0xe001d);
  for (int i = 0; i < I32(d, 0xe24); i++) {
    for (int j = 0; j < 11; j++)
      ((StepFn)I32(obj, 4))(&st);
    st++;
  }
  for (int i = 0; i < S16(self, 0x1de20); i++)
    ((StepFn)I32(obj, 4))(&st);
  int ch = NNS_G2dFontFindGlyphIndex(obj, ((StepFn)I32(obj, 4))(&st));
  FillCanvas(self + 0x2574, 0);
  FillCanvasRect(self + 0x2574, 4, 4, 0x18, 0x18, BuildTextToolImage_data_021ff958[d[0xe3c] - 1]);
  if (ch != 0xffff) {
    u8 *bits = GetGlyphImage(obj, ch);
    int h = NNS_G2dFontGetCharWidthsFromIndex(obj, ch)[2];
    int w = hdr(obj)[1];
    int r6 = NNS_G2dFontGetCharWidthsFromIndex(obj, ch)[0];
    int ox = (sl - w) / 2;
    int sx = (0x20 - w) / 2;
    int oy = (sl - h) / 2;
    int sy = (0x20 - h) / 2;
    int mode = I32(d, 0xe30);
    if (mode == 1 || mode == 3) {
      int t = ox;
      ox = oy;
      oy = t;
      t = sx;
      sx = sy;
      sy = t;
    }
    int bit = 0;
    u8 *base = buf + oy;
    int lim = sl - 2;
    int fp, r8;
    for (int y = 0; y < hdr(obj)[1]; y++) {
      int ry = (w - 1) - y;
      int hm = h - 1;
      for (int x = 0; x < hdr(obj)[0]; x++) {
        if ((u8)(*bits << bit) & 0x80) {
          switch (I32(d, 0xe30)) {
          case 0:
            fp = y;
            r8 = d[0xe2c] ? hm - (x + r6) : x + r6;
            break;
          case 1:
            r8 = ry;
            fp = d[0xe2c] ? hm - (x + r6) : x + r6;
            break;
          case 2:
            fp = ry;
            r8 = d[0xe2c] ? x + r6 : hm - (x + r6);
            break;
          case 3:
            r8 = y;
            fp = d[0xe2c] ? x + r6 : hm - (x + r6);
            break;
          }
          int row = ox + fp;
          int rowoff = sl * row;
          base[r8 + rowoff] = d[0xe3c];
          SetCanvasPixel(self + 0x2574, sy + r8, sx + fp, d[0xe3c]);
          if (gGraphicsEditTarget == 2) {
            s32 n[4];
            n[0] = BuildTextToolImage_data_021ff8f0[0];
            n[1] = BuildTextToolImage_data_021ff8f0[1];
            n[2] = BuildTextToolImage_data_021ff8f0[2];
            n[3] = BuildTextToolImage_data_021ff8f0[3];
            if (r8 >= 1)
              n[0] = oy + r8 - 1 + rowoff;
            if (r8 <= lim)
              n[1] = oy + r8 + 1 + rowoff;
            if (fp >= 1)
              n[2] = sl * (row - 1) + (oy + r8);
            if (fp <= lim)
              n[3] = sl * (row + 1) + (oy + r8);
            for (int k = 0; k < 4; k++) {
              int idx = n[k];
              if (idx >= 0 && buf[idx] == 0) {
                if (d[0xe3c] == 1)
                  buf[idx] = 0xe;
                else
                  buf[idx] = 1;
              }
            }
          }
        }
        if (bit == 7) {
          bit = 0;
          bits++;
        } else {
          bit++;
        }
      }
    }
  }
  d[0xdec] = 1;
  I32(d, 0xdf0) = arg;
}
