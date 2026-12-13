/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessWdsInfo target_0220f920
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern int target_020856c0();
extern int target_0220c4a8();
extern int ProcessWdsInfo();
extern u8 target_02252850[];
extern void target_0220fc74();
extern void target_02215e8c();

int  ov030_02215f40_usa_compiled_candidate()
{
  int v0; 
  int v1; 
  int result; 
  int v3; 

  result = (int)((void *)target_02252850);
  v3 = (*(u32 *)(target_02252850 + 0x4));
  if ( (*(u32 *)(target_02252850 + 0x4)) != 0 )
  {
    result = *(u32 *)((*(u32 *)(target_02252850 + 0x4)) + 16);
    switch ( result )
    {
      case 1:
        *(u32 *)(*(u32 *)(target_02252850 + 0x4)) = 0;
        result = ProcessWdsInfo(0, v3, v0, v1);
        *(u32 *)((*(u32 *)(target_02252850 + 0x4)) + 16) = result;
        break;
      case 2:
        target_0220fc74();
        target_02215e8c(
          (void *)((*(u32 *)(target_02252850 + 0x4)) + 20),
          (void *)((*(u32 *)(target_02252850 + 0x4)) + 52),
          *(u32 *)((*(u32 *)(target_02252850 + 0x4)) + 84),
          (void *)((*(u32 *)(target_02252850 + 0x4)) + 88),
          8);
        result = (*(u32 *)(target_02252850 + 0x4));
        *(u32 *)((*(u32 *)(target_02252850 + 0x4)) + 16) = 0;
        break;
      case 3:
        target_0220fc74();
        *(u32 *)(*(u32 *)(target_02252850 + 0x4)) = -1;
        result = (*(u32 *)(target_02252850 + 0x4));
        *(u8 *)((*(u32 *)(target_02252850 + 0x4)) + 12) = 1;
        break;
      case 4:
      case 5:
        return result;
      default:
        result = *(unsigned short *)((*(u32 *)(target_02252850 + 0x4)) + 4);
        if ( result == 2 )
        {
          result = target_0220c4a8();
          *(u32 *)(*(u32 *)(target_02252850 + 0x4)) = result;
        }
        else if ( result == 4 )
        {
          result = *(unsigned short *)((*(u32 *)(target_02252850 + 0x4)) + 6);
          if ( *(u16 *)((*(u32 *)(target_02252850 + 0x4)) + 6) != 0 )
          {
            result = target_020856c0();
            if ( result != 9 )
            {
              *(u16 *)((*(u32 *)(target_02252850 + 0x4)) + 6) = 0;
              result = (*(u32 *)(target_02252850 + 0x4));
              *(u16 *)((*(u32 *)(target_02252850 + 0x4)) + 4) = 6;
            }
          }
        }
        break;
    }
  }
  return result;
}
