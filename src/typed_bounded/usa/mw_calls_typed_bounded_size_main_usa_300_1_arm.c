/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsChannelRegistered main_02019c30_usa_typed_bounded
#define ContainsMessage main_0201b97c_usa_typed_bounded
#define MessagesEqual target_0201b7c4
/* NAMES END */
typedef unsigned int u32;

extern int MessagesEqual();

int  IsChannelRegistered(int *a1, int *a2)
{
  unsigned int i; 

  for ( i = 0; i < 0x10; ++i )
  {
    if ( (int *)a1[i + 1400] == a2 )
      return 1;
  }
  return 0;
}

int  ContainsMessage(int *a1, unsigned char *a2)
{
  unsigned int i; 

  for ( i = 0; i < a1[555]; ++i )
  {
    if ( MessagesEqual((void *)a1[i + 491], a2) != 0 )
      return 1;
  }
  return 0;
}

