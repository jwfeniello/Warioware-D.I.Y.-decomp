/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_AC_Destroy target_0220c66c
#define ProcessWdsInfo target_0220f920
#define DWCi_WdsScan_Stop target_0220fc58
#define DWC_AC_CleanupGetWDSInfo target_0220fc74
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern int DWC_AC_Destroy();
extern int ProcessWdsInfo();
extern u8 target_02252850[];
extern void DWCi_WdsScan_Stop();
extern void DWC_AC_CleanupGetWDSInfo();

int  ov030_022162bc_usa_recovered_types()
{
  int v0; 
  int v1; 
  int v3; 
  int v4; 
  int v5; 

  if ( (*(u32 *)(target_02252850 + 0x4)) == 0 )
    return 1;
  v3 = *(unsigned short *)((*(u32 *)(target_02252850 + 0x4)) + 4);
  if ( v3 == 8 )
    return 1;
  if ( v3 == 1 )
  {
    v4 = *(u32 *)((*(u32 *)(target_02252850 + 0x4)) + 16);
    if ( v4 == 1 )
    {
      DWCi_WdsScan_Stop();
      *(u32 *)((*(u32 *)(target_02252850 + 0x4)) + 16) = 5;
      return 0;
    }
    if ( v4 == 5 )
    {
      v5 = ProcessWdsInfo();
      if ( v5 == 1 )
        return 0;
      if ( (unsigned int)(v5 - 2) <= 2 )
        DWC_AC_CleanupGetWDSInfo();
    }
    (*(u32 *)(target_02252850 + 0x4)) = 0;
    return 1;
  }
  else
  {
    *(u16 *)((*(u32 *)(target_02252850 + 0x4)) + 4) = 5;
    if ( DWC_AC_Destroy() != 0 )
    {
      (*(u32 *)(target_02252850 + 0x4)) = 0;
      return 1;
    }
    else
    {
      return 0;
    }
  }
}
