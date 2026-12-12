/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForPendingIrqWork main_0209b618_usa_ast
#define OS_GetIrqDisableFlag target_02094bc4
#define OS_GetProcMode target_02094bd0
#define StoreIfNonNullAndReturn target_0209b674
#define InvokePendingCallback target_0209b680
#define CallWithTempHandler target_0209bb44
#define TailCall_02097064 target_02097058
#define WaitForPendingCardOps target_0209b588
#define WaitForPendingInterrupts target_0209b5c8
#define HandleReply target_0209b748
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
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK StoreIfNonNullAndReturn;
extern s32 InvokePendingCallback();
extern s32 target_021d66e8;
extern u16 target_021d66cc;
extern u32 target_020c7fb4[];
s32 OS_GetIrqDisableFlag();
s32 OS_GetProcMode(void);
s32 target_020971b0(s32, s32);
s32 CallWithTempHandler();
void TailCall_02097064(void);
void target_02097164(s32, void *);
void target_0209725c(void);
void WaitForPendingCardOps();
void WaitForPendingInterrupts();
void HandleReply();


void WaitForPendingIrqWork(void)
{
  s32 *new_var;
  new_var = &target_021d66e8;
  if ((*((s32 *) (((u8 *) (&target_021d66cc)) + 0x1C))) == 0)
  {
    return;
  }
  do
  {
    if ((OS_GetIrqDisableFlag() != 0x80) && ((*((u16 *) 0x04000208)) != 0))
    {
      if (OS_GetProcMode() == 0x12)
      {
        goto block_8;
      }
    }
    else
    {
      block_8:
      target_0209725c();

    }
  }
  while ((*new_var) != 0);
}



