/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshSelectedTab ov014_021e18a8_usa_RefreshSelectedTab
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ResetScrollState target_02017330
#define LoadSelectedTabTilemap target_021e1994
#define UpdateRecordTabModeControls target_021e1a10
#define UpdateRecordTabSelection target_021e1ad0
/* NAMES END */
typedef unsigned char u8;
struct Attr {
  unsigned short low : 10, priority : 2, rest : 4;
};
extern "C" {
extern int target_021a2c10;
extern u8 gMessageBank[];
u8 *GetMessageString(u8 *, int);
void ResetScrollState(u8 *), LoadSelectedTabTilemap(u8 *), UpdateRecordTabModeControls(u8 *),
    UpdateRecordTabSelection(u8 *);
}

extern "C" void RefreshSelectedTab(u8 *s) {
  for (int i = 0; i < 2; i++) {
    u8 *widget = s + 0x2714 + i * 0x174;
    int priority = i != target_021a2c10;
    ((Attr *)(widget + 0x164))->priority = (u8)priority;
  }
  switch (target_021a2c10) {
  case 0:
    *(u8 **)(s + 0x2324) = GetMessageString(gMessageBank, 0x1b0001);
    break;
  case 1:
    *(u8 **)(s + 0x2324) = GetMessageString(gMessageBank, 0x1b0002);
    break;
  }
  ResetScrollState(s + 0x22e4);
  s[0x2334] = 1;
  LoadSelectedTabTilemap(s);
  UpdateRecordTabModeControls(s);
  UpdateRecordTabSelection(s);
}
