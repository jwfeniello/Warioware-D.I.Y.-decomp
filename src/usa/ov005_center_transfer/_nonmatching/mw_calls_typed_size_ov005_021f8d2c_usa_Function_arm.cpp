/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferSlotEnabled target_0220185c
#define ShowTransferModePanelLayout target_021fa784
#define SetTransferMenuAction target_021f8598
#define SetControlVisibility target_0200ea20
#define GetTransferContext_020263b8 target_020263b8
#define GetMessageString target_0200c3cc
#define SetTransferDialogText target_021fc71c
#define Transfer_ReleaseWorkerEntry target_02026614
#define FormatTransferMessageText target_021decc0
#define LayoutKeyboard target_0203b250
#define ShowTextEditorControls target_02202bcc
#define gMessageBank target_021a2760
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))

extern "C" int GetTransferContext_020263b8(void);
extern "C" int GetMessageString(void *, int);
extern "C" void SetTransferDialogText(void *, int, int);
extern "C" void SetTransferSlotEnabled(void *, int, int, int);
extern "C" u64 Transfer_ReleaseWorkerEntry(int, int, u8 *, int);
extern "C" void ShowTransferModePanelLayout(void *, int, int, int);
extern "C" void FormatTransferMessageText(u8 *, u32, u32, int);
extern "C" void LayoutKeyboard(int, int, int, int, int);
extern "C" void ShowTextEditorControls(void *, u8 *, int, int, int, int, int, int);
extern "C" void SetTransferMenuAction(void *, int);
extern "C" void SetControlVisibility(void *, int);
extern "C" u8 gMessageBank[];
extern "C" u8 target_02204fa0[];
extern "C" u8 target_022053a8[];
extern "C" int target_021a2bc8;
extern "C" int target_021a2b84;
extern "C" u8 *target_021a2b90;

extern "C" void ov005_021f8d2c_usa_Function(u8 *self, int show, int quiet,
                                             int skip) {
  if (skip != 0)
    return;
  int h = GetTransferContext_020263b8();
  if (show) {
    SetTransferDialogText(self, GetMessageString(gMessageBank, 0x70013), 0);
    I32(self, 0x28d5c) = I32(target_02204fa0, 0x430);
    I32(self, 0x28d60) = I32(target_02204fa0, 0x434);
    SetTransferSlotEnabled(self, 1, 1, 0);
    I32(self, 0x28d64) = I32(target_02204fa0, 0x428);
    I32(self, 0x28d68) = I32(target_02204fa0, 0x42c);
    SetTransferSlotEnabled(self, 2, 1, 0);
    self[0x4c6c] |= 0x80;
    self[0x4ddc] |= 0x80;
    // Several callees save r3 on entry, so its leftover value is compared.
    int left = 0;
    if (quiet) {
      u8 *g = target_021a2b90;
      I32(g, 0x744) = 0;
      I32(g, 0x748) = 0;
      int base = target_021a2b84;
      int off = base + target_021a2bc8 * 5;
      left = base;
      if (g[off + 0x69a] != 0) {
        // The conversion also sees the scratch registers left by the test.
        u64 v = Transfer_ReleaseWorkerEntry(h, off, g, base);
        I32(target_021a2b90, 0x744) = (u32)v;
        I32(target_021a2b90, 0x748) = (u32)(v >> 32);
      }
    }
    ShowTransferModePanelLayout(self, 0x16, 0, left);
    u8 buf[0x28];
    u8 *g = target_021a2b90;
    u32 hi = I32(g, 0x748), lo = I32(g, 0x744);
    if (hi == 0 && lo == 0)
      buf[0] = 0;
    else
      FormatTransferMessageText(buf, lo, hi, 0);
    LayoutKeyboard(I32(self, 0x22bd8), 1, 0xc, 0x18, 0x50);
    g = target_021a2b90;
    hi = I32(g, 0x748);
    lo = I32(g, 0x744);
    int nz = (hi != 0 || lo != 0);
    int z = (hi == 0 && lo == 0);
    ShowTextEditorControls(self, buf, I32(target_02204fa0, 0xab0),
                    I32(target_02204fa0, 0xab4) - 0x70,
                    I32(target_02204fa0, 0xaa0),
                    I32(target_02204fa0, 0xaa4) - 0x70, nz, z);
    SetTransferMenuAction(self, 1);
    I32(self, 0x28d44) = I32(target_02204fa0, 0x98);
    I32(self, 0x28d48) = I32(target_02204fa0, 0x9c);
  } else {
    SetTransferMenuAction(self, 0);
    self[0x4c6c] &= ~0x80;
    self[0x4ddc] &= ~0x80;
    if (!quiet) {
      SetControlVisibility((void *)I32(self, 0x22bd8), 0);
      int x = I32(self, 0x2544);
      int y = I32(self, 0x2548);
      int differ = 1;
      if (x == I32(target_02204fa0, 0x408)) {
        int r = 0;
        if (y != I32(target_022053a8, 4)) {
          if (I32(self, 0x2544) != 0)
            r = 1;
        }
        if (r == 0)
          differ = 0;
      }
      if (!differ) {
        ShowTransferModePanelLayout(self, 0xa, y, 0);
        SetTransferSlotEnabled(self, 2, 0, 1);
      } else {
        SetTransferSlotEnabled(self, 2, 1, 0);
      }
    }
  }
  SetControlVisibility(self + 0x6e74, show == 0);
}
