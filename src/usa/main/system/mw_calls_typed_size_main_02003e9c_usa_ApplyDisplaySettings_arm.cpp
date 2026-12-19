/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyDisplaySettings main_02003e9c_usa_ApplyDisplaySettings
#define SetBg0Control target_02004b64
#define SetBg1Control target_02004b98
#define SetSubBg0Control target_02004c7c
#define SetSubBg1Control target_02004cb0
#define SetBg3ControlExtended target_02004c50
#define G2x_SetBGyAffine_ target_02091324
#define SetBg2ControlText target_02004bcc
#define SetSubBg2ControlText target_02004ce4
#define SetSubBg3ControlExtended target_02004d68
#define GXx_SetMasterBrightness_ target_0208fe4c
#define SetBg3ControlAffine target_02004bf8
#define SetBg2ControlAffine target_02004c24
#define SetSubBg3ControlAffine target_02004d10
#define SetSubBg2ControlAffine target_02004d3c
#define G2x_SetBlendAlpha_ target_020913d4
#define G2x_SetBlendBrightnessExt_ target_02091418
#define GX_SetGraphicsMode target_0208fdc8
#define GXS_SetGraphicsMode target_0208fe30
/* NAMES END */
/* The register writers below are inlined into ApplyDisplaySettings; each
 * keeps the expression shape of the matched source (some write through a
 * cast, some read the register twice). */
#pragma always_inline on
#include "wwdiy/system.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
/* DISPCNT: bits 0-2 are the BG mode. */
struct DisplayControl {
  unsigned mode : 3, rest : 29;
};
/* Reads DISPCNT of the engine whose registers start at `address`. */
static inline DisplayControl ReadDisplayControl(unsigned address) {
  return *(volatile DisplayControl *)address;
}
extern "C" {
void GX_SetGraphicsMode(unsigned, unsigned, unsigned);
void GXS_SetGraphicsMode(unsigned);
void GXx_SetMasterBrightness_(unsigned, unsigned);
void SetBg0Control(unsigned, unsigned, unsigned, unsigned, unsigned);
void SetBg1Control(unsigned, unsigned, unsigned, unsigned, unsigned);
void SetBg2ControlText(unsigned, unsigned, unsigned, unsigned);
void SetBg3ControlAffine(unsigned, unsigned, unsigned, unsigned);
void SetBg2ControlAffine(unsigned, unsigned, unsigned, unsigned);
void SetBg3ControlExtended(unsigned, unsigned, unsigned, unsigned);
void SetSubBg0Control(unsigned, unsigned, unsigned, unsigned, unsigned);
void SetSubBg1Control(unsigned, unsigned, unsigned, unsigned, unsigned);
void SetSubBg2ControlText(unsigned, unsigned, unsigned, unsigned);
void SetSubBg3ControlAffine(unsigned, unsigned, unsigned, unsigned);
void SetSubBg2ControlAffine(unsigned, unsigned, unsigned, unsigned);
void SetSubBg3ControlExtended(unsigned, unsigned, unsigned, unsigned);
void G2x_SetBGyAffine_(unsigned, unsigned, unsigned, unsigned, unsigned,
                     unsigned);
void G2x_SetBlendAlpha_(unsigned, unsigned, unsigned, unsigned, unsigned);
void G2x_SetBlendBrightnessExt_(unsigned, unsigned, unsigned, unsigned, unsigned,
                     unsigned);
}
/* WININ and WINOUT: the layers (bits 0-4) and the colour effect enable
 * (bit 5) of one window, in the low or high byte. */
static inline void SetMainWindow0Planes(unsigned layers, unsigned effect) {
  unsigned value = (*(volatile u16 *)0x4000048 & ~0x3F) | layers;
  if (effect != 0)
    value |= 0x20;
  *(volatile u16 *)0x4000048 = value;
}
/* Main engine, inside window 1. */
static inline void SetMainWindow1Planes(unsigned layers, unsigned effect) {
  unsigned value = (*(volatile u16 *)0x4000048 & ~0x3F00) | (layers << 8);
  if (effect != 0)
    value |= 0x2000;
  *(volatile u16 *)0x4000048 = value;
}
/* Main engine, inside the OBJ window. */
static inline void SetMainObjWindowPlanes(unsigned layers, unsigned effect) {
  unsigned value = (*(volatile u16 *)0x400004a & ~0x3F00) | (layers << 8);
  if (effect != 0)
    value |= 0x2000;
  *(volatile u16 *)0x0400004A = value;
}
/* Main engine, outside all windows. */
static inline void SetMainOutsidePlanes(unsigned layers, unsigned effect) {
  unsigned value = (*(volatile u16 *)0x0400004A & ~0x3F) | layers;
  if (effect != 0)
    value |= 0x20;
  *(volatile u16 *)0x0400004A = value;
}
/* Sub engine, inside window 0. */
static inline void SetSubWindow0Planes(unsigned layers, unsigned effect) {
  unsigned value = (*(volatile u16 *)0x4001048 & ~0x3F) | layers;
  if (effect != 0)
    value |= 0x20;
  *(volatile u16 *)0x4001048 = value;
}
/* Sub engine, inside window 1. */
static inline void SetSubWindow1Planes(unsigned layers, unsigned effect) {
  unsigned value = (*(volatile u16 *)0x4001048 & ~0x3F00) | (layers << 8);
  if (effect != 0)
    value |= 0x2000;
  *(volatile u16 *)0x4001048 = value;
}
/* Sub engine, inside the OBJ window. */
static inline void SetSubObjWindowPlanes(unsigned layers, unsigned effect) {
  unsigned value = (*(volatile u16 *)0x400104a & ~0x3F00) | (layers << 8);
  if (effect != 0)
    value |= 0x2000;
  *(volatile u16 *)0x0400104A = value;
}
/* Sub engine, outside all windows. */
static inline void SetSubOutsidePlanes(unsigned layers, unsigned effect) {
  unsigned value = (*(volatile u16 *)0x0400104A & ~0x3F) | layers;
  if (effect != 0)
    value |= 0x20;
  *(volatile u16 *)0x0400104A = value;
}
/* WINnH and WINnV: (left, right) and (top, bottom). */
static inline void SetMainWindow0Bounds(unsigned left, unsigned right, unsigned top,
                                    unsigned bottom) {
  *(volatile s16 *)0x4000040 = (s16)(((left << 8) & 0xFF00) | (u8)right);
  *(volatile s16 *)0x4000044 = (s16)(((top << 8) & 0xFF00) | (u8)bottom);
}
/* Main engine, window 1. */
static inline void SetMainWindow1Bounds(unsigned left, unsigned right, unsigned top,
                                    unsigned bottom) {
  *(volatile s16 *)0x4000042 = (s16)(((left << 8) & 0xFF00) | (u8)right);
  *(volatile s16 *)0x4000046 = (s16)(((top << 8) & 0xFF00) | (u8)bottom);
}
/* Sub engine, window 0. */
static inline void SetSubWindow0Bounds(unsigned left, unsigned right, unsigned top,
                                     unsigned bottom) {
  *(volatile s16 *)0x4001040 = (s16)(((left << 8) & 0xFF00) | (u8)right);
  *(volatile s16 *)0x4001044 = (s16)(((top << 8) & 0xFF00) | (u8)bottom);
}
/* Sub engine, window 1. */
static inline void SetSubWindow1Bounds(unsigned left, unsigned right, unsigned top,
                                     unsigned bottom) {
  *(volatile s16 *)0x4001042 = (s16)(((left << 8) & 0xFF00) | (u8)right);
  *(volatile s16 *)0x4001046 = (s16)(((top << 8) & 0xFF00) | (u8)bottom);
}
/* DISPCNT bits 8-12: the visible layers. */
static inline void SetMainVisibleLayers(unsigned layers) {
  *(volatile s32 *)0x4000000 =
      (s32)((*(volatile s32 *)0x4000000 & ~0x1F00) | (layers << 8));
}
/* The same for the sub engine. */
static inline void SetSubVisibleLayers(unsigned layers) {
  *(volatile s32 *)0x4001000 =
      (s32)((*(volatile s32 *)0x4001000 & ~0x1F00) | (layers << 8));
}
/* BGnCNT bits 0-1. */
static inline void SetMainBg0Priority(unsigned priority) {
  *(volatile u16 *)0x4000008 = (u16)((*(volatile u16 *)0x4000008 & ~3) | priority);
}
/* Main engine, BG1. */
static inline void SetMainBg1Priority(unsigned priority) {
  *(volatile u16 *)0x400000a = (u16)((*(volatile u16 *)0x400000a & ~3) | priority);
}
/* Main engine, BG2. */
static inline void SetMainBg2Priority(unsigned priority) {
  *(volatile u16 *)0x400000c = (u16)((*(volatile u16 *)0x400000c & ~3) | priority);
}
/* Main engine, BG3. */
static inline void SetMainBg3Priority(unsigned priority) {
  *(volatile u16 *)0x400000e = (u16)((*(volatile u16 *)0x400000e & ~3) | priority);
}
/* Sub engine, BG0. */
static inline void SetSubBg0Priority(unsigned priority) {
  *(volatile u16 *)0x4001008 = (u16)((*(volatile u16 *)0x4001008 & ~3) | priority);
}
/* Sub engine, BG1. */
static inline void SetSubBg1Priority(unsigned priority) {
  *(volatile u16 *)0x400100a = (u16)((*(volatile u16 *)0x400100a & ~3) | priority);
}
/* Sub engine, BG2. */
static inline void SetSubBg2Priority(unsigned priority) {
  *(volatile u16 *)0x400100c = (u16)((*(volatile u16 *)0x400100c & ~3) | priority);
}
/* Sub engine, BG3. */
static inline void SetSubBg3Priority(unsigned priority) {
  *(volatile u16 *)0x400100e = (u16)((*(volatile u16 *)0x400100e & ~3) | priority);
}
/* BGnHOFS and BGnVOFS in one word. */
static inline void SetMainBg0Scroll(unsigned x, unsigned y) {
  *(volatile s32 *)0x4000010 =
      (s32)((x & 0x1FF) | (0x01FF0000 & (y << 0x10)));
}
/* Main engine, BG1. */
static inline void SetMainBg1Scroll(unsigned x, unsigned y) {
  *(volatile s32 *)0x4000014 =
      (s32)((x & 0x1FF) | (0x01FF0000 & (y << 0x10)));
}
/* Main engine, BG2. */
static inline void SetMainBg2Scroll(unsigned x, unsigned y) {
  *(volatile s32 *)0x04000018 = (x & 0x1FF) | (0x01FF0000 & (y << 0x10));
}
/* Main engine, BG3. */
static inline void SetMainBg3Scroll(unsigned x, unsigned y) {
  *(volatile s32 *)0x0400001C = (x & 0x1FF) | (0x01FF0000 & (y << 0x10));
}
/* Sub engine, BG0. */
static inline void SetSubBg0Scroll(unsigned x, unsigned y) {
  *(volatile s32 *)0x4001010 =
      (s32)((x & 0x1FF) | (0x01FF0000 & (y << 0x10)));
}
/* Sub engine, BG1. */
static inline void SetSubBg1Scroll(unsigned x, unsigned y) {
  *(volatile s32 *)0x4001014 =
      (s32)((x & 0x1FF) | (0x01FF0000 & (y << 0x10)));
}
/* Sub engine, BG2. */
static inline void SetSubBg2Scroll(unsigned x, unsigned y) {
  *(volatile s32 *)0x04001018 = (x & 0x1FF) | (0x01FF0000 & (y << 0x10));
}
/* Sub engine, BG3. */
static inline void SetSubBg3Scroll(unsigned x, unsigned y) {
  *(volatile s32 *)0x400101c =
      (s32)((x & 0x1FF) | (0x01FF0000 & (y << 0x10)));
}
/* DISPCNT bits 13-15: the window enables. */
static inline void SetMainWindowEnable(unsigned windows) {
  *(volatile s32 *)0x4000000 =
      (s32)((*(volatile s32 *)0x4000000 & ~0xE000) | (windows << 0xD));
}
/* The same for the sub engine. */
static inline void SetSubWindowEnable(unsigned windows) {
  *(volatile s32 *)0x4001000 =
      (s32)((*(volatile s32 *)0x4001000 & ~0xE000) | (windows << 0xD));
}

/* BG2CNT in BG mode 5 (256-colour extended BG), written directly. */
enum AffineScreenSize { AffineSizeSmall = 0, AffineSizeLargest = 3 };
enum CharacterBaseBlock { FirstCharacterBlock = 0, LastCharacterBlock = 15 };
enum ScreenBaseBlock { FirstScreenBlock = 0, LastScreenBlock = 31 };
enum AffineOverflow { OutsideTransparent = 0, OutsideWrap = 1 };
/* Main engine. The BG3 of this mode is set by SetBg3ControlExtended. */
static inline void SetMainAffineBackground(AffineScreenSize size,
                                           AffineOverflow over,
                                           ScreenBaseBlock screenBase,
                                           CharacterBaseBlock charBase) {
  (*(volatile u16 *)0x400000c) =
      (u16)(((*(volatile u16 *)0x400000c) & 0x43) | (size << 14) |
            (charBase << 2) | (screenBase << 8) | (over << 13));
}
/* The same for the sub engine. */
static inline void SetSubAffineBackground(AffineScreenSize size,
                                          AffineOverflow over,
                                          ScreenBaseBlock screenBase,
                                          CharacterBaseBlock charBase) {
  (*(volatile u16 *)0x400100c) =
      (u16)(((*(volatile u16 *)0x400100c) & 0x43) | (size << 14) |
            (charBase << 2) | (screenBase << 8) | (over << 13));
}

/* Writes the whole display settings block (gScreens) to the registers of
 * both engines: the modes and the brightness, the visible layers, the BG
 * control of BG0-BG3 for the BG mode (in mode 0 BG3 as a text BG with its
 * BGCNT written directly), the priorities, the BG2/BG3 affine
 * parameters, the scroll offsets (BG2 only in BG modes 0, 1 and 3, BG3
 * only in mode 0), the windows and the colour effect. */
extern "C" void ApplyDisplaySettings(const DisplaySettings *settings) {
  GX_SetGraphicsMode(settings->displayMode, (unsigned)settings->bgMode,
                  settings->bg0Mode);
  GXS_SetGraphicsMode((unsigned)settings->subBgMode);
  GXx_SetMasterBrightness_(0x0400006C, settings->main.brightness);
  GXx_SetMasterBrightness_(0x0400106C, settings->sub.brightness);
  SetMainVisibleLayers(settings->main.layers);
  SetSubVisibleLayers(settings->sub.layers);
  unsigned bgMode = (unsigned)settings->bgMode;
  switch (bgMode) {
  default:
    break;
  case 0:
    SetBg0Control(
        settings->main.bg01[0].screenSize, settings->main.bg01[0].colorMode,
        settings->main.bg01[0].screenBase, settings->main.bg01[0].charBase, 0);
    SetBg1Control(
        settings->main.bg01[1].screenSize, settings->main.bg01[1].colorMode,
        settings->main.bg01[1].screenBase, settings->main.bg01[1].charBase, 0);
    SetBg2ControlText(
        settings->main.bg2.textSize, settings->main.bg2.colorMode,
        settings->main.bg2.screenBase, settings->main.bg2.charBase);
    *(volatile u16 *)0x400000e =
        ((((((unsigned)settings->main.bg3.textSize << 14) |
            (*(volatile u16 *)0x400000e & 0x43u)) |
           ((unsigned)settings->main.bg3.colorMode << 7)) |
          ((unsigned)settings->main.bg3.screenBase << 8)) |
         ((unsigned)settings->main.bg3.charBase << 2));
    break;
  case 1:
    SetBg0Control(
        settings->main.bg01[0].screenSize, settings->main.bg01[0].colorMode,
        settings->main.bg01[0].screenBase, settings->main.bg01[0].charBase, 0);
    SetBg1Control(
        settings->main.bg01[1].screenSize, settings->main.bg01[1].colorMode,
        settings->main.bg01[1].screenBase, settings->main.bg01[1].charBase, 0);
    SetBg2ControlText(
        settings->main.bg2.textSize, settings->main.bg2.colorMode,
        settings->main.bg2.screenBase, settings->main.bg2.charBase);
    SetBg3ControlAffine(settings->main.bg3.affineSize, 0,
                    settings->main.bg3.screenBase,
                    settings->main.bg3.charBase);
    break;
  case 2:
    SetBg0Control(
        settings->main.bg01[0].screenSize, settings->main.bg01[0].colorMode,
        settings->main.bg01[0].screenBase, settings->main.bg01[0].charBase, 0);
    SetBg1Control(
        settings->main.bg01[1].screenSize, settings->main.bg01[1].colorMode,
        settings->main.bg01[1].screenBase, settings->main.bg01[1].charBase, 0);
    SetBg2ControlAffine(settings->main.bg2.affineSize, 0,
                    settings->main.bg2.screenBase,
                    settings->main.bg2.charBase);
    SetBg3ControlAffine(settings->main.bg3.affineSize, 0,
                    settings->main.bg3.screenBase,
                    settings->main.bg3.charBase);
    break;
  case 3:
    SetBg0Control(
        settings->main.bg01[0].screenSize, settings->main.bg01[0].colorMode,
        settings->main.bg01[0].screenBase, settings->main.bg01[0].charBase, 0);
    SetBg1Control(
        settings->main.bg01[1].screenSize, settings->main.bg01[1].colorMode,
        settings->main.bg01[1].screenBase, settings->main.bg01[1].charBase, 0);
    SetBg2ControlText(
        settings->main.bg2.textSize, settings->main.bg2.colorMode,
        settings->main.bg2.screenBase, settings->main.bg2.charBase);
    SetBg3ControlExtended(settings->main.bg3.extendedSize, 0,
                    settings->main.bg3.screenBase,
                    settings->main.bg3.charBase);
    break;
  case 4:
    SetBg0Control(
        settings->main.bg01[0].screenSize, settings->main.bg01[0].colorMode,
        settings->main.bg01[0].screenBase, settings->main.bg01[0].charBase, 0);
    SetBg1Control(
        settings->main.bg01[1].screenSize, settings->main.bg01[1].colorMode,
        settings->main.bg01[1].screenBase, settings->main.bg01[1].charBase, 0);
    SetBg2ControlAffine(settings->main.bg2.affineSize, 0,
                    settings->main.bg2.screenBase,
                    settings->main.bg2.charBase);
    SetBg3ControlExtended(settings->main.bg3.extendedSize, 0,
                    settings->main.bg3.screenBase,
                    settings->main.bg3.charBase);
    break;
  case 5:
    SetBg0Control(
        settings->main.bg01[0].screenSize, settings->main.bg01[0].colorMode,
        settings->main.bg01[0].screenBase, settings->main.bg01[0].charBase, 0);
    SetBg1Control(
        settings->main.bg01[1].screenSize, settings->main.bg01[1].colorMode,
        settings->main.bg01[1].screenBase, settings->main.bg01[1].charBase, 0);
    SetMainAffineBackground(
        (AffineScreenSize) settings->main.bg2.extendedSize, (AffineOverflow)0,
        (ScreenBaseBlock) settings->main.bg2.screenBase,
        (CharacterBaseBlock) settings->main.bg2.charBase);
    SetBg3ControlExtended(settings->main.bg3.extendedSize, 0,
                    settings->main.bg3.screenBase,
                    settings->main.bg3.charBase);
    break;
  }
  unsigned subBgMode = (unsigned)settings->subBgMode;
  switch (subBgMode) {
  default:
    break;
  case 0:
    SetSubBg0Control(
        settings->sub.bg01[0].screenSize, settings->sub.bg01[0].colorMode,
        settings->sub.bg01[0].screenBase, settings->sub.bg01[0].charBase, 0);
    SetSubBg1Control(
        settings->sub.bg01[1].screenSize, settings->sub.bg01[1].colorMode,
        settings->sub.bg01[1].screenBase, settings->sub.bg01[1].charBase, 0);
    SetSubBg2ControlText(
        settings->sub.bg2.textSize, settings->sub.bg2.colorMode,
        settings->sub.bg2.screenBase, settings->sub.bg2.charBase);
    *(volatile u16 *)0x400100e =
        ((((((unsigned)settings->sub.bg3.textSize << 14) |
            (*(volatile u16 *)0x400100e & 0x43u)) |
           ((unsigned)settings->sub.bg3.colorMode << 7)) |
          ((unsigned)settings->sub.bg3.screenBase << 8)) |
         ((unsigned)settings->sub.bg3.charBase << 2));
    break;
  case 1:
    SetSubBg0Control(
        settings->sub.bg01[0].screenSize, settings->sub.bg01[0].colorMode,
        settings->sub.bg01[0].screenBase, settings->sub.bg01[0].charBase, 0);
    SetSubBg1Control(
        settings->sub.bg01[1].screenSize, settings->sub.bg01[1].colorMode,
        settings->sub.bg01[1].screenBase, settings->sub.bg01[1].charBase, 0);
    SetSubBg2ControlText(
        settings->sub.bg2.textSize, settings->sub.bg2.colorMode,
        settings->sub.bg2.screenBase, settings->sub.bg2.charBase);
    SetSubBg3ControlAffine(settings->sub.bg3.affineSize, 0,
                    settings->sub.bg3.screenBase,
                    settings->sub.bg3.charBase);
    break;
  case 2:
    SetSubBg0Control(
        settings->sub.bg01[0].screenSize, settings->sub.bg01[0].colorMode,
        settings->sub.bg01[0].screenBase, settings->sub.bg01[0].charBase, 0);
    SetSubBg1Control(
        settings->sub.bg01[1].screenSize, settings->sub.bg01[1].colorMode,
        settings->sub.bg01[1].screenBase, settings->sub.bg01[1].charBase, 0);
    SetSubBg2ControlAffine(settings->sub.bg2.affineSize, 0,
                    settings->sub.bg2.screenBase,
                    settings->sub.bg2.charBase);
    SetSubBg3ControlAffine(settings->sub.bg3.affineSize, 0,
                    settings->sub.bg3.screenBase,
                    settings->sub.bg3.charBase);
    break;
  case 3:
    SetSubBg0Control(
        settings->sub.bg01[0].screenSize, settings->sub.bg01[0].colorMode,
        settings->sub.bg01[0].screenBase, settings->sub.bg01[0].charBase, 0);
    SetSubBg1Control(
        settings->sub.bg01[1].screenSize, settings->sub.bg01[1].colorMode,
        settings->sub.bg01[1].screenBase, settings->sub.bg01[1].charBase, 0);
    SetSubBg2ControlText(
        settings->sub.bg2.textSize, settings->sub.bg2.colorMode,
        settings->sub.bg2.screenBase, settings->sub.bg2.charBase);
    SetSubBg3ControlExtended(settings->sub.bg3.extendedSize, 0,
                    settings->sub.bg3.screenBase,
                    settings->sub.bg3.charBase);
    break;
  case 4:
    SetSubBg0Control(
        settings->sub.bg01[0].screenSize, settings->sub.bg01[0].colorMode,
        settings->sub.bg01[0].screenBase, settings->sub.bg01[0].charBase, 0);
    SetSubBg1Control(
        settings->sub.bg01[1].screenSize, settings->sub.bg01[1].colorMode,
        settings->sub.bg01[1].screenBase, settings->sub.bg01[1].charBase, 0);
    SetSubBg2ControlAffine(settings->sub.bg2.affineSize, 0,
                    settings->sub.bg2.screenBase,
                    settings->sub.bg2.charBase);
    SetSubBg3ControlExtended(settings->sub.bg3.extendedSize, 0,
                    settings->sub.bg3.screenBase,
                    settings->sub.bg3.charBase);
    break;
  case 5:
    SetSubBg0Control(
        settings->sub.bg01[0].screenSize, settings->sub.bg01[0].colorMode,
        settings->sub.bg01[0].screenBase, settings->sub.bg01[0].charBase, 0);
    SetSubBg1Control(
        settings->sub.bg01[1].screenSize, settings->sub.bg01[1].colorMode,
        settings->sub.bg01[1].screenBase, settings->sub.bg01[1].charBase, 0);
    SetSubAffineBackground(
        (AffineScreenSize) settings->sub.bg2.extendedSize, (AffineOverflow)0,
        (ScreenBaseBlock) settings->sub.bg2.screenBase,
        (CharacterBaseBlock) settings->sub.bg2.charBase);
    SetSubBg3ControlExtended(settings->sub.bg3.extendedSize, 0,
                    settings->sub.bg3.screenBase,
                    settings->sub.bg3.charBase);
    break;
  }
  SetMainBg0Priority(settings->main.priority[0]);
  SetMainBg1Priority(settings->main.priority[1]);
  SetMainBg2Priority(settings->main.priority[2]);
  SetMainBg3Priority(settings->main.priority[3]);
  SetSubBg0Priority(settings->sub.priority[0]);
  SetSubBg1Priority(settings->sub.priority[1]);
  SetSubBg2Priority(settings->sub.priority[2]);
  SetSubBg3Priority(settings->sub.priority[3]);
  G2x_SetBGyAffine_(
      0x04000020, (unsigned)settings->main.affine[0].matrix, settings->main.affine[0].centerX,
      settings->main.affine[0].centerY, settings->main.affine[0].x,
      settings->main.affine[0].y);
  G2x_SetBGyAffine_(
      0x04000030, (unsigned)settings->main.affine[1].matrix, settings->main.affine[1].centerX,
      settings->main.affine[1].centerY, settings->main.affine[1].x,
      settings->main.affine[1].y);
  G2x_SetBGyAffine_(
      0x04001020, (unsigned)settings->sub.affine[0].matrix,
      settings->sub.affine[0].centerX, settings->sub.affine[0].centerY,
      settings->sub.affine[0].x, settings->sub.affine[0].y);
  G2x_SetBGyAffine_(
      0x04001030, (unsigned)settings->sub.affine[1].matrix,
      settings->sub.affine[1].centerX, settings->sub.affine[1].centerY,
      settings->sub.affine[1].x, settings->sub.affine[1].y);
  SetMainBg0Scroll(settings->main.scroll[0][0],
                       settings->main.scroll[0][1]);
  SetMainBg1Scroll(settings->main.scroll[1][0],
                       settings->main.scroll[1][1]);
  if (ReadDisplayControl(0x4000000).mode == 0 ||
      ReadDisplayControl(0x4000000).mode == 1 ||
      ReadDisplayControl(0x4000000).mode == 3) {
    SetMainBg2Scroll(settings->main.scroll[2][0],
                         settings->main.scroll[2][1]);
  }
  if (ReadDisplayControl(0x4000000).mode == 0) {
    SetMainBg3Scroll(settings->main.scroll[3][0],
                         settings->main.scroll[3][1]);
  }
  SetSubBg0Scroll(settings->sub.scroll[0][0],
                       settings->sub.scroll[0][1]);
  SetSubBg1Scroll(settings->sub.scroll[1][0],
                       settings->sub.scroll[1][1]);

  if (ReadDisplayControl(0x4001000).mode == 0 ||
      ReadDisplayControl(0x4001000).mode == 1 ||
      ReadDisplayControl(0x4001000).mode == 3) {
    SetSubBg2Scroll(settings->sub.scroll[2][0],
                         settings->sub.scroll[2][1]);
  }
  if (ReadDisplayControl(0x4001000).mode == 0) {
    SetSubBg3Scroll(settings->sub.scroll[3][0],
                         settings->sub.scroll[3][1]);
  }
  SetMainWindow0Bounds(
      settings->main.windows[0][0], settings->main.windows[0][2],
      settings->main.windows[0][1], settings->main.windows[0][3]);
  SetMainWindow1Bounds(
      settings->main.windows[1][0], settings->main.windows[1][2],
      settings->main.windows[1][1], settings->main.windows[1][3]);
  SetMainWindow0Planes(settings->main.planes[DISPLAY_WINDOW0].layers,
                   settings->main.planes[DISPLAY_WINDOW0].effect);
  SetMainWindow1Planes(settings->main.planes[DISPLAY_WINDOW1].layers,
                   settings->main.planes[DISPLAY_WINDOW1].effect);
  SetMainObjWindowPlanes(settings->main.planes[DISPLAY_OBJ_WINDOW].layers,
                   settings->main.planes[DISPLAY_OBJ_WINDOW].effect);
  SetMainOutsidePlanes(settings->main.planes[DISPLAY_OUTSIDE].layers,
                   settings->main.planes[DISPLAY_OUTSIDE].effect);
  SetMainWindowEnable(settings->main.windowEnable);
  SetSubWindow0Bounds(
      settings->sub.windows[0][0], settings->sub.windows[0][2],
      settings->sub.windows[0][1], settings->sub.windows[0][3]);
  SetSubWindow1Bounds(
      settings->sub.windows[1][0], settings->sub.windows[1][2],
      settings->sub.windows[1][1], settings->sub.windows[1][3]);
  SetSubWindow0Planes(settings->sub.planes[DISPLAY_WINDOW0].layers,
                   settings->sub.planes[DISPLAY_WINDOW0].effect);
  SetSubWindow1Planes(settings->sub.planes[DISPLAY_WINDOW1].layers,
                   settings->sub.planes[DISPLAY_WINDOW1].effect);
  SetSubObjWindowPlanes(settings->sub.planes[DISPLAY_OBJ_WINDOW].layers,
                   settings->sub.planes[DISPLAY_OBJ_WINDOW].effect);
  SetSubOutsidePlanes(settings->sub.planes[DISPLAY_OUTSIDE].layers,
                   settings->sub.planes[DISPLAY_OUTSIDE].effect);
  SetSubWindowEnable(settings->sub.windowEnable);
  unsigned mainBlend = settings->main.blendMode;
  switch (mainBlend) {
  case DISPLAY_BLEND_NONE:
    *(volatile s16 *)0x04000050 = 0;
    break;
  case DISPLAY_BLEND_ALPHA:
    G2x_SetBlendAlpha_(0x04000050, settings->main.blend[0],
                    settings->main.blend[1],
                    settings->main.blend[2],
                    settings->main.blend[3]);
    break;
  case DISPLAY_BLEND_BRIGHTNESS:
    G2x_SetBlendBrightnessExt_(
        0x04000050, settings->main.blend[0],
        settings->main.blend[1], settings->main.blend[2],
        settings->main.blend[3], settings->main.blend[4]);
    break;
  }
  unsigned subBlend = settings->sub.blendMode;
  switch (subBlend) {
  case DISPLAY_BLEND_NONE:
    *(volatile s16 *)0x04001050 = 0;
    break;
  case DISPLAY_BLEND_ALPHA:
    G2x_SetBlendAlpha_(0x04001050, settings->sub.blend[0],
                    settings->sub.blend[1],
                    settings->sub.blend[2],
                    settings->sub.blend[3]);
    break;
  case DISPLAY_BLEND_BRIGHTNESS:
    G2x_SetBlendBrightnessExt_(
        0x04001050, settings->sub.blend[0],
        settings->sub.blend[1], settings->sub.blend[2],
        settings->sub.blend[3], settings->sub.blend[4]);
    break;
  }
}
