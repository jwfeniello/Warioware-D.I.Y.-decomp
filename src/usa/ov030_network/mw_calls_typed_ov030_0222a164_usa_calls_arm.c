/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;

extern u8 target_022556b0[];
extern void * target_022427d8_a3(s32, s32, s32);
extern void target_0222a254_a0(void);
extern void target_02242540_a4(void *, s32, s32, s32);
extern void target_02242630_a3(void *, s32, s32);

void ov030_0222a164_usa_calls(int arg0,int arg1,int arg2,int arg3)

{
  int iVar1;
  int arg1_00;
  int iVar2;
  
  arg1_00 = 6;
  target_0222a254_a0();
  iVar2 = 0;
  do {
    iVar1 = target_022427d8_a3(0, arg1_00, 1);
    (*(u32 * *)target_022556b0)[iVar2] = iVar1;
    target_02242630_a3((undefined *)(*(u32 * *)target_022556b0)[iVar2], -1, 1);
    iVar2 = iVar2 + 1;
    arg1_00 = arg1_00 + 1;
  } while (iVar2 < 4);
  target_02242540_a4((void *)*(*(u32 * *)target_022556b0), -1, (u32)arg0, (u32)arg2);
  target_02242540_a4((void *)(*(u32 * *)target_022556b0)[1], -1, (u32)arg1, (u32)arg2);
  target_02242540_a4((void *)(*(u32 * *)target_022556b0)[2], -1, (u32)arg0, (u32)arg3);
  target_02242540_a4((void *)(*(u32 * *)target_022556b0)[3], -1, (u32)arg1, (u32)arg3);
  return;
}

