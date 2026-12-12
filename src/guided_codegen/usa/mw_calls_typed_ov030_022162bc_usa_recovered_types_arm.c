/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessWdsInfo target_0220f920
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern int target_0220c66c();
extern int ProcessWdsInfo();
extern u8 target_02252850[];
extern void target_0220fc58();
extern void target_0220fc74();

int  ov030_022162bc_usa_recovered_types()
{
  int v0; 
  int v1; 
  int v3; 
  int v4; 
  int v5; 

  if ( (*(u32 *)(target_02252850 + 0x4)) == 0 )
    return 1;
  v3 = *(unsigned short *)((*(u32 *)(target_02252850 + 0x4)) + 4);
  if ( v3 == 8 )
    return 1;
  if ( v3 == 1 )
  {
    v4 = *(u32 *)((*(u32 *)(target_02252850 + 0x4)) + 16);
    if ( v4 == 1 )
    {
      target_0220fc58();
      *(u32 *)((*(u32 *)(target_02252850 + 0x4)) + 16) = 5;
      return 0;
    }
    if ( v4 == 5 )
    {
      v5 = ProcessWdsInfo();
      if ( v5 == 1 )
        return 0;
      if ( (unsigned int)(v5 - 2) <= 2 )
        target_0220fc74();
    }
    (*(u32 *)(target_02252850 + 0x4)) = 0;
    return 1;
  }
  else
  {
    *(u16 *)((*(u32 *)(target_02252850 + 0x4)) + 4) = 5;
    if ( target_0220c66c() != 0 )
    {
      (*(u32 *)(target_02252850 + 0x4)) = 0;
      return 1;
    }
    else
    {
      return 0;
    }
  }
}
