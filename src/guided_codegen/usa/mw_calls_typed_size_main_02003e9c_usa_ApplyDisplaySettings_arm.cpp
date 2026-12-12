/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyDisplaySettings main_02003e9c_usa_ApplyDisplaySettings
#define SetBg0Control target_02004b64
#define SetBg1Control target_02004b98
#define SetSubBg0Control target_02004c7c
#define SetSubBg1Control target_02004cb0
#define G2x_SetBGyAffine_ target_02091324
#define SetBg2ControlText target_02004bcc
#define SetBg3ControlBitmap target_02004c50
#define SetSubBg2ControlText target_02004ce4
#define SetSubBg3ControlBitmap target_02004d68
#define EncodeSignedBrightness target_0208fe4c
#define SetBg3ControlAffine target_02004bf8
#define SetBg2ControlAffine target_02004c24
#define SetSubBg3ControlAffine target_02004d10
#define SetSubBg2ControlAffine target_02004d3c
#define BuildWindowControl target_020913d4
#define SetDisplayBlendParams target_02091418
#define GX_SetGraphicsMode target_0208fdc8
#define SetSubBgMode target_0208fe30
/* NAMES END */
#pragma always_inline on
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
struct DisplayControl {
  unsigned mode : 3, rest : 29;
};
static inline DisplayControl ReadDisplayControl(unsigned address) {
  return *(volatile DisplayControl *)address;
}
extern "C" {
void GX_SetGraphicsMode(unsigned, unsigned, unsigned);
void SetSubBgMode(unsigned);
void EncodeSignedBrightness(unsigned, unsigned);
void SetBg0Control(unsigned, unsigned, unsigned, unsigned, unsigned);
void SetBg1Control(unsigned, unsigned, unsigned, unsigned, unsigned);
void SetBg2ControlText(unsigned, unsigned, unsigned, unsigned);
void SetBg3ControlAffine(unsigned, unsigned, unsigned, unsigned);
void SetBg2ControlAffine(unsigned, unsigned, unsigned, unsigned);
void SetBg3ControlBitmap(unsigned, unsigned, unsigned, unsigned);
void SetSubBg0Control(unsigned, unsigned, unsigned, unsigned, unsigned);
void SetSubBg1Control(unsigned, unsigned, unsigned, unsigned, unsigned);
void SetSubBg2ControlText(unsigned, unsigned, unsigned, unsigned);
void SetSubBg3ControlAffine(unsigned, unsigned, unsigned, unsigned);
void SetSubBg2ControlAffine(unsigned, unsigned, unsigned, unsigned);
void SetSubBg3ControlBitmap(unsigned, unsigned, unsigned, unsigned);
void G2x_SetBGyAffine_(unsigned, unsigned, unsigned, unsigned, unsigned,
                     unsigned);
void BuildWindowControl(unsigned, unsigned, unsigned, unsigned, unsigned);
void SetDisplayBlendParams(unsigned, unsigned, unsigned, unsigned, unsigned,
                     unsigned);
}
static inline void SetWindowPlanes0(unsigned v0, unsigned v1) {
  unsigned value = (*(volatile u16 *)0x4000048 & ~0x3F) | v0;
  if (v1 != 0)
    value |= 0x20;
  *(volatile u16 *)0x4000048 = value;
}
static inline void SetWindowPlanes1(unsigned v0, unsigned v1) {
  unsigned value = (*(volatile u16 *)0x4000048 & ~0x3F00) | (v0 << 8);
  if (v1 != 0)
    value |= 0x2000;
  *(volatile u16 *)0x4000048 = value;
}
static inline void SetWindowPlanes2(unsigned v0, unsigned v1) {
  unsigned value = (*(volatile u16 *)0x400004a & ~0x3F00) | (v0 << 8);
  if (v1 != 0)
    value |= 0x2000;
  *(volatile u16 *)0x0400004A = value;
}
static inline void SetWindowPlanes3(unsigned v0, unsigned v1) {
  unsigned value = (*(volatile u16 *)0x0400004A & ~0x3F) | v0;
  if (v1 != 0)
    value |= 0x20;
  *(volatile u16 *)0x0400004A = value;
}
static inline void SetWindowPlanes4(unsigned v0, unsigned v1) {
  unsigned value = (*(volatile u16 *)0x4001048 & ~0x3F) | v0;
  if (v1 != 0)
    value |= 0x20;
  *(volatile u16 *)0x4001048 = value;
}
static inline void SetWindowPlanes5(unsigned v0, unsigned v1) {
  unsigned value = (*(volatile u16 *)0x4001048 & ~0x3F00) | (v0 << 8);
  if (v1 != 0)
    value |= 0x2000;
  *(volatile u16 *)0x4001048 = value;
}
static inline void SetWindowPlanes6(unsigned v0, unsigned v1) {
  unsigned value = (*(volatile u16 *)0x400104a & ~0x3F00) | (v0 << 8);
  if (v1 != 0)
    value |= 0x2000;
  *(volatile u16 *)0x0400104A = value;
}
static inline void SetWindowPlanes7(unsigned v0, unsigned v1) {
  unsigned value = (*(volatile u16 *)0x0400104A & ~0x3F) | v0;
  if (v1 != 0)
    value |= 0x20;
  *(volatile u16 *)0x0400104A = value;
}
static inline void SetWindowBounds8(unsigned v0, unsigned v1, unsigned v2,
                                    unsigned v3) {
  *(volatile s16 *)0x4000040 = (s16)(((v0 << 8) & 0xFF00) | (u8)v1);
  *(volatile s16 *)0x4000044 = (s16)(((v2 << 8) & 0xFF00) | (u8)v3);
}
static inline void SetWindowBounds9(unsigned v0, unsigned v1, unsigned v2,
                                    unsigned v3) {
  *(volatile s16 *)0x4000042 = (s16)(((v0 << 8) & 0xFF00) | (u8)v1);
  *(volatile s16 *)0x4000046 = (s16)(((v2 << 8) & 0xFF00) | (u8)v3);
}
static inline void SetWindowBounds10(unsigned v0, unsigned v1, unsigned v2,
                                     unsigned v3) {
  *(volatile s16 *)0x4001040 = (s16)(((v0 << 8) & 0xFF00) | (u8)v1);
  *(volatile s16 *)0x4001044 = (s16)(((v2 << 8) & 0xFF00) | (u8)v3);
}
static inline void SetWindowBounds11(unsigned v0, unsigned v1, unsigned v2,
                                     unsigned v3) {
  *(volatile s16 *)0x4001042 = (s16)(((v0 << 8) & 0xFF00) | (u8)v1);
  *(volatile s16 *)0x4001046 = (s16)(((v2 << 8) & 0xFF00) | (u8)v3);
}
static inline void SetDisplayRegister12(unsigned v0) {
  *(volatile s32 *)0x4000000 =
      (s32)((*(volatile s32 *)0x4000000 & ~0x1F00) | (v0 << 8));
}
static inline void SetDisplayRegister13(unsigned v0) {
  *(volatile s32 *)0x4001000 =
      (s32)((*(volatile s32 *)0x4001000 & ~0x1F00) | (v0 << 8));
}
static inline void SetDisplayRegister18(unsigned v0) {
  *(volatile u16 *)0x4000008 = (u16)((*(volatile u16 *)0x4000008 & ~3) | v0);
}
static inline void SetDisplayRegister19(unsigned v0) {
  *(volatile u16 *)0x400000a = (u16)((*(volatile u16 *)0x400000a & ~3) | v0);
}
static inline void SetDisplayRegister20(unsigned v0) {
  *(volatile u16 *)0x400000c = (u16)((*(volatile u16 *)0x400000c & ~3) | v0);
}
static inline void SetDisplayRegister21(unsigned v0) {
  *(volatile u16 *)0x400000e = (u16)((*(volatile u16 *)0x400000e & ~3) | v0);
}
static inline void SetDisplayRegister22(unsigned v0) {
  *(volatile u16 *)0x4001008 = (u16)((*(volatile u16 *)0x4001008 & ~3) | v0);
}
static inline void SetDisplayRegister23(unsigned v0) {
  *(volatile u16 *)0x400100a = (u16)((*(volatile u16 *)0x400100a & ~3) | v0);
}
static inline void SetDisplayRegister24(unsigned v0) {
  *(volatile u16 *)0x400100c = (u16)((*(volatile u16 *)0x400100c & ~3) | v0);
}
static inline void SetDisplayRegister25(unsigned v0) {
  *(volatile u16 *)0x400100e = (u16)((*(volatile u16 *)0x400100e & ~3) | v0);
}
static inline void SetDisplayRegister26(unsigned v0, unsigned v1) {
  *(volatile s32 *)0x4000010 =
      (s32)((v0 & 0x1FF) | (0x01FF0000 & (v1 << 0x10)));
}
static inline void SetDisplayRegister27(unsigned v0, unsigned v1) {
  *(volatile s32 *)0x4000014 =
      (s32)((v0 & 0x1FF) | (0x01FF0000 & (v1 << 0x10)));
}
static inline void SetDisplayRegister28(unsigned v0, unsigned v1) {
  *(volatile s32 *)0x04000018 = (v0 & 0x1FF) | (0x01FF0000 & (v1 << 0x10));
}
static inline void SetDisplayRegister29(unsigned v0, unsigned v1) {
  *(volatile s32 *)0x0400001C = (v0 & 0x1FF) | (0x01FF0000 & (v1 << 0x10));
}
static inline void SetDisplayRegister30(unsigned v0, unsigned v1) {
  *(volatile s32 *)0x4001010 =
      (s32)((v0 & 0x1FF) | (0x01FF0000 & (v1 << 0x10)));
}
static inline void SetDisplayRegister31(unsigned v0, unsigned v1) {
  *(volatile s32 *)0x4001014 =
      (s32)((v0 & 0x1FF) | (0x01FF0000 & (v1 << 0x10)));
}
static inline void SetDisplayRegister32(unsigned v0, unsigned v1) {
  *(volatile s32 *)0x04001018 = (v0 & 0x1FF) | (0x01FF0000 & (v1 << 0x10));
}
static inline void SetDisplayRegister33(unsigned v0, unsigned v1) {
  *(volatile s32 *)0x400101c =
      (s32)((v0 & 0x1FF) | (0x01FF0000 & (v1 << 0x10)));
}
static inline void SetDisplayRegister34(unsigned v0) {
  *(volatile s32 *)0x4000000 =
      (s32)((*(volatile s32 *)0x4000000 & ~0xE000) | (v0 << 0xD));
}
static inline void SetDisplayRegister35(unsigned v0) {
  *(volatile s32 *)0x4001000 =
      (s32)((*(volatile s32 *)0x4001000 & ~0xE000) | (v0 << 0xD));
}

enum AffineScreenSize { AffineSizeSmall = 0, AffineSizeLargest = 3 };
enum CharacterBaseBlock { FirstCharacterBlock = 0, LastCharacterBlock = 15 };
enum ScreenBaseBlock { FirstScreenBlock = 0, LastScreenBlock = 31 };
enum AffineOverflow { OutsideTransparent = 0, OutsideWrap = 1 };
static inline void SetMainAffineBackground(AffineScreenSize size,
                                           AffineOverflow over,
                                           ScreenBaseBlock screenBase,
                                           CharacterBaseBlock charBase) {
  (*(volatile u16 *)0x400000c) =
      (u16)(((*(volatile u16 *)0x400000c) & 0x43) | (size << 14) |
            (charBase << 2) | (screenBase << 8) | (over << 13));
}
static inline void SetSubAffineBackground(AffineScreenSize size,
                                          AffineOverflow over,
                                          ScreenBaseBlock screenBase,
                                          CharacterBaseBlock charBase) {
  (*(volatile u16 *)0x400100c) =
      (u16)(((*(volatile u16 *)0x400100c) & 0x43) | (size << 14) |
            (charBase << 2) | (screenBase << 8) | (over << 13));
}

extern "C" void ApplyDisplaySettings(const u8 *settings) {
  GX_SetGraphicsMode(*(const s32 *)(settings + 0), *(const u32 *)(settings + 4),
                  *(const s32 *)(settings + 8));
  SetSubBgMode(*(const u32 *)(settings + 0x130));
  EncodeSignedBrightness(0x0400006C, *(const s32 *)(settings + 0xC));
  EncodeSignedBrightness(0x0400106C, *(const s32 *)(settings + 0x134));
  SetDisplayRegister12(*(const s32 *)(settings + 0x10));
  SetDisplayRegister13(*(const s32 *)(settings + 0x138));
  unsigned temp_r0 = *(const u32 *)(settings + 4);
  switch (temp_r0) {
  default:
    break;
  case 0:
    SetBg0Control(
        *(const s32 *)(settings + 0x14), *(const s32 *)(settings + 0x18),
        *(const s32 *)(settings + 0x1C), *(const s32 *)(settings + 0x20), 0);
    SetBg1Control(
        *(const s32 *)(settings + 0x24), *(const s32 *)(settings + 0x28),
        *(const s32 *)(settings + 0x2C), *(const s32 *)(settings + 0x30), 0);
    SetBg2ControlText(
        *(const s32 *)(settings + 0x34), *(const s32 *)(settings + 0x40),
        *(const s32 *)(settings + 0x44), *(const s32 *)(settings + 0x48));
    *(volatile u16 *)0x400000e =
        (((((*(const unsigned *)(settings + 76) << 14) |
            (*(volatile u16 *)0x400000e & 0x43u)) |
           (*(const unsigned *)(settings + 88) << 7)) |
          (*(const unsigned *)(settings + 92) << 8)) |
         (*(const unsigned *)(settings + 96) << 2));
    break;
  case 1:
    SetBg0Control(
        *(const s32 *)(settings + 0x14), *(const s32 *)(settings + 0x18),
        *(const s32 *)(settings + 0x1C), *(const s32 *)(settings + 0x20), 0);
    SetBg1Control(
        *(const s32 *)(settings + 0x24), *(const s32 *)(settings + 0x28),
        *(const s32 *)(settings + 0x2C), *(const s32 *)(settings + 0x30), 0);
    SetBg2ControlText(
        *(const s32 *)(settings + 0x34), *(const s32 *)(settings + 0x40),
        *(const s32 *)(settings + 0x44), *(const s32 *)(settings + 0x48));
    SetBg3ControlAffine(*(const s32 *)(settings + 0x50), 0,
                    *(const s32 *)(settings + 0x5C),
                    *(const s32 *)(settings + 0x60));
    break;
  case 2:
    SetBg0Control(
        *(const s32 *)(settings + 0x14), *(const s32 *)(settings + 0x18),
        *(const s32 *)(settings + 0x1C), *(const s32 *)(settings + 0x20), 0);
    SetBg1Control(
        *(const s32 *)(settings + 0x24), *(const s32 *)(settings + 0x28),
        *(const s32 *)(settings + 0x2C), *(const s32 *)(settings + 0x30), 0);
    SetBg2ControlAffine(*(const s32 *)(settings + 0x38), 0,
                    *(const s32 *)(settings + 0x44),
                    *(const s32 *)(settings + 0x48));
    SetBg3ControlAffine(*(const s32 *)(settings + 0x50), 0,
                    *(const s32 *)(settings + 0x5C),
                    *(const s32 *)(settings + 0x60));
    break;
  case 3:
    SetBg0Control(
        *(const s32 *)(settings + 0x14), *(const s32 *)(settings + 0x18),
        *(const s32 *)(settings + 0x1C), *(const s32 *)(settings + 0x20), 0);
    SetBg1Control(
        *(const s32 *)(settings + 0x24), *(const s32 *)(settings + 0x28),
        *(const s32 *)(settings + 0x2C), *(const s32 *)(settings + 0x30), 0);
    SetBg2ControlText(
        *(const s32 *)(settings + 0x34), *(const s32 *)(settings + 0x40),
        *(const s32 *)(settings + 0x44), *(const s32 *)(settings + 0x48));
    SetBg3ControlBitmap(*(const s32 *)(settings + 0x54), 0,
                    *(const s32 *)(settings + 0x5C),
                    *(const s32 *)(settings + 0x60));
    break;
  case 4:
    SetBg0Control(
        *(const s32 *)(settings + 0x14), *(const s32 *)(settings + 0x18),
        *(const s32 *)(settings + 0x1C), *(const s32 *)(settings + 0x20), 0);
    SetBg1Control(
        *(const s32 *)(settings + 0x24), *(const s32 *)(settings + 0x28),
        *(const s32 *)(settings + 0x2C), *(const s32 *)(settings + 0x30), 0);
    SetBg2ControlAffine(*(const s32 *)(settings + 0x38), 0,
                    *(const s32 *)(settings + 0x44),
                    *(const s32 *)(settings + 0x48));
    SetBg3ControlBitmap(*(const s32 *)(settings + 0x54), 0,
                    *(const s32 *)(settings + 0x5C),
                    *(const s32 *)(settings + 0x60));
    break;
  case 5:
    SetBg0Control(
        *(const s32 *)(settings + 0x14), *(const s32 *)(settings + 0x18),
        *(const s32 *)(settings + 0x1C), *(const s32 *)(settings + 0x20), 0);
    SetBg1Control(
        *(const s32 *)(settings + 0x24), *(const s32 *)(settings + 0x28),
        *(const s32 *)(settings + 0x2C), *(const s32 *)(settings + 0x30), 0);
    SetMainAffineBackground(
        (AffineScreenSize) * (const int *)(settings + 60), (AffineOverflow)0,
        (ScreenBaseBlock) * (const int *)(settings + 68),
        (CharacterBaseBlock) * (const int *)(settings + 72));
    SetBg3ControlBitmap(*(const s32 *)(settings + 0x54), 0,
                    *(const s32 *)(settings + 0x5C),
                    *(const s32 *)(settings + 0x60));
    break;
  }
  unsigned temp_r0_2 = *(const u32 *)(settings + 0x130);
  switch (temp_r0_2) {
  default:
    break;
  case 0:
    SetSubBg0Control(
        *(const s32 *)(settings + 0x13C), *(const s32 *)(settings + 0x140),
        *(const s32 *)(settings + 0x144), *(const s32 *)(settings + 0x148), 0);
    SetSubBg1Control(
        *(const s32 *)(settings + 0x14C), *(const s32 *)(settings + 0x150),
        *(const s32 *)(settings + 0x154), *(const s32 *)(settings + 0x158), 0);
    SetSubBg2ControlText(
        *(const s32 *)(settings + 0x15C), *(const s32 *)(settings + 0x168),
        *(const s32 *)(settings + 0x16C), *(const s32 *)(settings + 0x170));
    *(volatile u16 *)0x400100e =
        (((((*(const unsigned *)(settings + 372) << 14) |
            (*(volatile u16 *)0x400100e & 0x43u)) |
           (*(const unsigned *)(settings + 384) << 7)) |
          (*(const unsigned *)(settings + 388) << 8)) |
         (*(const unsigned *)(settings + 392) << 2));
    break;
  case 1:
    SetSubBg0Control(
        *(const s32 *)(settings + 0x13C), *(const s32 *)(settings + 0x140),
        *(const s32 *)(settings + 0x144), *(const s32 *)(settings + 0x148), 0);
    SetSubBg1Control(
        *(const s32 *)(settings + 0x14C), *(const s32 *)(settings + 0x150),
        *(const s32 *)(settings + 0x154), *(const s32 *)(settings + 0x158), 0);
    SetSubBg2ControlText(
        *(const s32 *)(settings + 0x15C), *(const s32 *)(settings + 0x168),
        *(const s32 *)(settings + 0x16C), *(const s32 *)(settings + 0x170));
    SetSubBg3ControlAffine(*(const s32 *)(settings + 0x178), 0,
                    *(const s32 *)(settings + 0x184),
                    *(const s32 *)(settings + 0x188));
    break;
  case 2:
    SetSubBg0Control(
        *(const s32 *)(settings + 0x13C), *(const s32 *)(settings + 0x140),
        *(const s32 *)(settings + 0x144), *(const s32 *)(settings + 0x148), 0);
    SetSubBg1Control(
        *(const s32 *)(settings + 0x14C), *(const s32 *)(settings + 0x150),
        *(const s32 *)(settings + 0x154), *(const s32 *)(settings + 0x158), 0);
    SetSubBg2ControlAffine(*(const s32 *)(settings + 0x160), 0,
                    *(const s32 *)(settings + 0x16C),
                    *(const s32 *)(settings + 0x170));
    SetSubBg3ControlAffine(*(const s32 *)(settings + 0x178), 0,
                    *(const s32 *)(settings + 0x184),
                    *(const s32 *)(settings + 0x188));
    break;
  case 3:
    SetSubBg0Control(
        *(const s32 *)(settings + 0x13C), *(const s32 *)(settings + 0x140),
        *(const s32 *)(settings + 0x144), *(const s32 *)(settings + 0x148), 0);
    SetSubBg1Control(
        *(const s32 *)(settings + 0x14C), *(const s32 *)(settings + 0x150),
        *(const s32 *)(settings + 0x154), *(const s32 *)(settings + 0x158), 0);
    SetSubBg2ControlText(
        *(const s32 *)(settings + 0x15C), *(const s32 *)(settings + 0x168),
        *(const s32 *)(settings + 0x16C), *(const s32 *)(settings + 0x170));
    SetSubBg3ControlBitmap(*(const s32 *)(settings + 0x17C), 0,
                    *(const s32 *)(settings + 0x184),
                    *(const s32 *)(settings + 0x188));
    break;
  case 4:
    SetSubBg0Control(
        *(const s32 *)(settings + 0x13C), *(const s32 *)(settings + 0x140),
        *(const s32 *)(settings + 0x144), *(const s32 *)(settings + 0x148), 0);
    SetSubBg1Control(
        *(const s32 *)(settings + 0x14C), *(const s32 *)(settings + 0x150),
        *(const s32 *)(settings + 0x154), *(const s32 *)(settings + 0x158), 0);
    SetSubBg2ControlAffine(*(const s32 *)(settings + 0x160), 0,
                    *(const s32 *)(settings + 0x16C),
                    *(const s32 *)(settings + 0x170));
    SetSubBg3ControlBitmap(*(const s32 *)(settings + 0x17C), 0,
                    *(const s32 *)(settings + 0x184),
                    *(const s32 *)(settings + 0x188));
    break;
  case 5:
    SetSubBg0Control(
        *(const s32 *)(settings + 0x13C), *(const s32 *)(settings + 0x140),
        *(const s32 *)(settings + 0x144), *(const s32 *)(settings + 0x148), 0);
    SetSubBg1Control(
        *(const s32 *)(settings + 0x14C), *(const s32 *)(settings + 0x150),
        *(const s32 *)(settings + 0x154), *(const s32 *)(settings + 0x158), 0);
    SetSubAffineBackground(
        (AffineScreenSize) * (const int *)(settings + 356), (AffineOverflow)0,
        (ScreenBaseBlock) * (const int *)(settings + 364),
        (CharacterBaseBlock) * (const int *)(settings + 368));
    SetSubBg3ControlBitmap(*(const s32 *)(settings + 0x17C), 0,
                    *(const s32 *)(settings + 0x184),
                    *(const s32 *)(settings + 0x188));
    break;
  }
  SetDisplayRegister18(*(const s32 *)(settings + 0x64));
  SetDisplayRegister19(*(const s32 *)(settings + 0x68));
  SetDisplayRegister20(*(const s32 *)(settings + 0x6C));
  SetDisplayRegister21(*(const s32 *)(settings + 0x70));
  SetDisplayRegister22(*(const s32 *)(settings + 0x18C));
  SetDisplayRegister23(*(const s32 *)(settings + 0x190));
  SetDisplayRegister24(*(const s32 *)(settings + 0x194));
  SetDisplayRegister25(*(const s32 *)(settings + 0x198));
  G2x_SetBGyAffine_(
      0x04000020, (unsigned)(settings + 0x74), *(const s32 *)(settings + 0x84),
      *(const s32 *)(settings + 0x88), *(const s32 *)(settings + 0x8C),
      *(const s32 *)(settings + 0x90));
  G2x_SetBGyAffine_(
      0x04000030, (unsigned)(settings + 0x94), *(const s32 *)(settings + 0xA4),
      *(const s32 *)(settings + 0xA8), *(const s32 *)(settings + 0xAC),
      *(const s32 *)(settings + 0xB0));
  G2x_SetBGyAffine_(
      0x04001020, (unsigned)(settings + 0x19C),
      *(const s32 *)(settings + 0x1AC), *(const s32 *)(settings + 0x1B0),
      *(const s32 *)(settings + 0x1B4), *(const s32 *)(settings + 0x1B8));
  G2x_SetBGyAffine_(
      0x04001030, (unsigned)(settings + 0x1BC),
      *(const s32 *)(settings + 0x1CC), *(const s32 *)(settings + 0x1D0),
      *(const s32 *)(settings + 0x1D4), *(const s32 *)(settings + 0x1D8));
  SetDisplayRegister26(*(const s32 *)(settings + 0xB4),
                       *(const s32 *)(settings + 0xB8));
  SetDisplayRegister27(*(const s32 *)(settings + 0xBC),
                       *(const s32 *)(settings + 0xC0));
  if (ReadDisplayControl(0x4000000).mode == 0 ||
      ReadDisplayControl(0x4000000).mode == 1 ||
      ReadDisplayControl(0x4000000).mode == 3) {
    SetDisplayRegister28(*(const s32 *)(settings + 0xC4),
                         *(const s32 *)(settings + 0xC8));
  }
  if (ReadDisplayControl(0x4000000).mode == 0) {
    SetDisplayRegister29(*(const s32 *)(settings + 0xCC),
                         *(const s32 *)(settings + 0xD0));
  }
  SetDisplayRegister30(*(const s32 *)(settings + 0x1DC),
                       *(const s32 *)(settings + 0x1E0));
  SetDisplayRegister31(*(const s32 *)(settings + 0x1E4),
                       *(const s32 *)(settings + 0x1E8));

  if (ReadDisplayControl(0x4001000).mode == 0 ||
      ReadDisplayControl(0x4001000).mode == 1 ||
      ReadDisplayControl(0x4001000).mode == 3) {
    SetDisplayRegister32(*(const s32 *)(settings + 0x1EC),
                         *(const s32 *)(settings + 0x1F0));
  }
  if (ReadDisplayControl(0x4001000).mode == 0) {
    SetDisplayRegister33(*(const s32 *)(settings + 0x1F4),
                         *(const s32 *)(settings + 0x1F8));
  }
  SetWindowBounds8(
      *(const s32 *)(settings + 0xD4), *(const s32 *)(settings + 0xDC),
      *(const s32 *)(settings + 0xD8), *(const s32 *)(settings + 0xE0));
  SetWindowBounds9(
      *(const s32 *)(settings + 0xE4), *(const s32 *)(settings + 0xEC),
      *(const s32 *)(settings + 0xE8), *(const s32 *)(settings + 0xF0));
  SetWindowPlanes0(*(const s32 *)(settings + 0xF4),
                   *(const u8 *)(settings + 0xF8));
  SetWindowPlanes1(*(const s32 *)(settings + 0xFC),
                   *(const u8 *)(settings + 0x100));
  SetWindowPlanes2(*(const s32 *)(settings + 0x104),
                   *(const u8 *)(settings + 0x108));
  SetWindowPlanes3(*(const s32 *)(settings + 0x10C),
                   *(const u8 *)(settings + 0x110));
  SetDisplayRegister34(*(const s32 *)(settings + 0x114));
  SetWindowBounds10(
      *(const s32 *)(settings + 0x1FC), *(const s32 *)(settings + 0x204),
      *(const s32 *)(settings + 0x200), *(const s32 *)(settings + 0x208));
  SetWindowBounds11(
      *(const s32 *)(settings + 0x20C), *(const s32 *)(settings + 0x214),
      *(const s32 *)(settings + 0x210), *(const s32 *)(settings + 0x218));
  SetWindowPlanes4(*(const s32 *)(settings + 0x21C),
                   *(const u8 *)(settings + 0x220));
  SetWindowPlanes5(*(const s32 *)(settings + 0x224),
                   *(const u8 *)(settings + 0x228));
  SetWindowPlanes6(*(const s32 *)(settings + 0x22C),
                   *(const u8 *)(settings + 0x230));
  SetWindowPlanes7(*(const s32 *)(settings + 0x234),
                   *(const u8 *)(settings + 0x238));
  SetDisplayRegister35(*(const s32 *)(settings + 0x23C));
  unsigned temp_r0_3 = *(const s32 *)(settings + 0x118);
  switch (temp_r0_3) {
  case 0:
    *(volatile s16 *)0x04000050 = 0;
    break;
  case 1:
    BuildWindowControl(0x04000050, *(const s32 *)(settings + 0x11C),
                    *(const s32 *)(settings + 0x120),
                    *(const s32 *)(settings + 0x124),
                    *(const s32 *)(settings + 0x128));
    break;
  case 2:
    SetDisplayBlendParams(
        0x04000050, *(const s32 *)(settings + 0x11C),
        *(const s32 *)(settings + 0x120), *(const s32 *)(settings + 0x124),
        *(const s32 *)(settings + 0x128), *(const s32 *)(settings + 0x12C));
    break;
  }
  unsigned temp_r0_4 = *(const s32 *)(settings + 0x240);
  switch (temp_r0_4) {
  case 0:
    *(volatile s16 *)0x04001050 = 0;
    break;
  case 1:
    BuildWindowControl(0x04001050, *(const s32 *)(settings + 0x244),
                    *(const s32 *)(settings + 0x248),
                    *(const s32 *)(settings + 0x24C),
                    *(const s32 *)(settings + 0x250));
    break;
  case 2:
    SetDisplayBlendParams(
        0x04001050, *(const s32 *)(settings + 0x244),
        *(const s32 *)(settings + 0x248), *(const s32 *)(settings + 0x24C),
        *(const s32 *)(settings + 0x250), *(const s32 *)(settings + 0x254));
    break;
  }
}
