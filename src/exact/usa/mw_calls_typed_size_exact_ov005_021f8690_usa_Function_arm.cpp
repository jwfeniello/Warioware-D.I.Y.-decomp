/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawTransferEntryText ov005_021f8690_usa_Function
#define SetTransferSlotEnabled target_0220185c
#define GetMessageString target_0200c3cc
#define Transfer_Call02021ea0 target_02026614
#define ShowTransferModePanelLayout target_021fa784
#define SetTransferMenuAction target_021f8598
#define SetControlVisibility target_0200ea20
#define GetPackedLength target_02203820
#define StringReplaceRange target_020b1ab8
#define DrawSceneText_02201974 target_02201974
#define gMessageBank target_021a2760
#define GetTransferContext_020263b8 target_020263b8
#define SetTransferDialogText target_021fc71c
#define MemCopyAsm target_020956d8
#define MemFill32_0209561c target_0209561c
#define InitTextEditor target_0203b250
#define ShowTextEditorControls target_02202bcc
#define ClearThreeWords target_021e3bf0
#define StringReserve target_020b18dc
#define CallAndReturnNonZero target_020265e0
#define Strlen_020ab40c target_020ab40c
#define GetStringData target_021e3c0c
#define StringDestruct target_020b18b4
#define CopyTilesWithDefault target_01ff87cc
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))

typedef void (*Method)(void *, int);
union Point { struct { int x, y; }; int w[2]; };
struct Tag {};
struct Pos { int x, y; Pos(int x_, int y_) : x(x_), y(y_) {} };
#define PT(o) (*(Point *)(target_02204fa0 + (o)))
#define SPT(o) (*(Point *)(self + (o)))

extern "C" {
int GetTransferContext_020263b8(void);
int GetMessageString(void *, int);
void SetTransferDialogText(void *, int, int);
void SetTransferSlotEnabled(void *, int, int, int);
// Copies a 0x13-byte record; the size and index are still in r2/r3.
void MemCopyAsm(void *, void *, int, int);
void MemFill32_0209561c(void *, int, int);
u64 Transfer_Call02021ea0(int, int);
void ShowTransferModePanelLayout(void *, int);
void InitTextEditor(int, int, int, int, int);
void ShowTextEditorControls(void *, u8 *, Pos, Pos, int, int);
void SetTransferMenuAction(void *, int);
void SetControlVisibility(void *, int);
void ClearThreeWords(void *);
void StringReserve(void *, int);
void CallAndReturnNonZero(void *, u32, u32);
int GetPackedLength(void *);
int Strlen_020ab40c(const char *);
void StringReplaceRange(void *, int, int, const char *, const char *, Tag);
void *GetStringData(void *);
void DrawSceneText_02201974(void *, void *, int, int, int, int);
void StringDestruct(void *);
void CopyTilesWithDefault(void *, int, int);
extern u8 gMessageBank[];
extern u8 target_02204fa0[];
extern char target_022084d8[];
extern int target_021a2bc8;
extern int target_021a2b84;
extern u8 *target_021a2b90;
}

extern "C" void DrawTransferEntryText(u8 *self, int show, int quiet,
                                             int skip) {
  if (skip != 0)
    return;
  int h = GetTransferContext_020263b8();
  if (show) {
    SetTransferDialogText(self, GetMessageString(gMessageBank, 0x70014), 0);
    SPT(0x28d5c) = PT(0x108);
    SetTransferSlotEnabled(self, 1, 1, 0);
    SPT(0x28d64) = PT(0x468);
    SetTransferSlotEnabled(self, 2, 1, 0);
    u8 *f = self + 0x4adc;
    f[0x190] |= 0x80;
    f[0x300] |= 0x80;
    if (quiet) {
      int off = target_021a2b84 + target_021a2bc8 * 5;
      u8 *g = target_021a2b90;
      if ((g + off)[0x69a] != 0)
        MemCopyAsm(g + 0x2e4 + off * 0x13, g + 0x730, 0x13, off);
      else
        MemFill32_0209561c(g + 0x730, 0, 0x13);
    }
    int off = target_021a2b84 + target_021a2bc8 * 5;
    int has = 0;
    if ((target_021a2b90 + off)[0x69a] != 0 && Transfer_Call02021ea0(h, off) != 0)
      has = 1;
    ShowTransferModePanelLayout(self, has ? 0x15 : 0x14);
    InitTextEditor(I32(self, 0x22bd8), 0, 9, 0x76, 0x34);
    ShowTextEditorControls(self, target_021a2b90 + 0x730,
                    Pos(PT(0x460).x, PT(0x460).y - 0x70),
                    Pos(PT(0x458).x, PT(0x458).y - 0x70),
                    I32(self, 0x4de0) <= 0, I32(self, 0x4de0) > 0);
    SetTransferMenuAction(self, 1);
    SPT(0x28d44) = PT(0x450);
    if (has) {
      // r2/r3 are leftovers: the comparator counts them as read through the
      // tail branch to 0x02021ea0.
      u64 v = Transfer_Call02021ea0(h, off);
      u8 *obj = self + 0x28c00;
      Method *vt = *(Method **)(self + 0x28c14);
      vt[1](obj, 0);
      u8 str[12];
      char digits[16];
      ClearThreeWords(str);
      StringReserve(str, 0xf);
      CallAndReturnNonZero(digits, (u32)v, (u32)(v >> 32));
      int i;
      const char *sep = target_022084d8;
      for (i = 0; i < 12; i++) {
        if (i % 4 == 0 && i != 0) {
          Tag t1;
          int len = GetPackedLength(str);
          StringReplaceRange(str, len, 0, sep,
                          sep + Strlen_020ab40c(sep),
                          t1);
        }
        char c[1];
        Tag t2;
        c[0] = digits[i];
        int len = GetPackedLength(str);
        StringReplaceRange(str, len, 0, c, c + 1, t2);
      }
      DrawSceneText_02201974(self, GetStringData(str), 0xa4, 0x15, 0x48, 1);
      StringDestruct(str);
      DrawSceneText_02201974(self, (void *)GetMessageString(gMessageBank, 0x700a3),
                      0x9b, 0x15, 0x60, 1);
      CopyTilesWithDefault(self + 0x28bd8, 0x16, 0x20);
    }
  } else {
    SetTransferMenuAction(self, 0);
    u8 *f = self + 0x4adc;
    f[0x190] &= ~0x80;
    f[0x300] &= ~0x80;
    if (!quiet) {
      SetControlVisibility((void *)I32(self, 0x22bd8), 0);
      ShowTransferModePanelLayout(self, 0xa);
      SetTransferSlotEnabled(self, 2, 0, 1);
    }
  }
  SetControlVisibility(self + 0x6e74, show == 0);
}

