/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RecoveredRoutine_02080ac0 main_02080ac0_usa_RecoveredRoutine
#define MemCopyAsm target_020956d8
#define memcmp target_020a8d1c
#define StoreArrayWord target_02089708
#define OperatorDelete_02092d24 target_02092d24
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define LockCardBusWithCallback target_02092b04
#define DC_FlushRange target_02093e28
#define MemFill32_0209561c target_0209561c
/* NAMES END */

typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
inline static u32 ROTATE_RIGHT(u32 value, unsigned shift)
{
  return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}

inline static s32 MULT_HI(s32 a, s32 b)
{
  return (s32) (((u64) (((s64) a) * b)) >> 32);
}

inline static u32 MULTU_HI(u32 a, u32 b)
{
  return (u32) ((((u64) a) * b) >> 32);
}

extern int target_0207b474();
extern int target_0207c324();
extern int target_0207cd80();
extern int target_0207d108();
extern int target_0207d200();
extern int target_0207d518();
extern int target_0207d5e4();
extern int target_0207f958();
extern int target_0207f9f4();
extern int target_0208080c();
extern int target_02083ca4();
extern int StoreArrayWord();
extern int target_02092ce4();
extern int OperatorDelete_02092d24();
extern int DisableIrq();
extern int SetIrqDisableBit();
extern int memcmp();
extern short *target_0207ef3c();
extern signed char *target_0207edb0();
extern unsigned int target_0207e858();
extern void target_0207d030();
extern void target_0207fdb0();
extern void target_02083f84();
extern void target_02091a34();
extern void target_02091a8c();
extern void target_020922cc();
extern void target_02092328();
extern void target_02092468();
extern void LockCardBusWithCallback();
extern void target_02093548();
extern void DC_FlushRange();
extern void MemFill32_0209561c();
extern void MemCopyAsm();
void RecoveredRoutine_02080ac0(void *a1, void *a2)
{
  int v4;
  char v7;
  int v5;
  char *v6;
  MemCopyAsm(((char *) a2) + 2, ((unsigned int) a1) + 84, 0x20u);
  v4 = *(((unsigned char *) a1) + 48);
  v5 = (((((((*(((unsigned char *) a2) + 34)) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu;
  v6 = ((char *) a2) + 35;
  if ((((*(((u8 *) a1) + 48)) != 0) && (v5 == 32)) && (memcmp(((char *) a1) + 116, v6, 0x20u) == 0))
  {
    *(((u8 *) a1) + 49) = 1;
  }
  else
  {
    if (v4 != 0)
    {
      target_0207fdb0(a1);
    }
    if (v5 != 0)
    {
      MemCopyAsm(v6, ((unsigned int) a1) + 116, 0x20u);
      v7 = 1;
    }
    else
    {
      v7 = 0;
    }
    *(((u8 *) a1) + 48) = v7;
    *(((u8 *) a1) + 49) = 0;
  }
  *(((u16 *) a1) + 25) = (((unsigned char) v6[v5]) << 8) + ((unsigned char) (*((v6 + v5) + 1)));
  *(((u8 *) a1) + 1109) = 2;
}
