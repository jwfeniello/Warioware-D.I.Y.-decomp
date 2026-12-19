/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_FOCUSlDisp4 ov030_0222a164_usa_calls
#define DWCi_CELLlSetPosition target_02242540_a4
#define DWCi_CEINlSetExCell target_022427d8_a3
#define DWCi_FOCUSlDelete target_0222a254_a0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;

extern u8 target_022556b0[];
extern void * DWCi_CEINlSetExCell(s32, s32, s32);
extern void DWCi_FOCUSlDelete(void);
extern void DWCi_CELLlSetPosition(void *, s32, s32, s32);
extern void target_02242630_a3(void *, s32, s32);

void DWCi_FOCUSlDisp4(int arg0,int arg1,int arg2,int arg3)

{
  int iVar1;
  int arg1_00;
  int iVar2;
  
  arg1_00 = 6;
  DWCi_FOCUSlDelete();
  iVar2 = 0;
  do {
    iVar1 = DWCi_CEINlSetExCell(0, arg1_00, 1);
    (*(u32 * *)target_022556b0)[iVar2] = iVar1;
    target_02242630_a3((undefined *)(*(u32 * *)target_022556b0)[iVar2], -1, 1);
    iVar2 = iVar2 + 1;
    arg1_00 = arg1_00 + 1;
  } while (iVar2 < 4);
  DWCi_CELLlSetPosition((void *)*(*(u32 * *)target_022556b0), -1, (u32)arg0, (u32)arg2);
  DWCi_CELLlSetPosition((void *)(*(u32 * *)target_022556b0)[1], -1, (u32)arg1, (u32)arg2);
  DWCi_CELLlSetPosition((void *)(*(u32 * *)target_022556b0)[2], -1, (u32)arg0, (u32)arg3);
  DWCi_CELLlSetPosition((void *)(*(u32 * *)target_022556b0)[3], -1, (u32)arg1, (u32)arg3);
  return;
}

