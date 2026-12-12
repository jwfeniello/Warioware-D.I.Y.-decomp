/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearWorkerEntryIfFlagged main_020245a0_usa_call_args
#define MemClearWrapper target_02020b8c
#define IsWorkerEntryFlagSet target_02024ba8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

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
