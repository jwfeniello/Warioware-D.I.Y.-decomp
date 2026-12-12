/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyLinkPoolElement main_0201aa3c_usa_typed_bounded
#define GetPoolElement target_0201aa14
#define MemCopyWrapper target_0201856c
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern int GetPoolElement();
extern void MemCopyWrapper();
extern void MemCopyAsm();

int  CopyLinkPoolElement(void *a1, char a2, int a3, unsigned int a4)
{
  int v9; 
  unsigned int v10; 
  int v11; 

  if ( *((u32 *)a1 + 3) == 0 )
    return 0;
  v9 = *((u32 *)a1 + 8);
  if ( v9 == *((u32 *)a1 + 9) )
    return 0;
  v10 = GetPoolElement(a1, *((u32 *)a1 + 8));
  if ( a4 > *((u32 *)a1 + 7) )
    MemCopyWrapper(2228);
  MemCopyAsm((void *)a3, v10, a4);
  *(u8 *)(*((u32 *)a1 + 4) + v9) = a2;
  *(u32 *)(*((u32 *)a1 + 5) + 4 * v9) = a4;
  if ( *((u32 *)a1 + 9) >= *((u32 *)a1 + 6) )
    *((u32 *)a1 + 9) = v9;
  v11 = *((u32 *)a1 + 8) + 1;
  *((u32 *)a1 + 8) = v11;
  if ( v11 == *((u32 *)a1 + 6) )
    *((u32 *)a1 + 8) = 0;
  return 1;
}

