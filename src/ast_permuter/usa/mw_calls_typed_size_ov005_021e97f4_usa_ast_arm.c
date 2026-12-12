/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckTransferPromptIdleRequest ov005_021e97f4_usa_ast
#define SetTransferPromptCallback target_021fc004_a2268080218
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define IsTransferIdleFlagSet target_022028b8
#define StartTransferPromptWithSound target_021fb6cc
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
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02204fa0;
s32 MarkTransferPromptRequestAndCheckIdle(void);
s32 IsTransferIdleFlagSet(void *);
void StartTransferPromptWithSound(void *);
void target_021fc004(void *, s32, s32, s32);


void CheckTransferPromptIdleRequest(void *arg0)
{
  extern void SetTransferPromptCallback(void *, s32, Copy2);
  Copy2 local_0_2;
  if ((MarkTransferPromptRequestAndCheckIdle() != 0) && (IsTransferIdleFlagSet(arg0) != 0))
  {
    SetTransferPromptCallback(arg0, 0, *((const Copy2 *) (((u8 *) (&target_020bfc00)) + 0x0)));
    *((s32 *) (&local_0_2.word[0])) = *((s32 *) (((u8 *) (&target_02204fa0)) + 0x540));
    *((s32 *) (&local_0_2.word[1])) = (*((s32 *) (((u8 *) (&target_02204fa0)) + 0x544))) - 0x70;
    SetTransferPromptCallback(arg0, 1, local_0_2);
    *((u8 *) (((u8 *) arg0) + 0x264C)) = (u8) ((*((u8 *) (((u8 *) arg0) + 0x264C))) | 0x80);
  }
}



