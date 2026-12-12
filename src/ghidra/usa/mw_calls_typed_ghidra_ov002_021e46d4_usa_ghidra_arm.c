/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplySelectedMenuBadge ov002_021e46d4_usa_ghidra
#define GetMenuBadgeIndex target_021ec6dc
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef unsigned char byte;
typedef int bool;
typedef unsigned char undefined;
extern s32 GetMenuBadgeIndex();
extern u8 target_021a2cc4[];
extern u8 target_021a5a97[];
extern void SetEntryAnimation();

void ApplySelectedMenuBadge(undefined *arg0)

{
  byte bVar1;
  int iVar2;
  
  iVar2 = GetMenuBadgeIndex((int)arg0,(*(s32 *)target_021a2cc4));
  bVar1 = arg0[0xfe08];
  SetEntryAnimation(arg0 + 0x176b8,0,(uint)bVar1);
  *(byte *)(iVar2 + ((u32)target_021a5a97)) = bVar1;
  return;
}

