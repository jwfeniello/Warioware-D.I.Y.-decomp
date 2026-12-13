/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define strncmp target_020ab684
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
typedef int code();
extern s32 * target_02057d10();
extern s32 target_02058728();
extern s32 target_02058930();
extern s32 target_02058968();
extern s32 target_02058b78();
extern s32 strncmp();
extern u32 target_020c440c;

int main_02057f68_usa_ghidra(int arg0,int arg1)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = target_02057d10(arg0);
  if (puVar1 == (undefined *)0x0) {
    return 0;
  }
  if (*(int *)(puVar1 + 0x194) == arg1) {
    return 1;
  }
  if (*(int *)(puVar1 + 400) != 0 && *(int *)(puVar1 + 0x194) != arg1) {
    return 0;
  }
  if ((arg1 == 0) && (iVar2 = strncmp(*(int *)(puVar1 + 0x14),((u32)&target_020c440c),8), iVar2 == 0)) {
    return 0;
  }
  *(int *)(puVar1 + 0x194) = arg1;
  if (arg1 == 0) {
    *(undefined4 *)(puVar1 + 400) = 0;
    return 1;
  }
  *(undefined4 *)(puVar1 + 400) = 0;
  *(code **)(puVar1 + 0x1a0) = target_02058728;
  *(code **)(puVar1 + 0x1a4) = target_02058930;
  *(code **)(puVar1 + 0x1a8) = target_02058968;
  *(code **)(puVar1 + 0x1ac) = target_02058b78;
  *(undefined4 *)(puVar1 + 0x198) = 0;
  *(undefined4 *)(puVar1 + 0x19c) = 0;
  return 1;
}

