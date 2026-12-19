/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_AC_GetMemPtr target_0220c9b8_a1
/* NAMES END */
typedef unsigned int u32;

typedef unsigned int uint;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef signed char schar;
typedef int bool;
extern void * DWCi_AC_GetMemPtr(u32);

schar ov030_0220e0bc_usa_ghidra_dwarf_proto_syntax(uchar arg0)

{
  void *pvVar1;
  uint uVar2;
  uchar uVar3;
  
  pvVar1 = DWCi_AC_GetMemPtr(0x10);
  if (*(ushort *)((int)pvVar1 + 0xd16) == 0) {
    return -1;
  }
  uVar2 = 0;
  uVar3 = '\0';
  do {
    if (((uint)*(ushort *)((int)pvVar1 + 0xd16) & 1 << uVar2) != 0) {
      if (uVar3 == arg0) {
        return (schar)uVar2;
      }
      uVar3 = uVar3 + '\x01';
    }
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 0xd);
  return -1;
}

