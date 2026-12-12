/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define strcpy target_020ab428
/* NAMES END */
typedef unsigned int u32;

extern void target_02077b48();
extern void strcpy();

void  main_02077d74_usa_typed(void *a1)
{
  int v1; 
  int v2; 

  v1 = *((u32 *)a1 + 3);
  v2 = *((u32 *)a1 + 2);
  if ( v1 != 0 )
    target_02077b48(*(u32 *)(v2 + 8), *(u32 *)v1, *(int **)(v1 + 4));
}

void  main_02077e4c_usa_typed(void *a1)
{
  int v1; 
  int v2; 

  v1 = *((u32 *)a1 + 3);
  v2 = *((u32 *)a1 + 2);
  if ( v1 != 0 )
    target_02077b48(*(u32 *)(v2 + 8), *(u32 *)v1, *(int **)(v1 + 4));
}

void  main_02077f54_usa_typed(void *a1)
{
  int v1; 
  int v2; 

  v1 = *((u32 *)a1 + 3);
  v2 = *((u32 *)a1 + 2);
  if ( v1 != 0 )
    target_02077b48(*(u32 *)(v2 + 16), *(u32 *)v1, *(int **)(v1 + 4));
}

void  main_02076540_usa_typed(void *a1, int a2, int a3, int a4)
{
  strcpy((int)a1 + 4, a2);
  strcpy((int)a1 + 24, a4);
  *((u32 *)a1 + 5) = a3;
  *(u32 *)a1 = 1;
}

