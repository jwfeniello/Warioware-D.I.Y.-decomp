/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_Realloc ov030_02215c48_usa_typed_bounded
#define DWC_ReallocEx target_02215c5c
/* NAMES END */


extern void * DWC_ReallocEx();

int  DWC_Realloc(int a1, int a2, int a3, int a4)
{
  return (int)DWC_ReallocEx(a1, (void *)a2, a3, a4, 32);
}

