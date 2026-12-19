/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WDS_EndScan ov030_0220f738_usa_typed
#define WM_EndScan target_0209f4a4
/* NAMES END */
typedef unsigned int u32;

extern int WM_EndScan();

int  WDS_EndScan(int a1)
{
  int result; 

  if ( a1 == 0 )
    return -1;
  *(u32 *)((*(u32 *)0x2252734u) + 6800) = 2;
  result = WM_EndScan(a1);
  if ( result == 2 )
    return 0;
  return result;
}

