/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RecoveredRoutine_02229bf0 ov030_02229bf0_usa_RecoveredRoutine
#define DWCi_CELLlGetObj target_02242408_a2
#define button_disp target_02229838_a1
#define DWCi_CEINlSet target_02242718_a3
#define DWCi_TSKlDelete target_02244c28_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned short ushort;
typedef int bool;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
struct Data_func_ov030_02242408_arg0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov030_02242630_arg0 {
    u8 padding_0[8];
    u32 field_8;
    u8 field_c;
};
extern s32 DWCi_CELLlGetObj(struct Data_func_ov030_02242408_arg0 *, s32);
extern u8 target_0224e570[];
extern u8 target_0224e58c[];
extern u8 target_02255668[];
extern void button_disp(s32);
extern void target_02242630_a3(struct Data_func_ov030_02242630_arg0 *, s32, s32);
extern void DWCi_CEINlSet(s32, s32, void *);
extern void DWCi_TSKlDelete(s32, void *);

void RecoveredRoutine_02229bf0(int arg0)

{
  byte bVar1;
  byte bVar2;
  void *arg2;
  int iVar3;
  
  *(short *)((*(s32 *)target_02255668) + 0x14) = *(u16 *)((*(s32 *)target_02255668) + 0x14) + 1;
  if (*(ushort *)((*(s32 *)target_02255668) + 0x14) < 0x10) {
    return;
  }
  bVar1 = (&(*(u8 *)target_0224e58c))[*(byte *)((*(s32 *)target_02255668) + 0x17)];
  iVar3 = 0;
  if (bVar1 != 0) {
    do {
      bVar2 = (&(*(u8 *)target_0224e570))[iVar3 + (uint)*(byte *)((*(s32 *)target_02255668) + 0x17) * 2];
      u32 call_value_19_1 = (u32)((uint)bVar2);
      arg2 = (void *)DWCi_CELLlGetObj(*(struct Data_func_ov030_02242408_arg0 **)
                                          ((*(s32 *)target_02255668) + iVar3 * 4),0);
      DWCi_CEINlSet(0, call_value_19_1, arg2);
      target_02242630_a3(*(struct Data_func_ov030_02242630_arg0 **)((*(s32 *)target_02255668) + iVar3 * 4),-1,1);
      iVar3 = iVar3 + 1;
    } while (iVar3 < (int)(uint)bVar1);
  }
  button_disp(0xa8);
  *(undefined2 *)((*(s32 *)target_02255668) + 0x14) = 0;
  *(undefined1 *)((*(s32 *)target_02255668) + 0x16) = 0xff;
  if (*(int *)((*(s32 *)target_02255668) + 0x10) == 0) {
    return;
  }
  *(undefined4 *)((*(s32 *)target_02255668) + 0x10) = 0;
  DWCi_TSKlDelete(0,(void *)arg0);
  return;
}
