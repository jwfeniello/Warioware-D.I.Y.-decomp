/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearSaveRecordIfEnabled main_0202878c_usa_ast
#define CallIfEnabled target_020075e0_a2
#define MemClear target_020b68d0_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;

typedef unsigned int uint;
typedef signed char schar;
typedef int bool;

struct Data_CallIfEnabled_arg0 {
    u8 padding_0[4304];
    u8 field_10d0;
};
struct Data_CallIfEnabled_arg1 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
};
struct Data_ClearSaveRecordIfEnabled_arg1 {
    u8 padding_0[165];
    u8 field_a5;
    u8 field_a6;
    u8 padding_a7[57];
    u16 field_e0;
    u8 padding_e2[2];
    u32 field_e4;
};
struct Data_ClearSaveRecordIfEnabled_arg0 {
    u8 padding_0[80];
    u32 field_50;
    u16 field_54;
};
extern u8 target_0219f920[];
extern void CallIfEnabled(struct Data_CallIfEnabled_arg0 *, struct Data_CallIfEnabled_arg1 *);
extern void MemClear(s8 *, s32);

int ClearSaveRecordIfEnabled(struct Data_ClearSaveRecordIfEnabled_arg0 *arg0, struct Data_ClearSaveRecordIfEnabled_arg1 *arg1, int arg2)
{
  struct Data_ClearSaveRecordIfEnabled_arg0 *pDVar1;
  int iVar2;
  struct Data_CallIfEnabled_arg1 DStack_20;
  pDVar1 = arg0;
  if (arg2 != 0)
  {
    ;
  }
  if ((arg2 != 0) && (((struct Data_ClearSaveRecordIfEnabled_arg0 *) ((uint) arg1->field_a5)) != ((struct Data_ClearSaveRecordIfEnabled_arg0 *) 0x0)))
  {
    iVar2 = 0;
  }
  else
    if (!(arg0->field_54 == arg1->field_e0))
  {
    iVar2 = 0;
  }
  else
    if (!(arg0->field_50 == arg1->field_e4))
  {
    iVar2 = 0;
  }
  else
    if (arg1->field_a6 == '\b')
  {
    iVar2 = 0;
  }
  else
  {
    MemClear((schar *) (&DStack_20), 0x10);
    CallIfEnabled((struct Data_CallIfEnabled_arg0 *) ((u32) target_0219f920), &DStack_20);
    for (iVar2 = 0; iVar2 < 4; iVar2 = iVar2 + 1)
    {
      if ((&DStack_20.field_0)[iVar2] != (*((uint *) ((arg1[1].padding_0 + (iVar2 * 4)) + 8))))
      {
        return 0;
      }
    }

    for (iVar2 = 0; iVar2 < 6; iVar2 = iVar2 + 1)
    {
      if (arg0->padding_0[iVar2 + 0x56] != arg1->padding_a7[iVar2 + 0x33])
      {
        return 0;
      }
    }

    iVar2 = 1;
  }
  return iVar2;
}

