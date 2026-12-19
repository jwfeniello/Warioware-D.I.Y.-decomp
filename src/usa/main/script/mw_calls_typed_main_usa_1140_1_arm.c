/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ArrayMapBackwards main_0204fa80_usa_typed
#define ArrayFreeElement main_0204f6e8_usa_typed
#define ArrayNth target_0204f808
#define RecordErrorCode target_0204ffe8
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern int ArrayNth();
extern int RecordErrorCode();
extern int target_0207a8dc();

void  main_020501ac_usa_typed(unsigned char *a1, int *a2, int a3)
{
  int v5; 
  int v6; 

  *(u8 *)a2 = *(u32 *)a3;
  v5 = target_0207a8dc(a1, a2);
  v6 = *(unsigned char *)a2;
  *(u32 *)a3 = v6;
  RecordErrorCode(v5, -1, v6);
}

void  ArrayMapBackwards(int *a1, void *a2, int a3, int a4)
{
  int i; 
  int v8; 

  for ( i = *a1 - 1; i >= 0; --i )
  {
    v8 = ArrayNth(a1, i);
    ((void ( *)(int, int))a2)(v8, a3);
  }
}

void  ArrayFreeElement(int *a1, int a2)
{
  int v3; 

  if ( a1[4] != 0 )
  {
    v3 = ArrayNth(a1, a2);
    ((void ( *)(int))a1[4])(v3);
  }
}

