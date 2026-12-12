/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetInnerFieldF9C target_0202655c
#define HasSaveFieldF9C target_02026544
#define IsTransferStateBReady target_020264d8
#define ShowMenuStatusDetails target_02200164
#define ShowTransferMenuPrompt target_021fcb2c
#define SetTransferPromptCallback target_021fc004
#define IsTransferReceiveModeActive target_021ea9f4
#define FinishTransferAndSave target_021fc5f8
#define Transfer_GetByte31A8 target_0202644c
#define gMessageBank target_021a2760
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define GetTransferContext_020263b8 target_020263b8
#define IsTransferWidgetInactive target_02202b90
#define IsTransferWidgetActive target_02202b54
#define UpdateTransferPromptChoice target_022004ac
#define OpenMenuActionDialog target_02200344
#define InitWideStringNameEntry target_02020b98
#define InitializeUoreSettings target_021e0bbc
#define TransferInitializeWorkerStorage target_020263f0
#define Transfer_Call020219cc target_0202646c
#define Transfer_Call02021a78 target_0202647c
#define GetInnerFieldFAC target_02026568
#define Transfer_Call02023c64 target_02026574
#define GetMessageString target_0200c3cc
#define ConfigurePromptWindow_02038514 target_02038514
#define ConfigurePromptActions_02038290 target_02038290
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define Transfer_Call02021ae8 target_02026584
#define Transfer_GetWord31B0 target_02026504
#define IsTransferStatus3Or5 target_02200328
#define Transfer_GetByte31AA target_0202649c
#define Transfer_Call0202178c target_02026418
#define Transfer_GetByte31A9 target_0202648c
#define ClearTransferContextFlags target_022003f0
/* NAMES END */
typedef unsigned char u8;
typedef int s32;

struct Pair {
  s32 x, y;
};

extern "C" {
extern u8 target_02204fa0[];
extern u8 *target_021a2b90;
extern Pair target_02205090, target_02205088, target_02205068, target_020bfc00;
extern u8 gMessageBank[];
int MarkTransferPromptRequestAndCheckIdle(u8 *);
u8 *GetTransferContext_020263b8(void);
int IsTransferWidgetInactive(u8 *);
int IsTransferWidgetActive(u8 *);
int HasSaveFieldF9C(u8 *);
int UpdateTransferPromptChoice(u8 *, int, int);
int IsTransferStateBReady(u8 *);
void ShowMenuStatusDetails(u8 *, Pair);
void OpenMenuActionDialog(u8 *, Pair);
void InitWideStringNameEntry(void *);
void InitializeUoreSettings(void *);
void TransferInitializeWorkerStorage(u8 *, void *, u8 *, u8 *, int, int);
void Transfer_Call020219cc(u8 *);
void Transfer_Call02021a78(u8 *, int);
int GetInnerFieldF9C(u8 *);
int GetInnerFieldFAC(u8 *);
int Transfer_Call02023c64(u8 *);
u8 *GetMessageString(void *, int);
void ShowTransferMenuPrompt(u8 *, u8 *, u8 *, u8 *);
void ConfigurePromptWindow_02038514(u8 *, Pair, Pair);
void ConfigurePromptActions_02038290(u8 *, int, Pair, Pair, Pair, Pair, Pair, Pair);
int IsTransferReceiveModeActive(u8 *);
void ConfigurePromptWindow_020386ec(u8 *, u8 *, Pair);
void SetTransferPromptCallback(u8 *, int, Pair);
void PlaySoundEffect(void *, int);
int FinishTransferAndSave(u8 *, int);
void Transfer_Call02021ae8(u8 *, int);
int Transfer_GetWord31B0(u8 *);
int IsTransferStatus3Or5(int);
int Transfer_GetByte31AA(u8 *);
int Transfer_GetByte31A8(u8 *);
// Wrapper tail-calls 0x0202178c; the comparer treats r2 as read, and retail
// leaves 0 there (the null callback's second word), so pass it explicitly.
void Transfer_Call0202178c(u8 *, int, int);
int Transfer_GetByte31A9(u8 *);
void ClearTransferContextFlags(u8 *);
}

typedef void (*Fn)(u8 *);

#define W(o) (*(s32 *)(self + (o)))
#define B(o) (*(u8 *)(self + (o)))
#define G(o) (*(s32 *)(target_02204fa0 + (o)))
#define D target_021a2b90
#define DW(o) (*(s32 *)(D + (o)))
#define POS(p, o) ((p).x = G(o), (p).y = G((o) + 4) - 0x70)
#define SET(a, b) ((a).x = (b).x, (a).y = (b).y)
#define TEXT(id) GetMessageString(gMessageBank, (id))

extern "C" void ov005_02200870_usa_Function(u8 *self) {
  u8 *net;
  int msg, st, r, go;
  Pair cb, p, q;
  if (MarkTransferPromptRequestAndCheckIdle(self) == 0)
    return;
  net = GetTransferContext_020263b8();
  if (IsTransferWidgetInactive(self) == 0) {
    if (IsTransferWidgetActive(self) != 0 && HasSaveFieldF9C(net) != 0 &&
        UpdateTransferPromptChoice(self, 0, 0) != 0) {
      POS(p, 0xf8);
      W(0x158) = p.x;
      W(0x15c) = p.y;
    }
    return;
  }
  if (DW(4) != 3 && HasSaveFieldF9C(net) == 0) {
    if (IsTransferStateBReady(net) != 0) {
      ShowMenuStatusDetails(self, target_02205090);
      return;
    }
    if (D[0] != 0) {
      OpenMenuActionDialog(self, target_02205088);
      return;
    }
  }
  st = DW(4);
  if (st == 0) {
    u8 buf[0x70];
    InitWideStringNameEntry(buf);
    InitializeUoreSettings(buf);
    TransferInitializeWorkerStorage(net, buf, D + 0x1c, D + 0x8c, 0x32, 0);
    Transfer_Call020219cc(net);
    DW(4) = 3;
    return;
  }
  if (st == 1 || st == 2) {
    Transfer_Call02021a78(net, st == 2);
    DW(4) = 3;
    return;
  }
  msg = 0;
  if (HasSaveFieldF9C(net) != 0) {
    if (GetInnerFieldF9C(net) == 1)
      msg = GetInnerFieldFAC(net) + 0x70051;
    else if (GetInnerFieldF9C(net) == 3)
      msg = 0x7006e;
    switch (Transfer_Call02023c64(net)) {
    case 0:
      ShowTransferMenuPrompt(self, TEXT(msg), self + 0x28610, self + 0x28b4c);
      POS(p, 0xe0);
      ConfigurePromptWindow_02038514(self, p, target_020bfc00);
      break;
    case 1:
      ShowTransferMenuPrompt(self, TEXT(msg), self + 0x28610, self + 0x28b4c);
      POS(p, 0x418);
      POS(q, 0xd0);
      ConfigurePromptActions_02038290(self, 0, p, q, target_020bfc00, target_020bfc00,
                      target_020bfc00, target_020bfc00);
      break;
    case 2:
      if (GetInnerFieldF9C(net) == 1) {
        u8 *dst = IsTransferReceiveModeActive(self) != 0 ? self + 0x263c8 : self + 0x26258;
        ShowTransferMenuPrompt(self, TEXT(msg), dst, self + 0x28b4c);
        ConfigurePromptWindow_020386ec(self,
                        IsTransferReceiveModeActive(self) != 0 ? self + 0x263c8
                                                   : self + 0x26258,
                        target_020bfc00);
        POS(p, 0xb0);
        SetTransferPromptCallback(self, 1, p);
        W(0x2534) = 0;
        PlaySoundEffect(self + 0x4bb80, 0x26);
      } else if (GetInnerFieldF9C(net) == 2) {
        if (FinishTransferAndSave(self, 0) == 2) {
          Transfer_Call02021ae8(net, 3);
          POS(p, 0x3e8);
          SetTransferPromptCallback(self, 1, p);
        }
      }
      break;
    }
    return;
  }
  SET(cb, target_020bfc00);
  W(0x2534) = 0;
  go = 0;
  if (IsTransferStatus3Or5(Transfer_GetWord31B0(net)) != 0) {
    ShowMenuStatusDetails(self, target_020bfc00);
    return;
  }
  if (Transfer_GetByte31AA(net) != 0 && Transfer_GetByte31A8(net) == 0) {
    r = FinishTransferAndSave(self, 0);
    if (r == 0)
      return;
    if (r == 2) {
      if (IsTransferStateBReady(net) != 0) {
        ShowMenuStatusDetails(self, target_02205068);
        return;
      }
      Transfer_Call0202178c(net, 0, 0);
      go = 1;
      SET(cb, *(Pair *)(D + 0x14));
    }
  }
  if (Transfer_GetByte31A9(net) != 0 && Transfer_GetByte31A8(net) == 0) {
    go = 1;
    SET(cb, *(Pair *)(D + 0xc));
  }
  if (go == 0)
    return;
  if (IsTransferStateBReady(net) != 0)
    ClearTransferContextFlags(self);
  SetTransferPromptCallback(self, 0, target_020bfc00);
  B(0x264c) &= ~0x80;
  if (cb.x != 0) {
    u8 *t = self + (cb.y >> 1);
    Fn f;
    if (cb.y & 1)
      f = *(Fn *)(*(u8 **)t + cb.x);
    else
      f = (Fn)cb.x;
    f(t);
  }
}
