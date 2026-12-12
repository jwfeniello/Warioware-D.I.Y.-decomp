/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NormalizeTransferMode target_0220247c
#define MemCopyAsm target_020956d8
#define SetControlVisibility target_0200ea20
#define gSaveManager target_021a2d24
#define MI_CpuFill8 target_0209561c
#define ResetTileRowAndPointer target_0202b428
#define ShowTransferModePanelLayout target_021fa784
#define LayoutKeyboardTextControls target_020422a8
#define DisplayTransferName target_02201dd8
#define CheckFlag10Condition target_022028e4
#define UpdateTransferSlotAvailability target_021fcf48
/* NAMES END */
typedef unsigned char u8;
typedef int s32;

extern "C" {
extern u8 target_021c5d28[];
extern u8 gSaveManager[];
extern u8 target_02204fa0[];
void MI_CpuFill8(void *, int, int);
void MemCopyAsm(void *, void *, int);
int NormalizeTransferMode(int);
void ResetTileRowAndPointer(void *, int);
void ShowTransferModePanelLayout(u8 *, int);
void LayoutKeyboardTextControls(void *, int);
void SetControlVisibility(void *, int);
void target_0203f134(void *, int, int, int, void *, int, int, int, int, int,
                     int, int, int, int);
void DisplayTransferName(u8 *, int);
int CheckFlag10Condition(u8 *);
void UpdateTransferSlotAvailability(u8 *, int, int);
}

#define W(o) (*(s32 *)(self + (o)))
#define B(o) (*(u8 *)(self + (o)))
#define G(o) (*(s32 *)(target_02204fa0 + (o)))

extern "C" void ov005_021fcbf4_usa_Function(u8 *self, int a, int b, int slot,
                                            int e) {
  int mode = W(0x25e4);
  int flag = 1;
  u8 *dst;
  int x1, y1, x2, y2, x3, y3;
  if (!(mode == 1 || mode == 0) && W(0x39fa8) == 0)
    flag = 0;
  B(0x2551) = 0;
  B(0x25ab) = b;
  W(0x25cc) = slot;
  B(0x25ac) = a;
  B(0x25de) = 1;
  if (a != 0)
    flag = 0;
  if (W(0x39fa8) != 0) {
    MI_CpuFill8(target_021c5d28, 0, 0x5b00);
    MemCopyAsm(*(void **)(self + 0x39fa8), target_021c5d28, 0x100);
  } else {
    MemCopyAsm((void *)(slot * 0x5b00 + W(0x39fa4)), target_021c5d28,
                    0x5b00);
  }
  if (a != 0)
    ResetTileRowAndPointer(gSaveManager, NormalizeTransferMode(slot));
  ShowTransferModePanelLayout(self, 0xc);
  LayoutKeyboardTextControls(self + 0x22bdc, NormalizeTransferMode(slot));
  W(0x22b78) = NormalizeTransferMode(slot);
  W(0x22bb4) = x1 = G(0x598);
  W(0x22bb8) = y1 = G(0x59c) - 0x70;
  W(0x22bc4) = x2 = G(0x5b0);
  W(0x22bc8) = y2 = G(0x5b4) - 0x70;
  W(0x22bcc) = x3 = G(0x5d0);
  W(0x22bd0) = y3 = G(0x5d4) - 0x70;
  B(0x22b92) = a;
  SetControlVisibility(self + 0x22728, (u8)a);
  B(0x22b93) = a;
  W(0x22b98) = b;
  B(0x22b95) = W(0x25e4) == 0;
  if (b != 0)
    dst = a != 0 ? self + 0x28b24 : self + 0x28afc;
  else
    dst = self + 0x28b10;
  target_0203f134(self + 0x191f4, b != 0 ? 0 : 2, e & ~(e >> 31), -1, dst, 0,
                  (unsigned)e >> 31, flag, x3, y3, x2, y2, x1, y1);
  SetControlVisibility(self + 0x191f4, 1);
  if (W(0x22b84) < 0)
    B(0x2551) = 1;
  DisplayTransferName(self, b);
  UpdateTransferSlotAvailability(self, CheckFlag10Condition(self), 0);
}
