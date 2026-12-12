/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCommandDescription ov019_021f4abc_usa_DrawCommandDescription
#define gEditorSpaceText target_0220f360
#define gMessageBank target_021a2760
#define ShowDescriptionBalloon target_021f8fe4
#define CopyUppercaseMessage target_0200c404
#define ExpandTextMarkers target_0200c084
#define GetObjectName target_02030f94
#define gSaveManagerHigh target_021cad24
#define MemClear target_020b68d0
#define GetMessageString target_0200c3cc
#define InitTextStringBuffer target_0200c034
#define FreeTextStringBuffer target_0200c05c
#define SetMessageArg target_0200c250
#define ReadRuleBits target_0202d690
#define ReadSignedRuleBits target_0202d6f8
#define ClampUnsigned_021e389c target_021e389c
#define GetObjectArtName target_02031018
#define GetObjectArtFrameCount target_02031458
#define ProcessScriptOperandWidth target_0200b9d8
#define DrawTaggedTextOptionallyCentered target_0200bfd4
#define CopyTextUntilMarker target_0200b574
#define MeasureTextLine target_0200b678
#define DrawPositionPreviewIcon target_02205e54
#define DrawRegionPreviewIcon target_02205fc4
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;

struct MsgBuilder {
  u32 head;
  void *str;
  u8 rest[0x44];
};

extern "C" {
extern u8 gMessageBank[];
extern u8 target_021a0a50[];
extern u8 gSaveManagerHigh[];
extern u16 gEditorSpaceText[];
void MemClear(void *, int);
void *GetMessageString(void *, int);
void *CopyUppercaseMessage(void *, void *, int, int);
void InitTextStringBuffer(MsgBuilder *);
void FreeTextStringBuffer(MsgBuilder *);
void SetMessageArg(MsgBuilder *, int, void *);
void ExpandTextMarkers(MsgBuilder *, void *);
int ReadRuleBits(void *, int, int);
int ReadSignedRuleBits(void *, int, int);
int ClampUnsigned_021e389c(int, int, int);
void *GetObjectName(u32, int);
void *GetObjectArtName(u32, u32, int);
int GetObjectArtFrameCount(u32, u32, int);
void ProcessScriptOperandWidth(void);
int DrawTaggedTextOptionallyCentered(int, int, int, int, void *, void (*)(void), int, int);
void CopyTextUntilMarker(void *, void *, int);
int MeasureTextLine(void *, int, void *, int);
void DrawPositionPreviewIcon(u8 *, int, int, int, int, int);
void DrawRegionPreviewIcon(u8 *, int, int, int, int, int, int, int);
void ShowDescriptionBalloon(u8 *, int, int, int);
}

#define BITS(pos, n, mx) ClampUnsigned_021e389c(ReadRuleBits(bits, pos, n), 0, mx)
#define SBITS(pos) ((s16)ReadSignedRuleBits(bits, pos, 10))
#define MSG(id) GetMessageString(gMessageBank, id)
#define SETP(i, v) SetMessageArg(&mb, i, v)
#define CAD (*(u32 *)(gSaveManagerHigh + 0xb2c))
#define SBF (*(u32 *)(self + 0x2b768))
#define SET_ITEM(pos, mx)                                                     \
  do {                                                                        \
    int v_ = BITS(pos, 4, mx);                                                \
    SETP(2, GetObjectName(CAD, v_));                                        \
  } while (0)
#define SET_ITEM_IF(pos, mx1, mx2)                                            \
  do {                                                                        \
    SETP(2, p4);                                                              \
    if (BITS(pos, 4, mx1) != 15)                                              \
      SET_ITEM(pos, mx2);                                                     \
  } while (0)
#define SET_COUNT(v)                                                          \
  do {                                                                        \
    int c_ = (v);                                                             \
    SETP(3, GetObjectArtName(CAD, SBF, c_));                                   \
  } while (0)
#define WIDTH(buf, src, n)                                                    \
  (CopyTextUntilMarker(buf, src, n), ExpandTextMarkers(&mb, buf),                  \
   MeasureTextLine(target_021a0a50, 0, mb.str, 0))
#define DRAW2(buf, n, pa, pb)                                                 \
  do {                                                                        \
    int a_ = SBITS(pa);                                                       \
    int b_ = SBITS(pb);                                                       \
    int w_ = WIDTH(buf, sl, n);                                               \
    DrawPositionPreviewIcon(self, b_, a_, arg5, base + w_, arg7 - 2);                 \
  } while (0)
#define DRAW4(buf, n, pa, pb, pc, pd)                                         \
  do {                                                                        \
    int a_ = SBITS(pa);                                                       \
    int b_ = SBITS(pb);                                                       \
    int c_ = SBITS(pc);                                                       \
    int d_ = SBITS(pd);                                                       \
    int w_ = WIDTH(buf, sl, n);                                               \
    DrawRegionPreviewIcon(self, d_, c_, b_, a_, arg5, base + w_, arg7 - 2);         \
  } while (0)

extern "C" int DrawCommandDescription(
    u8 *self, int draw, void *bits, int alt, int arg4, int arg5, int arg6,
    int arg7, u8 arg8, void *arg9) {
  u16 out[0x40];
  MsgBuilder mb;
  u16 nameBuf[0x80];
  u16 itemBuf[0x80];
  u16 b1[0x20], b2[0x20], b3[0x20], b4[0x20], b5[0x20], b6[0x20], b7[0x20];
  void *p4;
  void *p5;
  void *sl;
  int sub;
  int r;

  MemClear(out, 0x80);
  p4 = MSG(0x1401a8);
  p5 = MSG(0x1401a9);
  InitTextStringBuffer(&mb);
  SETP(0, arg9);
  sl = 0;

  switch (BITS(0, 4, 8)) {
  case 1:
    switch (BITS(4, 4, 6)) {
    case 0:
      SETP(8, p5);
      SETP(10, p5);
      switch (BITS(8, 2, 2)) {
      case 0:
        switch (BITS(0x24, 2, 3)) {
        case 0:
          sl = MSG(0x1400d6);
          SETP(9, MSG(BITS(0x3a, 4, 7) + 0x1400ba));
          break;
        case 1:
          sl = MSG(0x1400db);
          break;
        case 2:
          sl = MSG(0x1400d7);
          break;
        default:
          sl = MSG(0x1400d6);
          SETP(9, p4);
          break;
        }
        break;
      case 1:
        switch (BITS(0xa, 2, 1)) {
        case 0:
          switch (BITS(0x24, 2, 3)) {
          case 0:
            sl = MSG(0x1400d9);
            SETP(9, MSG(BITS(0x3a, 4, 7) + 0x1400ba));
            break;
          case 1:
            sl = MSG(0x1400dd);
            break;
          case 2:
            sl = MSG(0x1400da);
            break;
          default:
            sl = MSG(0x1400d9);
            SETP(9, p4);
            break;
          }
          break;
        case 1:
          switch (BITS(0x24, 2, 3)) {
          case 0:
            sl = MSG(0x1400d8);
            SET_ITEM_IF(0xc, 0xe, 0xe);
            SETP(9, MSG(BITS(0x3a, 4, 7) + 0x1400ba));
            break;
          case 1:
            sl = MSG(0x1400dc);
            SET_ITEM_IF(0xc, 0xe, 0xe);
            break;
          case 2:
            sl = MSG(0x1400de);
            SET_ITEM_IF(0xc, 0xe, 0xe);
            break;
          default:
            sl = MSG(0x1400d8);
            SET_ITEM_IF(0xc, 0xe, 0xe);
            SETP(9, p4);
            break;
          }
          break;
        default:
          sl = MSG(0x1400d6);
          SETP(9, p4);
          break;
        }
        break;
      default:
        sl = MSG(0x1400d6);
        SETP(9, p4);
        break;
      }
      break;
    case 1:
      sl = MSG(0x1400d2);
      break;
    case 2:
      switch (BITS(8, 4, 2)) {
      case 0:
        switch (BITS(0xc, 3, 1)) {
        case 0:
          sl = MSG(0x1400c7);
          break;
        case 1:
          sl = MSG(0x1400ca);
          break;
        }
        SETP(10, p5);
        break;
      case 1:
        sl = MSG(0x1400c8);
        SET_ITEM_IF(0x12, 0xf, 0xe);
        break;
      default:
        sl = MSG(0x1400c9);
        SETP(1, p4);
        break;
      }
      break;
    case 3:
      sl = MSG(0x1400c2);
      SET_ITEM_IF(8, 0xf, 0xf);
      break;
    case 4:
      if (BITS(8, 4, 4) == 4) {
        sl = MSG(0x1400ec);
        SETP(8, p4);
      } else {
        sl = MSG(0x1400eb);
        SETP(8, p5);
      }
      break;
    case 5:
      sl = MSG(0x1400b9);
      SET_ITEM_IF(8, 0xf, 0xf);
      break;
    default:
      sl = gEditorSpaceText;
      break;
    }
    break;
  case 2:
    SETP(2, GetObjectName(CAD, SBF));
    if (BITS(4, 8, 2) != 2) {
      sl = MSG(BITS(4, 8, 2) + 0x140143);
    } else {
      sl = MSG(0x140145);
      SETP(1, p4);
    }
    break;
  case 3:
    sl = MSG(0x1400b8);
    break;
  case 4:
    if (alt == 0) {
      if (BITS(0xc, 8, 4) == 4) {
        sl = MSG(0x1401b0);
        SETP(3, p4);
      } else if (BITS(0x14, 8, 3) == 3) {
        sl = MSG(0x1401b1);
        SET_COUNT(BITS(0xc, 8, 4));
        SETP(1, p4);
      } else {
        int c = BITS(0xc, 8, 4);
        if (GetObjectArtFrameCount(CAD, SBF, c) >= 2) {
          sl = MSG(BITS(0x14, 8, 2) + 0x1401ad);
          SET_COUNT(BITS(0xc, 8, 4));
        } else {
          sl = MSG(0x1401b2);
          SET_COUNT(BITS(0xc, 8, 4));
        }
      }
    } else {
      switch (BITS(4, 8, 2)) {
      case 0:
        sl = MSG(0x1400a6);
        if (BITS(0xc, 8, 4) == 4) {
          SETP(3, p4);
        } else {
          SET_COUNT(BITS(0xc, 8, 4));
        }
        break;
      case 1:
        sl = MSG(0x1400a7);
        break;
      default:
        sl = gEditorSpaceText;
        break;
      }
    }
    break;
  case 5:
    if (BITS(0xc, 8, 8) != 8) {
      sl = MSG(0x140142);
      int a = BITS(4, 8, 7);
      int b = BITS(0xc, 8, 8);
      SETP(4, CopyUppercaseMessage(gMessageBank, nameBuf, 0x100,
                              b + a * 8 + 0x140102));
    } else {
      sl = MSG(0x140142);
      SETP(4, p4);
    }
    break;
  case 6:
    if (BITS(4, 8, 4) != 4) {
      sl = MSG(0x1400ab);
      SETP(5, CopyUppercaseMessage(gMessageBank, itemBuf, 0x100,
                              BITS(4, 8, 4) + 0x1400ac));
    } else {
      sl = MSG(0x1400ab);
      SETP(5, p4);
    }
    break;
  case 7:
    switch (BITS(4, 3, 2)) {
    case 0:
      switch (BITS(7, 3, 2)) {
      case 0:
        sl = MSG(0x1401b3);
        SETP(8, p5);
        break;
      case 1:
        sl = MSG(0x1401b6);
        SETP(8, p5);
        break;
      default:
        sl = MSG(0x1401b5);
        SETP(1, p4);
        break;
      }
      break;
    case 1:
      sl = MSG(0x1401b4);
      SETP(2, p4);
      if (BITS(0xd, 4, 0xf) != 15 && BITS(0xd, 4, 0xf) != -1)
        SET_ITEM(0xd, 0xe);
      break;
    default:
      sl = gEditorSpaceText;
      break;
    }
    break;
  case 8:
    sl = gEditorSpaceText;
    break;
  }

  int custom = BITS(0x44, 2, 2) == 1;
  if (custom)
    sl = MSG(arg8 + 0x1401ab);

  if (draw != 0 && sl != 0) {
    ExpandTextMarkers(&mb, sl);
    int base = DrawTaggedTextOptionallyCentered(arg4, arg6, arg7, 2, mb.str, ProcessScriptOperandWidth,
                               0, arg8);
    int show = 0;
    int blank = 0;
    int bad = 0;
    int len = 0;
    if (!custom) {
      switch (BITS(0, 4, 8)) {
      case 1:
        switch (BITS(4, 4, 6)) {
        case 0:
          sub = BITS(8, 2, 2);
          if (sub == 0 || sub == 1) {
            r = BITS(0x24, 2, 3);
            if (r != 0 && r != 1) {
              if (r == 2) {
                DRAW2(b1, 10, 0x30, 0x26);
              } else {
                show = 1;
                len = 9;
              }
            }
          }
          sub = BITS(8, 2, 2);
          if (sub == 0)
            break;
          if (sub == 1) {
            r = BITS(0xa, 2, 1);
            if (r == 0) {
              DRAW2(b2, 8, 0x1a, 0x10);
            } else if (r != 1) {
              show = 1;
              len = 9;
            }
          } else {
            show = 1;
            len = 9;
          }
          break;
        case 1:
          break;
        case 2:
          switch (BITS(8, 4, 2)) {
          case 0:
            switch (BITS(0xc, 3, 1)) {
            case 0:
              if (SBITS(0x16) == -0x200) {
                blank = 1;
                len = 10;
              } else {
                DRAW2(b3, 10, 0x20, 0x16);
              }
              break;
            case 1:
              if (SBITS(0x16) == -0x200) {
                blank = 1;
                len = 10;
              } else {
                DRAW4(b4, 10, 0x34, 0x2a, 0x20, 0x16);
              }
              break;
            }
            break;
          case 1:
            if (BITS(0x12, 4, 0xf) == 15) {
              show = 1;
              len = 2;
            }
            break;
          default:
            show = 1;
            len = 1;
            break;
          }
          break;
        case 3:
          if (BITS(8, 4, 0xf) == 15) {
            show = 1;
            len = 2;
          }
          break;
        case 4:
          if (BITS(8, 4, 4) == 4) {
            show = 1;
            len = 8;
          } else {
            DRAW4(b5, 8, 0x2d, 0x23, 0x19, 0xf);
          }
          break;
        case 5:
          if (BITS(8, 4, 0xf) == 15) {
            show = 1;
            len = 2;
          }
          break;
        default:
          bad = 1;
          break;
        }
        break;
      case 2:
        if (BITS(4, 8, 2) == 2) {
          show = 1;
          len = 1;
        }
        break;
      case 4:
        if (alt == 0) {
          if (BITS(0xc, 8, 4) == 4) {
            show = 1;
            len = 3;
          } else if (BITS(0x14, 8, 3) == 3) {
            show = 1;
            len = 1;
          }
        } else {
          switch (BITS(4, 8, 2)) {
          case 0:
            if (BITS(0xc, 8, 4) == 4) {
              show = 1;
              len = 3;
            }
            break;
          case 1:
            break;
          default:
            bad = 1;
            break;
          }
        }
        break;
      case 5:
        if (BITS(0xc, 8, 8) == 8) {
          show = 1;
          len = 4;
        }
        break;
      case 6:
        if (BITS(4, 8, 4) == 4) {
          show = 1;
          len = 5;
        }
        break;
      case 7:
        switch (BITS(4, 3, 2)) {
        case 0:
          switch (BITS(7, 3, 2)) {
          case 0:
            if (SBITS(0x11) == -0x200) {
              blank = 1;
              len = 8;
            } else {
              DRAW2(b6, 8, 0x1b, 0x11);
            }
            break;
          case 1:
            if (SBITS(0x11) == -0x200) {
              blank = 1;
              len = 8;
            } else {
              DRAW4(b7, 8, 0x2f, 0x25, 0x1b, 0x11);
            }
            break;
          default:
            show = 1;
            len = 1;
            break;
          }
          break;
        case 1:
          if (BITS(0xd, 4, 0xf) == 15) {
            show = 1;
            len = 2;
          }
          break;
        default:
          bad = 1;
          break;
        }
        break;
      case 8:
        bad = 1;
        break;
      }
    }

    if (show) {
      int w = WIDTH(out, sl, len);
      ShowDescriptionBalloon(self, (s16)(w + (base + 0x10)), (s16)(arg7 + 0x35), 1);
    } else if (blank) {
      int w = WIDTH(out, sl, len);
      ShowDescriptionBalloon(self, (s16)(w + (base + 0x10)), (s16)(arg7 + 0x35), 0);
    } else if (bad) {
      ShowDescriptionBalloon(self, (s16)(arg6 + 0x10), (s16)(arg7 + 0x35), 2);
    }
  }

  int ret = BITS(0, 4, 7) == 0 ? 0 : 2;
  FreeTextStringBuffer(&mb);
  return ret;
}
