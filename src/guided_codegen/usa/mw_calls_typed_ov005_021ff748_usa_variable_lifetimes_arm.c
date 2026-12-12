/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestTransferChannelItem ov005_021ff748_usa_variable_lifetimes
#define AssertChannelStateMatches target_02018744
#define RegisterChannelItem target_020199fc
#define GetTransferChannelChecked target_0201d91c
#define GetActiveChannelMask_0201e1ac target_0201e1ac
#define SetChannelRequestParams target_0201896c
#define ReleaseTransferChannelItem target_021e6cbc
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern int RegisterChannelItem();
extern int GetTransferChannelChecked();
extern u8 target_021a2b34[];
extern unsigned int GetActiveChannelMask_0201e1ac();
extern void AssertChannelStateMatches();
extern void SetChannelRequestParams();
extern void ReleaseTransferChannelItem();

void  RequestTransferChannelItem(void *a1, char a2)
{
  int v7; 
  int v4; 
  int v6; 
  void *v3; 
  void *v8; 
  int v9; 
  unsigned int v10; 

  v3 = (void *)(*(u32 *)target_021a2b34);
  v4 = *((u32 *)a1 + 41887);
  v6 = GetTransferChannelChecked((void *)(*(u32 *)target_021a2b34));
  v7 = *(u32 *)(v4 + 156);
  v8 = (void *)v6;
  if ( v7 == 1 )
  {
    v9 = 0;
  }
  else if ( v7 == 2 )
  {
    v9 = 0;
  }
  else
  {
    ReleaseTransferChannelItem((void *)v4);
    AssertChannelStateMatches((void *)(v4 + 152), 0);
    *(u32 *)(v4 + 192) = 12;
    AssertChannelStateMatches((void *)(v4 + 152), 0);
    *(u32 *)(v4 + 196) = 0;
    AssertChannelStateMatches((void *)(v4 + 152), 0);
    *(u32 *)(v4 + 200) = 1;
    v10 = GetActiveChannelMask_0201e1ac(v3, 0);
    AssertChannelStateMatches((void *)(v4 + 152), 0);
    *(u32 *)(v4 + 204) = v10;
    *(u8 *)(v4 + 292) = a2;
    SetChannelRequestParams((void *)(v4 + 152), (void *)(v4 + 292), 1);
    RegisterChannelItem(v8, (void *)(v4 + 152));
    v9 = 1;
  }
  if ( v9 == 0 )
    *((u8 *)a1 + 167564) = 1;
}
