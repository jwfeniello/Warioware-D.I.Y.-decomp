/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsObjectSlotUsed target_02030964
#define MemCopyAsm target_020956d8
#define IsMicrogameObjectNameTaken target_0203187c
#define CopyNameWithCyclingSuffix target_02031964
#define GetObjectAnimationByte16 target_02031458
#define MemCopy32 target_020955c4
#define GetObjectAnimationCapacity target_02031200
#define GetObjectTotalCapacity target_02031188
#define GetFreeObjectTileCount target_0203135c
#define CreateMicrogameObject target_0202ea98
#define MemFill32_0209561c target_0209561c
#define CreateObjectAnimation target_0202ed94
#define GetAnimationSlotByte15 target_0202e5f0
#define SetAnimationSlotByte target_0202e5d4
#define AppendAnimationFrame target_0202eed8
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

extern "C" int IsObjectSlotUsed(u8 *, int);
extern "C" u16 GetObjectAnimationCapacity(u8 *, int, int);
extern "C" u16 GetObjectTotalCapacity(u8 *, int);
extern "C" u32 GetFreeObjectTileCount(u8 *);
extern "C" void CreateMicrogameObject(u8 *, int, u8);
extern "C" void MemCopyAsm(const void *, void *, u32, ...);
extern "C" int IsMicrogameObjectNameTaken(u8 *, u8 *, int);
extern "C" void CopyNameWithCyclingSuffix(u8 *, u8 *, u8 *, int);
extern "C" void MemFill32_0209561c(void *, int, u32);
extern "C" int GetObjectAnimationByte16(u8 *, int, int);
extern "C" int CreateObjectAnimation(u8 *, int, int);
extern "C" int GetAnimationSlotByte15(u8 *, int, ...);
extern "C" void SetAnimationSlotByte(u8 *, int, int);
extern "C" void MemCopy32(const void *, void *, u32);
extern "C" int AppendAnimationFrame(u8 *, int, int);

extern "C" int main_0202f1a8_usa_Function(u8 *dst, u8 *src, int srcIdx,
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
        cnt = cnt + GetObjectAnimationCapacity(src, srcIdx, i);
    }
  } else {
    cnt = GetObjectTotalCapacity(src, srcIdx);
  }
  if (cnt > GetFreeObjectTileCount(dst))
    return 0;
  u8 *sRec = src + 0xb104 + srcIdx * 0x88;
  CreateMicrogameObject(dst, dstIdx, sRec[0]);
  u8 *dRec = dst + 0xb104 + dstIdx * 0x88;
  MemCopyAsm(sRec + 2, dRec + 2, 0x13, sRec);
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
  MemFill32_0209561c(dst + 0xbb89 + dstIdx * 0x2d0, 0, 0x2d0);
  for (int i = 0; i < 4; i++) {
    if (GetObjectAnimationByte16(src, srcIdx, i) == 0)
      continue;
    if (mask != 0 && mask[i] == 0)
      continue;
    if (CreateObjectAnimation(dst, dstIdx, i) == 0)
      continue;
    SetAnimationSlotByte(dRec, i, GetAnimationSlotByte15(sRec, i, dst + 0xb104));
    MemCopyAsm(sRec + 0x1b + i * 0x1c, dRec + 0x1b + i * 0x1c, 0x13);
    u8 *sCh = src + srcIdx * 0x88 + i * 0x1c;
    u8 *dCh = dst + dstIdx * 0x88 + i * 0x1c;
    u32 n = sRec[0] + 1;
    MemCopy32(src + 0x3104 + sCh[0xb11b] * 128,
                    dst + 0x3104 + dCh[0xb11b] * 128, (u16)(n * n) * 128);
    for (int j = 1; j < GetObjectAnimationByte16(src, srcIdx, i); j++) {
      if (AppendAnimationFrame(dst, dstIdx, i) == 0)
        return 0;
      u32 m = sRec[0] + 1;
      MemCopy32(src + 0x3104 + (sCh + j)[0xb11b] * 128,
                      dst + 0x3104 + (dCh + j)[0xb11b] * 128,
                      (u16)(m * m) * 128);
    }
  }
  return 1;
}
