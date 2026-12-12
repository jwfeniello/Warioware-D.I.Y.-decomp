/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearWorkerEntryIfFlagged main_020245a0_usa_call_args
#define MemClearWrapper target_02020b8c
#define IsWorkerEntryFlagSet target_02024ba8
#define MemCopyWrapper target_0201856c
#define RequestChannelState target_0201ef74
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

#define LOBYTE(v) (((u8 *)&(v))[0])
#define HIBYTE(v) (((u8 *)&(v))[1])
#define LOWORD(v) (((u16 *)&(v))[0])
#define HIWORD(v) (((u16 *)&(v))[1])
#define LODWORD(v) (((u32 *)&(v))[0])
#define HIDWORD(v) (((u32 *)&(v))[1])
#define SBYTE1(v) (((s8 *)&(v))[1])
#define SBYTE2(v) (((s8 *)&(v))[2])
#define BYTE1(v) (((u8 *)&(v))[1])
#define BYTE2(v) (((u8 *)&(v))[2])
#define BYTE3(v) (((u8 *)&(v))[3])
#define SHIDWORD(v) (((s32 *)&(v))[1])
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
struct Data_RequestChannelState_arg0 {
    u8 padding_0[9160];
    u32 field_23c8;
    u32 field_23cc;
};
struct Data_ClearWorkerEntryIfFlagged_arg2 {
    u8 padding_0[2];
    u8 field_2;
    u8 field_3;
    u8 padding_4[24];
    u32 field_1c;
    u8 padding_20[92];
    u32 field_7c;
    u8 padding_80[4];
    u8 * field_84;
    u32 field_88;
    s32 field_8c;
    u8 padding_90[4024];
    u8 field_1048;
    u8 field_1049;
    u8 padding_104a[2];
    u32 field_104c;
};
struct Data_IsWorkerEntryFlagSet_arg0 {
    u8 padding_0[124];
    u32 field_7c;
    u8 padding_80[12];
    u32 field_8c;
};
extern int IsWorkerEntryFlagSet();
extern int target_02218e64();
extern int target_0224560c();
extern int target_02245634();
extern int target_022457a4();
extern void MemCopyWrapper();
extern void RequestChannelState();
extern void MemClearWrapper(int);

void  ClearWorkerEntryIfFlagged(int a1, int a2, struct Data_ClearWorkerEntryIfFlagged_arg2 *a3)
{
  unsigned int v6; 
  signed int i; 
  unsigned int v8; 
  unsigned int v9; 

  if ( a3 == 0 )
    MemClearWrapper(0x1698U);
  if ( a3->field_1048 != 0 )
  {
    a3->field_1049 = 1;
    a3->field_104c = a1;
    if ( a2 != 0 )
    {
      a3->field_2 = 1;
      a3->field_3 = 1;
    }
    v6 = a3->field_1c;
    if ( a3->field_84 == 0 )
      MemClearWrapper(0x16abU);
    for ( i = 0; i < a3->field_8c; ++i )
    {
      if ( IsWorkerEntryFlagSet((struct Data_IsWorkerEntryFlagSet_arg0 *)a3, i) != 0 )
      {
        v8 = a3->field_88;
        if ( v8 != 0 )
          v9 = v8 + v6 * i;
        else
          v9 = 0;
        a3->field_84[i] = target_02218e64(a3->field_7c + 12 * i, v9);
      }
    }
  }
}
