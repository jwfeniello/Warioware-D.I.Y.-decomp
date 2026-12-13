/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferModePanelLayout ov005_021fa784_usa_Function
#define ActivateTransferPanelCallbacks target_021fb90c
#define FillTilemapRange target_02008e20
#define FillTilemapSequence target_02009770
#define gBgLayers target_021a0ad0
#define CopyTransferEntryData target_021fa554
#define DrawTransferModeTilemap target_021fb9c4
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))

extern "C" void ActivateTransferPanelCallbacks(void *, int);
extern "C" void FillTilemapRange(void *, int);
extern "C" void FillTilemapSequence(void *, int, int, u16, int, int);
extern "C" void CopyTransferEntryData(void *, int, u8 *);
extern "C" void DrawTransferModeTilemap(void *);
extern "C" u8 gScreens[];
extern "C" u8 gBgLayers[];
extern "C" int target_021a2bd8;

#define G(o) I32(g, o)

extern "C" void ShowTransferModePanelLayout(u8 *self, int kind) {
  u8 *g = gScreens;
  u8 *bg = gBgLayers;
  int mask = 0, anim = 0, flash = 0, after = 0, tone = 0xd;
  u8 *slots[8];
  u8 enabled[8];
  u8 shown[8];
  for (int i = 0; i < 8; i++) {
    slots[i] = 0;
    enabled[i] = 0;
    shown[i] = 0;
  }
  G(0x48) = 6;
  G(0x68) = 0;
  G(0x6c) = 1;
  G(0x70) = 2;
  G(0x64) = 3;
  G(0x30) = 3;
  G(0x14) = 0;
  G(0x24) = 2;
  G(0x34) = 2;
  G(0x4c) = 2;
  G(0x20) = 1;
  G(0x60) = 1;
  ActivateTransferPanelCallbacks(self, 0);
  I32(self, 0x28d20)++;
  I32(self, 0x28d18) = kind;
  shown[1] = 1;
#define b (self + 0x28000)
  switch (kind) {
  case 0:
    slots[0] = b + 0x8f4;
    mask = 3;
    break;
  case 1:
    slots[0] = b + 0x908;
    mask = 3;
    break;
  case 2:
    after = 1;
    slots[0] = b + 0x908;
    slots[3] = b + 0x994;
    mask = 0xb;
    break;
  case 3:
    after = 1;
    slots[0] = b + 0x8f4;
    slots[3] = b + 0x91c;
    mask = 0xb;
    break;
  case 4:
  case 5:
  case 6:
  case 7: {
    int k = 0;
    switch (kind - 4) {
    case 0: k = 0xa; break;
    case 1: k = 0xb; break;
    case 2: k = 0xc; break;
    case 3: k = 0xd; break;
    }
    after = 1;
    anim = 1;
    slots[0] = b + 0x908;
    slots[3] = b + 0x8cc + k * 0x14;
    slots[2] = b + 0xb74;
    mask = 0xf;
    break;
  }
  case 8:
    after = 1;
    anim = 1;
    slots[0] = b + 0x8f4;
    slots[3] = b + 0x91c;
    slots[2] = b + 0xb74;
    mask = 0xf;
    break;
  case 9:
    after = 1;
    slots[0] = b + 0x8f4;
    slots[3] = b + 0x930;
    slots[2] = b + 0xb74;
    mask = 0xf;
    break;
  case 10:
    after = 1;
    slots[0] = b + 0x8f4;
    slots[3] = b + 0x944;
    slots[2] = b + 0xb74;
    mask = 0xf;
    break;
  case 11:
    after = 1;
    slots[0] = b + 0x8f4;
    slots[2] = b + 0xb74;
    mask = 7;
    break;
  case 12:
    mask = 0xf;
    G(0x48) = 5;
    G(0x34) = 1;
    flash = 1;
    slots[0] = b + 0x8f4;
    if (self[0x25ab] != 0)
      slots[3] = b + 0xad4;
    else
      slots[3] = b + 0xae8;
    shown[2] = 1;
    G(0x68) = 0;
    G(0x70) = 1;
    G(0x6c) = 2;
    G(0x64) = 3;
    break;
  case 13:
    mask = 0xf;
    slots[0] = b + 0x8f4;
    G(0x34) = 1;
    G(0x4c) = 1;
    slots[3] = target_021a2bd8 == 0 ? b + 0x9e4 : b + 0x9f8;
    anim = 1;
    slots[2] = b + 0xb74;
    ActivateTransferPanelCallbacks(self, 1);
    G(0x68) = 0;
    G(0x6c) = 1;
    G(0x70) = 2;
    G(0x64) = 3;
    break;
  case 14:
    anim = 1;
    slots[3] = b + 0xa84;
    slots[2] = b + 0xb74;
    mask = 0xe;
    break;
  case 15:
    anim = 1;
    slots[3] = b + 0xa98;
    slots[2] = b + 0xb74;
    mask = 0xe;
    break;
  case 16:
  case 17:
  case 18:
    mask = 0xf;
    switch (kind) {
    case 16:
      slots[0] = b + 0xa0c;
      break;
    case 17:
      slots[0] = b + 0xa34;
      break;
    case 18:
      slots[0] = b + 0xa5c;
      break;
    }
    anim = 1;
    slots[2] = b + 0xb74;
    shown[3] = 1;
    shown[2] = 1;
    G(0x68) = 0;
    G(0x64) = 1;
    G(0x6c) = 2;
    G(0x70) = 3;
    break;
  case 19:
    anim = 1;
    slots[3] = b + 0xaac;
    slots[2] = b + 0xb74;
    G(0x68) = 0;
    G(0x64) = 1;
    G(0x6c) = 2;
    G(0x70) = 3;
    mask = 0xe;
    break;
  case 20:
    slots[0] = b + 0x8f4;
    slots[3] = b + 0x958;
    mask = 0xb;
    break;
  case 21:
    anim = 1;
    slots[0] = b + 0x8f4;
    slots[3] = b + 0x96c;
    slots[2] = b + 0xb74;
    mask = 0xf;
    break;
  case 22:
    slots[0] = b + 0x8f4;
    slots[3] = b + 0x980;
    mask = 0xb;
    break;
  case 23:
  case 24:
    anim = 1;
    slots[0] = b + 0x8cc + (kind - 0x17) * 0x14;
    slots[2] = b + 0xb74;
    mask = 7;
    tone = 0xa;
    break;
  }
  G(0x10) = mask | 0x10;
  if (mask & 1)
    enabled[0] = 1;
  if (mask & 2)
    enabled[1] = 1;
  if (mask & 4)
    enabled[2] = 1;
  if (mask & 8)
    enabled[3] = 1;
  if (mask & 2)
    FillTilemapRange(bg + 0x14, 0);
  if (anim) {
    b[0xb84] = 1;
    FillTilemapRange(b + 0xb74, 0);
    FillTilemapSequence(b + 0xb74, 0, 0, (u16)((tone << 12) | 1), 0x20, 0x14);
  }
  if (flash) {
    slots[3][0x10] = 1;
    FillTilemapSequence(slots[3], 0, 0, 0xd3e0, 0x10, 2);
  }
  for (int i = 0; i < 4; i++) {
    if (slots[i] != 0)
      CopyTransferEntryData(self, i, slots[i]);
    u8 e = enabled[i];
    gBgLayers[i * 0x14 + 0x10] = e;
    b[0xd24 + i] = (e != 0 && shown[i] != 0) ? 1 : 0;
  }
  if (after)
    DrawTransferModeTilemap(self);
}
