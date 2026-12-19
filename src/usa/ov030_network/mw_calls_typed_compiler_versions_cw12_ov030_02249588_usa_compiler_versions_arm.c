/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Ndi_encodeBASE64 target_02248fcc
#define FormatDecimalWidth target_0224a764
#define DWCi_BM_GetWiFiInfo target_02214378
/* NAMES END */
typedef unsigned int u32;

extern int DWCi_Ndi_encodeBASE64();
extern int FormatDecimalWidth();
extern void DWCi_BM_GetWiFiInfo();
extern void target_0224a720();

int  ov030_02249588_usa_compiler_versions(char *a1, char *a2)
{
  int result; 
  char v5[16]; 
  unsigned int v6[5]; 

  target_0224a720((int *)v6, 20);
  DWCi_BM_GetWiFiInfo(v6);
  result = 0;
  if ( *(unsigned long long *)v6 != 0 )
  {
    if ( FormatDecimalWidth(v5, v6[0], v6[1], 13) >= 0 )
    {
      DWCi_Ndi_encodeBASE64(a2, v5, 13);
      DWCi_Ndi_encodeBASE64(a1, (char *)0x27FFE0C, 4);
      return 1;
    }
    else
    {
      return 0;
    }
  }
  return result;
}

