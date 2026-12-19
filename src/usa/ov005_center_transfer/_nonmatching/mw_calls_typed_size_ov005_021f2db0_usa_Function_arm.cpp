/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_HasPendingNetworkFlags target_02026704
#define IsTransferPromptFinished target_02203400
#define Transfer_GetByte31E4 target_020266f4
#define StartTransferPayloadLoadAlt target_02203508
#define StartTransferPayloadLoad target_022034c8
#define GetTransferRecordColumnPtr target_021f096c
#define GetTransferColumn0A24 target_021f0a24
#define GetTransferColumn0AC8 target_021f0ac8
#define GetTransferColumn0B84 target_021f0b84
#define GetTransferColumn0BBC target_021f0bbc
#define LoadTransferColumnTiles target_021f0bf0
#define ValidateAndLoadTransferRecords target_021f01d0
#define IsTransferWidgetInactive target_02202b90
#define Transfer_RequestOperationBEnabled target_020266e4
#define Transfer_GetByte31E7 target_02026714
#define SetTransferFlag314B target_02026724
#define Transfer_SetPendingRequest target_02026738
#define SetTransferRequest16C target_020267b0
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))

extern "C" int GetTransferContext_020263b8(void);
extern "C" int Transfer_HasPendingNetworkFlags(int);
extern "C" int IsTransferPromptFinished(void *);
extern "C" int Transfer_GetByte31E4(int);
extern "C" void StartTransferPayloadLoadAlt(void *, void *, int, int);
extern "C" void StartTransferPayloadLoad(void *, void *, int, int);
extern "C" int GetTransferRecordColumnPtr(void *, int);
extern "C" int GetTransferColumn0A24(void *, int);
extern "C" int GetTransferColumn0AC8(void *, int);
extern "C" int GetTransferColumn0B84(void *, int);
extern "C" int GetTransferColumn0BBC(void *, int);
extern "C" void LoadTransferColumnTiles(void *);
extern "C" void ValidateAndLoadTransferRecords(void *, int, int, u8 *, u8 *, u8 *, int, int,
                                int);
extern "C" int IsTransferWidgetInactive(void *);
extern "C" int Transfer_RequestOperationBEnabled(int, int);
extern "C" int Transfer_GetByte31E7(int);
extern "C" void SetTransferFlag314B(int);
extern "C" void Transfer_SetPendingRequest(int, u8 *, u8 *, u8 *);
extern "C" void SetTransferRequest16C(int, u8 *, u8 *, int);
extern "C" u8 *target_021a2b90;

extern "C" void ov005_021f2db0_usa_Function(u8 *self, int flag) {
  int h = GetTransferContext_020263b8();
  if (Transfer_HasPendingNetworkFlags(h) != 0)
    return;
  if (IsTransferPromptFinished(self) != 0)
    return;
  u8 *S = target_021a2b90 + 0xf64;
  if (S[0xe2c] != 0) {
    if (self[0x2551] == 0)
      return;
    if (Transfer_GetByte31E4(h) == 0)
      S[0xe2f] = 1;
    if (S[0xe2d] == 0) {
      S[0xe2d] = 1;
      I32(S, 0xe40) = 0x14;
    }
    int e2e = S[0xe2e];
    int e2f = S[0xe2f];
    int idx = I32(S, 0xe34);
    if (e2e == 0 && e2f == 0) {
      int mode = I32(S, 0xe30);
      u8 *p = 0;
      int a = 0, b = 0;
      if (mode == 0) {
        u8 *g = target_021a2b90;
        p = S + 0xef4;
        a = I32(g, 0x15c8) * 0x118;
        b = I32(S, 0x718);
      } else if (mode == 1) {
        u8 *g = target_021a2b90;
        p = S + 0x7d1c;
        a = I32(g, 0x1680) * 0x39b;
        b = I32(S, 0x7d0);
      } else if (mode == 2) {
        u8 *g = target_021a2b90;
        p = S + 0xe984 + idx * 0x30f0;
        a = I32(g + idx * 4, 0x1a58) * 0x105;
        b = I32(S + idx * 0xb0, 0xbac);
      }
      if (p != 0) {
        if (a == b)
          StartTransferPayloadLoadAlt(self, p, a, 0);
        else
          StartTransferPayloadLoad(self, p, a, 0);
        S[0xe2e] = 1;
        return;
      }
    }
    int t = I32(S, 0xe3c);
    I32(S, 0xe3c) = I32(S, 0xe3c) + 2;
    int v20 = 0, count = 0, v1c = 0, v18 = 0;
    u8 *v24 = 0, *fp = 0, *r5 = 0, *r6 = 0;
    int r7 = 0, done = 0;
    int mode = I32(S, 0xe30);
    if (mode == 0) {
      u8 *g = target_021a2b90;
      count = I32(g, 0x15c8);
      r5 = S + 0x7c54;
      v24 = S + 0x7cb8;
      fp = g + 0x1e58;
      v20 = GetTransferRecordColumnPtr(self, 0);
      v1c = GetTransferColumn0A24(self, 0);
      v18 = 0;
      r6 = S + 0x668;
      r7 = I32(target_021a2b90, 0x15c8) * 0x118;
    } else if (mode == 1) {
      u8 *g = target_021a2b90;
      count = I32(g, 0x1680);
      r5 = S + 0xe948;
      v24 = S + 0xe966;
      fp = g + 0x8c80;
      v20 = GetTransferColumn0AC8(self, 0);
      v1c = GetTransferColumn0B84(self, 0);
      v18 = GetTransferColumn0BBC(self, 0);
      r7 = I32(target_021a2b90, 0x1680) * 0x39b;
      r6 = S + 0x720;
      if (t == 0)
        LoadTransferColumnTiles(self);
    } else if (mode == 2) {
      u8 *g = target_021a2b90;
      r5 = S + 0x14b64 + idx * 0x30;
      count = I32(g + idx * 4, 0x1a58);
      v24 = S + 0x14bc4 + idx * 0x30;
      fp = g + 0xf8e8 + idx * 0x30f0;
      r7 = I32(g + idx * 4, 0x1a58) * 0x105;
      r6 = S + 0xafc + idx;
    }
    int t2 = t + 2;
    int lim = t2 < count ? t2 : count;
    if (t >= lim) {
      done = 1;
    } else if (t == 0 && !(e2f == 0 && r7 == I32(self, 0x4b1b8))) {
      for (int i = 0; i < count; i++)
        r5[i] = 2;
      done = 1;
    } else {
      ValidateAndLoadTransferRecords(self, t, lim, r5, v24, fp, v20, v1c, v18);
    }
    if (done != 0 && r6 != 0)
      *r6 = 1;
    if (done == 0)
      return;
    S[0xe2c] = 0;
    S[0xe2e] = 0;
    S[0xe2f] = 0;
    self[0x25dc] = 1;
  }
  if (IsTransferWidgetInactive(self) == 0)
    return;
  if (flag != 0)
    return;
  if (Transfer_RequestOperationBEnabled(GetTransferContext_020263b8(), 1) == 0)
    return;
  if (Transfer_GetByte31E7(h) != 0) {
    SetTransferFlag314B(h);
    return;
  }
  if (I32(S, 0xe40) > 0)
    return;
  u8 *dst = self + 0x39fb4;
  u8 *src = 0;
  u32 size = 0;
  int m = I32(S, 0);
  if (m == 0) {
    if (S[0x668] == 0 && I32(S, 0x664) != 0) {
      src = S + 0x66c;
      size = 0x6d60;
    }
  } else if (m == 1) {
    if (S[0x720] == 0 && I32(S, 0x71c) != 0) {
      src = S + 0x724;
      size = 0x6c2a;
    }
  } else if (m == 2) {
    int k = I32(S, 0x30);
    if (S[k + 0xafc] == 0 && I32(S + k * 4, 0xaf4) != 0) {
      src = S + 0xb00 + k * 0xb0;
      size = 0x30f0;
    }
  }
  if (size > 0x111f4)
    size = 0;
  if (src != 0 && size != 0) {
    Transfer_SetPendingRequest(h, src + 0x88, src + 0x93, src + 0x93);
    SetTransferRequest16C(h, src, dst, size);
    S[0xe2c] = 1;
    S[0xe2d] = 0;
    I32(S, 0xe30) = I32(S, 0);
    I32(S, 0xe34) = I32(S, 0x30);
    I32(S, 0xe38) = size;
    I32(S, 0xe3c) = 0;
  }
}
