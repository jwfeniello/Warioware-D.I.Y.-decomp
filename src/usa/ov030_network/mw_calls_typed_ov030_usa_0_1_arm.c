/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned int u32;

extern int target_0220eba8();
extern int target_0220ebfc();
extern unsigned char target_0220cb6c();
extern void MemCopyAsm();

void  ov030_0220eae8_usa_typed(void *a1, void *a2, void *a3, int a4)
{
  unsigned int v7; 
  unsigned char *v8; 

  MemCopyAsm((int)((void *)0x224BC74u), (unsigned int)a3, 0x58u, a4);
  *((u32 *)a3 + 1) = *(u32 *)a1;
  *((u32 *)a3 + 2) = *((u32 *)a1 + 1);
  v7 = *((unsigned char *)a2 + 3341);
  if ( v7 < 6 )
  {
    v8 = (unsigned char *)a2 + 256 * target_0220cb6c(v7);
    if ( v8[192] != 0 )
    {
      *((u32 *)a3 + 3) = 0;
      *((u32 *)a3 + 4) = target_0220eba8(v8 + 192);
      *((u32 *)a3 + 5) = target_0220ebfc(v8[208]);
      *((u32 *)a3 + 6) = target_0220eba8(v8 + 196);
      *((u32 *)a3 + 7) = target_0220eba8(v8 + 200);
      *((u32 *)a3 + 8) = target_0220eba8(v8 + 204);
    }
    else
    {
      *((u32 *)a3 + 3) = 1;
      *((u32 *)a3 + 4) = 0;
      *((u32 *)a3 + 5) = 0;
      *((u32 *)a3 + 6) = 0;
      *((u32 *)a3 + 7) = 0;
      *((u32 *)a3 + 8) = 0;
    }
  }
}

