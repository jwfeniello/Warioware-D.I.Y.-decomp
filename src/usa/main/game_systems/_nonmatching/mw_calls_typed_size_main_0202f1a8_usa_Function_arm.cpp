/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ImportObjectAnimations main_0202f1a8_usa_Function
#define IsObjectSlotUsed target_02030964
#define MI_CpuCopy8 target_020956d8
#define IsMicrogameObjectNameTaken target_0203187c
#define CopyNameWithCyclingSuffix target_02031964
#define GetObjectArtFrameCount target_02031458
#define MIi_CpuCopyFast target_020955c4
#define CountArtBlocks target_02031200
#define CountObjectArtBlocks target_02031188
#define GetFreeObjectTileCount target_0203135c
#define CreateMicrogameObject target_0202ea98
#define MI_CpuFill8 target_0209561c
#define CreateObjectAnimation target_0202ed94
#define GetSavedArtRate target_0202e5f0
#define SetSavedArtRate target_0202e5d4
#define AppendAnimationFrame target_0202eed8
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern "C" int IsObjectSlotUsed(u8 *, int);
extern "C" u16 CountArtBlocks(u8 *, int, int);
extern "C" u16 CountObjectArtBlocks(u8 *, int);
extern "C" u32 GetFreeObjectTileCount(u8 *);
extern "C" void CreateMicrogameObject(u8 *, int, u8);
extern "C" void MI_CpuCopy8(const void *, void *, u32, ...);
extern "C" int IsMicrogameObjectNameTaken(u8 *, u8 *, int);
extern "C" void CopyNameWithCyclingSuffix(u8 *, u8 *, u8 *, int);
extern "C" void MI_CpuFill8(void *, int, u32);
extern "C" int GetObjectArtFrameCount(u8 *, int, int);
extern "C" int CreateObjectAnimation(u8 *, int, int);
extern "C" int GetSavedArtRate(u8 *, int, ...);
extern "C" void SetSavedArtRate(u8 *, int, int);
extern "C" void MIi_CpuCopyFast(const void *, void *, u32);
extern "C" int AppendAnimationFrame(u8 *, int, int);

/* Copies the arts chosen in `mask` from an object of one game to an object of
 * another (the import in the game maker). */
extern "C" int ImportObjectAnimations(u8 *dst, u8 *src, int srcIdx,
                                          int dstIdx, u8 *mask) {
  if (src == 0)
    return 0;
  if (srcIdx < 0 || srcIdx >= 15)
    return 0;
  if (dstIdx < 0 || dstIdx >= 15)
    return 0;
  if (IsObjectSlotUsed(src, srcIdx) == 0)
    return 0;
  if (IsObjectSlotUsed(dst, dstIdx) != 0)
    return 0;
  u16 cnt = 0;
  if (mask != 0) {
    for (int i = 0; i < 4; i++) {
      if (mask[i] != 0)
        cnt = cnt + CountArtBlocks(src, srcIdx, i);
    }
  } else {
    cnt = CountObjectArtBlocks(src, srcIdx);
  }
  if (cnt > GetFreeObjectTileCount(dst))
    return 0;
  u8 *sRec = src + 0xb104 + srcIdx * 0x88;
  CreateMicrogameObject(dst, dstIdx, sRec[0]);
  u8 *dRec = dst + 0xb104 + dstIdx * 0x88;
  MI_CpuCopy8(sRec + 2, dRec + 2, 0x13, sRec);
  int found = 0;
  for (int k = 0; k < 15; k++) {
    if (IsMicrogameObjectNameTaken(dst, dRec + 2, dstIdx)) {
      CopyNameWithCyclingSuffix(dst, dRec + 2, dRec + 2, 1);
      found = 1;
      break;
    }
  }
  if (found) {
    for (int k = 0; k < 15; k++) {
      if (IsMicrogameObjectNameTaken(dst, dRec + 2, dstIdx))
        CopyNameWithCyclingSuffix(dst, dRec + 2, dRec + 2, 1);
    }
  }
  MI_CpuFill8(dst + 0xbb89 + dstIdx * 0x2d0, 0, 0x2d0);
  for (int i = 0; i < 4; i++) {
    if (GetObjectArtFrameCount(src, srcIdx, i) == 0)
      continue;
    if (mask != 0 && mask[i] == 0)
      continue;
    if (CreateObjectAnimation(dst, dstIdx, i) == 0)
      continue;
    SetSavedArtRate(dRec, i, GetSavedArtRate(sRec, i, dst + 0xb104));
    MI_CpuCopy8(sRec + 0x1b + i * 0x1c, dRec + 0x1b + i * 0x1c, 0x13);
    u8 *sCh = src + srcIdx * 0x88 + i * 0x1c;
    u8 *dCh = dst + dstIdx * 0x88 + i * 0x1c;
    u32 n = sRec[0] + 1;
    MIi_CpuCopyFast(src + 0x3104 + sCh[0xb11b] * 128,
                    dst + 0x3104 + dCh[0xb11b] * 128, (u16)(n * n) * 128);
    for (int j = 1; j < GetObjectArtFrameCount(src, srcIdx, i); j++) {
      if (AppendAnimationFrame(dst, dstIdx, i) == 0)
        return 0;
      u32 m = sRec[0] + 1;
      MIi_CpuCopyFast(src + 0x3104 + (sCh + j)[0xb11b] * 128,
                      dst + 0x3104 + (dCh + j)[0xb11b] * 128,
                      (u16)(m * m) * 128);
    }
  }
  return 1;
}
