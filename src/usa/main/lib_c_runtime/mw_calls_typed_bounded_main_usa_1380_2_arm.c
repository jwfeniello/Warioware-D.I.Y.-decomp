/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunExitCallbackList main_020b5ed0_usa_typed_bounded
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 target_021de1c0[];

void  RunExitCallbackList()
{
  int i; 

  for ( i = (*(u32 *)target_021de1c0); (*(u32 *)target_021de1c0) != 0; i = (*(u32 *)target_021de1c0) )
  {
    (*(u32 *)target_021de1c0) = *(u32 *)i;
    (*(void ( **)(u32, int))(i + 4))(*(u32 *)(i + 8), -1);
  }
}

