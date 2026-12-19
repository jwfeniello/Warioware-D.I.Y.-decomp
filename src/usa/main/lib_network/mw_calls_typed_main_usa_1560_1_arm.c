/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GOADecryptByte target_02072bdc
/* NAMES END */

typedef unsigned char u8;

extern unsigned char GOADecryptByte();

void  main_02072ca8_usa_typed(void *a1, int a2, int a3)
{
  int i; 

  for ( i = 0; i < a3; ++i )
    *(u8 *)(a2 + i) = GOADecryptByte(a1, *(u8 *)(a2 + i));
}

