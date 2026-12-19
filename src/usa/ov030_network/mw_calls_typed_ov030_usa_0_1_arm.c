/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MakeSOCConfig ov030_0220eae8_usa_typed
#define ConvAddress target_0220eba8
#define ConvNetMask target_0220ebfc
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned int u32;

extern int ConvAddress();
extern int ConvNetMask();
extern unsigned char target_0220cb6c();
extern void MemCopyAsm();

void  MakeSOCConfig(void *a1, void *a2, void *a3, int a4)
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
      *((u32 *)a3 + 4) = ConvAddress(v8 + 192);
      *((u32 *)a3 + 5) = ConvNetMask(v8[208]);
      *((u32 *)a3 + 6) = ConvAddress(v8 + 196);
      *((u32 *)a3 + 7) = ConvAddress(v8 + 200);
      *((u32 *)a3 + 8) = ConvAddress(v8 + 204);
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

