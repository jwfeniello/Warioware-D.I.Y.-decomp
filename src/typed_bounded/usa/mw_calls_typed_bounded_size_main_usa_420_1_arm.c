/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PushTransferEvent main_02023d6c_usa_typed_bounded
#define SetLocalTransferError target_020239dc
/* NAMES END */
typedef unsigned int u32;

extern void SetLocalTransferError();

void  PushTransferEvent(unsigned char *a1, int a2, int a3)
{
  int i; 
  unsigned char *v4; 

  for ( i = 0; i < 4; ++i )
  {
    v4 = &a1[4 * i];
    if ( *((u32 *)v4 + 999) == 0 )
    {
      *((u32 *)v4 + 999) = a2;
      *((u32 *)v4 + 1003) = a3;
      return;
    }
  }
  SetLocalTransferError(a1, 5, 4815);
}

