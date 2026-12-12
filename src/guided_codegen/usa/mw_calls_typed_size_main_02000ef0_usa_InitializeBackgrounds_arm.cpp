/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeBackgrounds main_02000ef0_usa_InitializeBackgrounds
#define GX_SetGraphicsMode target_0208fdc8
#define SetSubBgMode target_0208fe30
#define G2x_SetBGyAffine_ target_02091324
#define MI_StopDma target_0209528c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
extern "C" {
void GX_SetGraphicsMode(int, int, int), SetSubBgMode(int),
    G2x_SetBGyAffine_(unsigned, int *, int, int, int, int), MI_StopDma(int);
}
struct Priority {
  unsigned short priority : 2;
  unsigned short unused : 14;
};

extern "C" void InitializeBackgrounds() {
  GX_SetGraphicsMode(1, 0, 0);
  SetSubBgMode(0);
  (*(volatile u16 *)0x4000008u) = ((*(volatile u16 *)0x4000008u) & 67) | 4;
  (*(volatile u16 *)0x400000au) = ((*(volatile u16 *)0x400000au) & 67) | 516;
  (*(volatile u16 *)0x400000cu) = ((*(volatile u16 *)0x400000cu) & 67) | 1028;
  (*(volatile u16 *)0x400000eu) = ((*(volatile u16 *)0x400000eu) & 67) | 1556;
  (*(volatile u16 *)0x4001008u) = ((*(volatile u16 *)0x4001008u) & 67) | 4;
  (*(volatile u16 *)0x400100au) = ((*(volatile u16 *)0x400100au) & 67) | 516;
  (*(volatile u16 *)0x400100cu) = ((*(volatile u16 *)0x400100cu) & 67) | 1028;
  (*(volatile u16 *)0x400100eu) = ((*(volatile u16 *)0x400100eu) & 67) | 1556;
  (*(volatile u16 *)0x4000008u) = ((*(volatile u16 *)0x4000008u) & ~3) | 0;
  (*(volatile u16 *)0x400000au) = ((*(volatile u16 *)0x400000au) & ~3) | 1;
  (*(volatile u16 *)0x400000cu) = ((*(volatile u16 *)0x400000cu) & ~3) | 2;
  (*(volatile u16 *)0x400000eu) = ((*(volatile u16 *)0x400000eu) & ~3) | 3;
  (*(volatile u16 *)0x4001008u) = ((*(volatile u16 *)0x4001008u) & ~3) | 0;
  ((volatile Priority *)0x400100au)->priority = 1;
  (*(volatile u16 *)0x400100cu) = ((*(volatile u16 *)0x400100cu) & ~3) | 2;
  (*(volatile u16 *)0x400100eu) = ((*(volatile u16 *)0x400100eu) & ~3) | 3;
  (*(volatile u32 *)0x4000010u) = 0;
  (*(volatile u32 *)0x4000014u) = 0;
  (*(volatile u32 *)0x4000018u) = 0;
  (*(volatile u32 *)0x400001cu) = 0;
  (*(volatile u32 *)0x4001010u) = 0;
  (*(volatile u32 *)0x4001014u) = 0;
  (*(volatile u32 *)0x4001018u) = 0;
  (*(volatile u32 *)0x400101cu) = 0;
  GX_SetGraphicsMode(1, 3, 0);
  SetSubBgMode(3);
  (*(volatile u16 *)0x400000eu) = ((*(volatile u16 *)0x400000eu) & 67) | 0x4614;
  (*(volatile u16 *)0x400100eu) = ((*(volatile u16 *)0x400100eu) & 67) | 0x4614;
  (*(volatile u32 *)0x4000000u) &= ~0xe000;
  (*(volatile u32 *)0x4001000u) &= ~0xe000;
  (*(volatile u16 *)0x4000050u) = 0;
  (*(volatile u16 *)0x4001050u) = 0;
  int matrix[4];
  matrix[3] = matrix[0] = 4096;
  matrix[2] = matrix[1] = 0;
  G2x_SetBGyAffine_(0x4000030, matrix, 256, 192, 0, 0);
  MI_StopDma(0);
}
