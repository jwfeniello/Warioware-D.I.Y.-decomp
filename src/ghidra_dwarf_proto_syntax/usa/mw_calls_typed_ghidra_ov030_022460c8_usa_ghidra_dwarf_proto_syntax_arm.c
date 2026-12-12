

typedef signed char schar;
typedef int bool;

schar ov030_022460c8_usa_ghidra_dwarf_proto_syntax(int *arg0,int **arg1,int *arg2)

{
  int iVar1;
  
  if (*arg1 == (int *)0x0) {
    iVar1 = *arg2;
    if (iVar1 < 0x400) {
      *arg2 = iVar1 + 1;
      return *(schar *)((int)arg0 + iVar1 + 0x20);
    }
    *arg2 = 0;
    *arg1 = (int *)arg0[7];
  }
  else if (*arg2 == 0x200) {
    *arg2 = 0;
    *arg1 = (int *)**arg1;
  }
  iVar1 = *arg2;
  *arg2 = iVar1 + 1;
  return *(schar *)((int)*arg1 + iVar1 + 4);
}

