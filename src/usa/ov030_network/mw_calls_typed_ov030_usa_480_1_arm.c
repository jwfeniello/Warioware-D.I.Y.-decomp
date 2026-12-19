/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_SETTINGlSetDnsP ov030_0223c834_usa_typed
#define DWCi_SETTINGlSetNetMask ov030_0223c7f8_usa_typed
#define DWCi_SETTINGlSetIp ov030_0223c7dc_usa_typed
#define DWCi_SETTINGlSetDnsS ov030_0223c854_usa_typed
#define DWCi_SETTINGlSetGateway ov030_0223c814_usa_typed
#define search_startScan ov030_0223c21c_usa_typed
#define DWCi_SETTINGlConvAddress target_0223d040
#define WM_StartScanEx target_0209f354
#define MATHi_CRC16InitTableRev target_020a6238
#define DWCi_BACKUPlRead target_02214570
#define DWCi_ChangeScene target_0222de28
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern int WM_StartScanEx();
extern int MATHi_CRC16InitTableRev();
extern int DWCi_BACKUPlRead();
extern signed char target_0223e804();
extern void * target_022438b4();
extern void DWCi_ChangeScene();
extern void DWCi_SETTINGlConvAddress();
extern void target_0223d1e0();
extern void target_0223e7c0();

void  DWCi_SETTINGlSetDnsP(int a1)
{
  DWCi_SETTINGlConvAddress(a1, (int)(*(u32 *)0x22557a8u) + 1224);
}

void  ov030_0223c580_usa_typed()
{
  (*(u32 *)0x22557a8u) = target_022438b4(1784, 32);
  MATHi_CRC16InitTableRev((int)(*(u32 *)0x22557a8u) + 1272, 40961);
  DWCi_BACKUPlRead((int)(*(u32 *)0x22557a8u));
}

void  DWCi_SETTINGlSetNetMask(int a1)
{
  DWCi_SETTINGlConvAddress(a1, (int)(*(u32 *)0x22557a8u) + 1264);
}

void  DWCi_SETTINGlSetIp(int a1)
{
  DWCi_SETTINGlConvAddress(a1, (int)(*(u32 *)0x22557a8u) + 1216);
}

void  ov030_0223b74c_usa_typed()
{
  int v0; 

  v0 = target_0223e804();
  if ( v0 != 0 )
  {
    if ( v0 != 1 )
      return;
    (*(u8 *)0x2255790u) = 3;
    target_0223d1e0(6);
  }
  else
  {
    (*(u8 *)0x2255790u) = 1;
    target_0223d1e0(7);
  }
  target_0223e7c0();
  DWCi_ChangeScene((int *)0x0223b7a8u);
}

void  DWCi_SETTINGlSetDnsS(int a1)
{
  DWCi_SETTINGlConvAddress(a1, (int)(*(u32 *)0x22557a8u) + 1228);
}

void  DWCi_SETTINGlSetGateway(int a1)
{
  DWCi_SETTINGlConvAddress(a1, (int)(*(u32 *)0x22557a8u) + 1220);
}

int  search_startScan()
{
  return WM_StartScanEx((int)0x0223c348u, (char *)(*(u32 *)0x22557a4u) + 5704) == 2;
}

