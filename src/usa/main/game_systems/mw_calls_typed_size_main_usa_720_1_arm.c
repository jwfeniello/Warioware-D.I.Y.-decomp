/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetWorkRecord main_02032028_usa_typed
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

void  ResetWorkRecord(void *a1)
{
  int i; 

  for ( i = 0; i < *((unsigned char *)a1 + 258); ++i )
    *((u8 *)a1 + 276 * i + 535) = 0;
}

