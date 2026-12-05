typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

extern "C" int target_02030964(u8 *, int);
extern "C" u16 target_02031200(u8 *, int, int);
extern "C" u16 target_02031188(u8 *, int);
extern "C" u32 target_0203135c(u8 *);
extern "C" void target_0202ea98(u8 *, int, u8);
extern "C" void target_020956d8(const void *, void *, u32, ...);
extern "C" int target_0203187c(u8 *, u8 *, int);
extern "C" void target_02031964(u8 *, u8 *, u8 *, int);
extern "C" void target_0209561c(void *, int, u32);
extern "C" int target_02031458(u8 *, int, int);
extern "C" int target_0202ed94(u8 *, int, int);
extern "C" int target_0202e5f0(u8 *, int, ...);
extern "C" void target_0202e5d4(u8 *, int, int);
extern "C" void target_020955c4(const void *, void *, u32);
extern "C" int target_0202eed8(u8 *, int, int);

extern "C" int main_0202f1a8_usa_Function(u8 *dst, u8 *src, int srcIdx,
                                          int dstIdx, u8 *mask) {
  if (src == 0)
    return 0;
  if (srcIdx < 0 || srcIdx >= 15)
    return 0;
  if (dstIdx < 0 || dstIdx >= 15)
    return 0;
  if (target_02030964(src, srcIdx) == 0)
    return 0;
  if (target_02030964(dst, dstIdx) != 0)
    return 0;
  u16 cnt = 0;
  if (mask != 0) {
    for (int i = 0; i < 4; i++) {
      if (mask[i] != 0)
        cnt = cnt + target_02031200(src, srcIdx, i);
    }
  } else {
    cnt = target_02031188(src, srcIdx);
  }
  if (cnt > target_0203135c(dst))
    return 0;
  u8 *sRec = src + 0xb104 + srcIdx * 0x88;
  target_0202ea98(dst, dstIdx, sRec[0]);
  u8 *dRec = dst + 0xb104 + dstIdx * 0x88;
  target_020956d8(sRec + 2, dRec + 2, 0x13, sRec);
  int found = 0;
  for (int k = 0; k < 15; k++) {
    if (target_0203187c(dst, dRec + 2, dstIdx)) {
      target_02031964(dst, dRec + 2, dRec + 2, 1);
      found = 1;
      break;
    }
  }
  if (found) {
    for (int k = 0; k < 15; k++) {
      if (target_0203187c(dst, dRec + 2, dstIdx))
        target_02031964(dst, dRec + 2, dRec + 2, 1);
    }
  }
  target_0209561c(dst + 0xbb89 + dstIdx * 0x2d0, 0, 0x2d0);
  for (int i = 0; i < 4; i++) {
    if (target_02031458(src, srcIdx, i) == 0)
      continue;
    if (mask != 0 && mask[i] == 0)
      continue;
    if (target_0202ed94(dst, dstIdx, i) == 0)
      continue;
    target_0202e5d4(dRec, i, target_0202e5f0(sRec, i, dst + 0xb104));
    target_020956d8(sRec + 0x1b + i * 0x1c, dRec + 0x1b + i * 0x1c, 0x13);
    u8 *sCh = src + srcIdx * 0x88 + i * 0x1c;
    u8 *dCh = dst + dstIdx * 0x88 + i * 0x1c;
    u32 n = sRec[0] + 1;
    target_020955c4(src + 0x3104 + sCh[0xb11b] * 128,
                    dst + 0x3104 + dCh[0xb11b] * 128, (u16)(n * n) * 128);
    for (int j = 1; j < target_02031458(src, srcIdx, i); j++) {
      if (target_0202eed8(dst, dstIdx, i) == 0)
        return 0;
      u32 m = sRec[0] + 1;
      target_020955c4(src + 0x3104 + (sCh + j)[0xb11b] * 128,
                      dst + 0x3104 + (dCh + j)[0xb11b] * 128,
                      (u16)(m * m) * 128);
    }
  }
  return 1;
}
