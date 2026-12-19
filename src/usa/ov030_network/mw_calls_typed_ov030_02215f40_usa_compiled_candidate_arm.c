/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_AC_CleanupGetWDSInfo target_0220fc74
#define WCM_GetPhase target_020856c0
#define ProcessWdsInfo target_0220f920
#define DWC_DebugConnectInetExAsync target_02215e8c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern int WCM_GetPhase();
extern int target_0220c4a8();
extern int ProcessWdsInfo();
extern u8 target_02252850[];
extern void DWC_AC_CleanupGetWDSInfo();
extern void DWC_DebugConnectInetExAsync();

int  ov030_02215f40_usa_compiled_candidate()
{
  int v0; 
  int v1; 
  int result; 
  int v3; 

  result = (int)((void *)target_02252850);
  v3 = (*(u32 *)(target_02252850 + 0x4));
  if ( (*(u32 *)(target_02252850 + 0x4)) != 0 )
  {
    result = *(u32 *)((*(u32 *)(target_02252850 + 0x4)) + 16);
    switch ( result )
    {
      case 1:
        *(u32 *)(*(u32 *)(target_02252850 + 0x4)) = 0;
        result = ProcessWdsInfo(0, v3, v0, v1);
        *(u32 *)((*(u32 *)(target_02252850 + 0x4)) + 16) = result;
        break;
      case 2:
        DWC_AC_CleanupGetWDSInfo();
        DWC_DebugConnectInetExAsync(
          (void *)((*(u32 *)(target_02252850 + 0x4)) + 20),
          (void *)((*(u32 *)(target_02252850 + 0x4)) + 52),
          *(u32 *)((*(u32 *)(target_02252850 + 0x4)) + 84),
          (void *)((*(u32 *)(target_02252850 + 0x4)) + 88),
          8);
        result = (*(u32 *)(target_02252850 + 0x4));
        *(u32 *)((*(u32 *)(target_02252850 + 0x4)) + 16) = 0;
        break;
      case 3:
        DWC_AC_CleanupGetWDSInfo();
        *(u32 *)(*(u32 *)(target_02252850 + 0x4)) = -1;
        result = (*(u32 *)(target_02252850 + 0x4));
        *(u8 *)((*(u32 *)(target_02252850 + 0x4)) + 12) = 1;
        break;
      case 4:
      case 5:
        return result;
      default:
        result = *(unsigned short *)((*(u32 *)(target_02252850 + 0x4)) + 4);
        if ( result == 2 )
        {
          result = target_0220c4a8();
          *(u32 *)(*(u32 *)(target_02252850 + 0x4)) = result;
        }
        else if ( result == 4 )
        {
          result = *(unsigned short *)((*(u32 *)(target_02252850 + 0x4)) + 6);
          if ( *(u16 *)((*(u32 *)(target_02252850 + 0x4)) + 6) != 0 )
          {
            result = WCM_GetPhase();
            if ( result != 9 )
            {
              *(u16 *)((*(u32 *)(target_02252850 + 0x4)) + 6) = 0;
              result = (*(u32 *)(target_02252850 + 0x4));
              *(u16 *)((*(u32 *)(target_02252850 + 0x4)) + 4) = 6;
            }
          }
        }
        break;
    }
  }
  return result;
}
