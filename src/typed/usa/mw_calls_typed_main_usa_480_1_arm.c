/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitWideStringNameEntry main_02020b98_usa_typed
#define CopyWideStringName25 target_02020c24
#define MemClear target_020b68d0
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern void CopyWideStringName25();
extern void MemClear();

void * InitWideStringNameEntry(void *a1)
{
  *(u32 *)a1 = 0;
  *((u32 *)a1 + 1) = 0;
  *((u32 *)a1 + 2) = 16;
  *((u32 *)a1 + 3) = 1;
  *((u32 *)a1 + 4) = 0;
  *((u32 *)a1 + 5) = 0;
  *((u32 *)a1 + 6) = 0;
  *((u32 *)a1 + 7) = 0;
  *((u32 *)a1 + 8) = ((void *)0x20C0B4Cu);
  *((u32 *)a1 + 9) = ((void *)0x20C0B4Cu);
  MemClear((char *)a1 + 40, 52);
  *((u16 *)a1 + 46) = 3;
  *((u16 *)a1 + 47) = 20;
  *((u32 *)a1 + 24) = 0;
  *((u32 *)a1 + 25) = 0;
  *((u32 *)a1 + 26) = 0;
  *((u8 *)a1 + 108) = 0;
  CopyWideStringName25(a1, ((void *)0x20C0B50u));
  return a1;
}

