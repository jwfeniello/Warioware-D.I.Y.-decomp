/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeBackgrounds main_02000ef0_usa_InitializeBackgrounds
#define GX_SetGraphicsMode target_0208fdc8
#define GXS_SetGraphicsMode target_0208fe30
#define G2x_SetBGyAffine_ target_02091324
#define MI_StopDma target_0209528c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
extern "C" {
void GX_SetGraphicsMode(int, int, int), GXS_SetGraphicsMode(int),
    G2x_SetBGyAffine_(unsigned, int *, int, int, int, int), MI_StopDma(int);
}

/* Display registers of the main engine; the sub engine's are 0x1000 higher. */
#define REG_DISPCNT(engine) (*(volatile u32 *)(0x04000000u + (engine)))
#define REG_BGCNT(engine, bg) (*(volatile u16 *)(0x04000008u + (engine) + 2 * (bg)))
#define REG_BGOFS(engine, bg) (*(volatile u32 *)(0x04000010u + (engine) + 4 * (bg)))
#define REG_BLDCNT(engine) (*(volatile u16 *)(0x04000050u + (engine)))
#define MAIN 0
#define SUB 0x1000
#define REG_BG2PA 0x04000030u      /* the main BG2 affine registers */
#define BGCNT_KEEP 0x43            /* keep the priority and mosaic bits */
#define BGCNT_PRIORITY 3
#define DISPCNT_WINDOWS 0xE000     /* window 0, window 1 and OBJ window enables */
#define FX_ONE 4096

/* A BGnCNT priority field, for the one write that the retail code makes as
 * a bitfield store (sub BG1). */
struct Priority {
  unsigned short priority : 2;
  unsigned short unused : 14;
};

/* Sets both display engines to a known state at boot: BG mode 0 then 3,
 * BG0-BG3 control (character base 1 for all, screen bases 0, 2, 4, 6,
 * priorities 0-3), all scroll offsets 0, windows and blending off, an
 * identity affine matrix for main BG2, and DMA channel 0 stopped. */
extern "C" void InitializeBackgrounds() {
  GX_SetGraphicsMode(1, 0, 0);
  GXS_SetGraphicsMode(0);
  REG_BGCNT(MAIN, 0) = (REG_BGCNT(MAIN, 0) & BGCNT_KEEP) | 4;
  REG_BGCNT(MAIN, 1) = (REG_BGCNT(MAIN, 1) & BGCNT_KEEP) | 516;
  REG_BGCNT(MAIN, 2) = (REG_BGCNT(MAIN, 2) & BGCNT_KEEP) | 1028;
  REG_BGCNT(MAIN, 3) = (REG_BGCNT(MAIN, 3) & BGCNT_KEEP) | 1556;
  REG_BGCNT(SUB, 0) = (REG_BGCNT(SUB, 0) & BGCNT_KEEP) | 4;
  REG_BGCNT(SUB, 1) = (REG_BGCNT(SUB, 1) & BGCNT_KEEP) | 516;
  REG_BGCNT(SUB, 2) = (REG_BGCNT(SUB, 2) & BGCNT_KEEP) | 1028;
  REG_BGCNT(SUB, 3) = (REG_BGCNT(SUB, 3) & BGCNT_KEEP) | 1556;
  REG_BGCNT(MAIN, 0) = (REG_BGCNT(MAIN, 0) & ~BGCNT_PRIORITY) | 0;
  REG_BGCNT(MAIN, 1) = (REG_BGCNT(MAIN, 1) & ~BGCNT_PRIORITY) | 1;
  REG_BGCNT(MAIN, 2) = (REG_BGCNT(MAIN, 2) & ~BGCNT_PRIORITY) | 2;
  REG_BGCNT(MAIN, 3) = (REG_BGCNT(MAIN, 3) & ~BGCNT_PRIORITY) | 3;
  REG_BGCNT(SUB, 0) = (REG_BGCNT(SUB, 0) & ~BGCNT_PRIORITY) | 0;
  ((volatile Priority *)&REG_BGCNT(SUB, 1))->priority = 1;
  REG_BGCNT(SUB, 2) = (REG_BGCNT(SUB, 2) & ~BGCNT_PRIORITY) | 2;
  REG_BGCNT(SUB, 3) = (REG_BGCNT(SUB, 3) & ~BGCNT_PRIORITY) | 3;
  REG_BGOFS(MAIN, 0) = 0;
  REG_BGOFS(MAIN, 1) = 0;
  REG_BGOFS(MAIN, 2) = 0;
  REG_BGOFS(MAIN, 3) = 0;
  REG_BGOFS(SUB, 0) = 0;
  REG_BGOFS(SUB, 1) = 0;
  REG_BGOFS(SUB, 2) = 0;
  REG_BGOFS(SUB, 3) = 0;
  GX_SetGraphicsMode(1, 3, 0);
  GXS_SetGraphicsMode(3);
  /* BG3 as probably a 256x256 bitmap layer in BG mode 3 */
  REG_BGCNT(MAIN, 3) = (REG_BGCNT(MAIN, 3) & BGCNT_KEEP) | 0x4614;
  REG_BGCNT(SUB, 3) = (REG_BGCNT(SUB, 3) & BGCNT_KEEP) | 0x4614;
  REG_DISPCNT(MAIN) &= ~DISPCNT_WINDOWS;
  REG_DISPCNT(SUB) &= ~DISPCNT_WINDOWS;
  REG_BLDCNT(MAIN) = 0;
  REG_BLDCNT(SUB) = 0;
  int matrix[4];
  matrix[3] = matrix[0] = FX_ONE;
  matrix[2] = matrix[1] = 0;
  G2x_SetBGyAffine_(REG_BG2PA, matrix, 256, 192, 0, 0);
  MI_StopDma(0);
}
