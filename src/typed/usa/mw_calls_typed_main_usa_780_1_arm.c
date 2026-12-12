/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteTileRegionIfLoaded main_0203416c_usa_typed
#define PopScriptCallStack main_0203502c_usa_typed
#define CopyRecord target_02034ca8
#define WritePackedTileRegion target_01ff8bc4
#define LoadScriptTableAndCountEntries target_02034a4c
/* NAMES END */
typedef unsigned int u32;

extern int * CopyRecord();
extern void WritePackedTileRegion();
extern void LoadScriptTableAndCountEntries();

void  WriteTileRegionIfLoaded(void *a1)
{
  int v1; 

  v1 = *((u32 *)a1 + 1);
  if ( v1 != 0 )
    WritePackedTileRegion((char *)a1 + 4332, (unsigned char *)(v1 + 256));
}

void  PopScriptCallStack(void *a1)
{
  int v2; 
  int v3; 

  v2 = *((u32 *)a1 + 51);
  if ( v2 > 0 )
  {
    v3 = v2 - 1;
    *((u32 *)a1 + 51) = v3;
    *((u32 *)a1 + 52) = *((u32 *)a1 + 2 * v3 + 35);
    *((u32 *)a1 + 53) = *((u32 *)a1 + 2 * *((u32 *)a1 + 51) + 36);
    LoadScriptTableAndCountEntries(a1);
    CopyRecord((int *)a1 + 2, (int *)(*((u32 *)a1 + 1) + 68 * *((u32 *)a1 + 53)));
  }
}

