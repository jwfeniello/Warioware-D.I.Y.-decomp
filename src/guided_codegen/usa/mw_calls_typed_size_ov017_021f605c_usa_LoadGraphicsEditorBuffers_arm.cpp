/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadGraphicsEditorBuffers ov017_021f605c_usa_LoadGraphicsEditorBuffers
#define LoadAndVerifyGraphicsBuffer target_0202b510
#define FreeHeapLocked target_0200274c
#define AllocWithFlags target_02002730
/* NAMES END */

typedef unsigned char u8;
extern "C" {
void FreeHeapLocked(u8 *), LoadAndVerifyGraphicsBuffer(u8 *, int, u8 *, int);
u8 *AllocWithFlags(int, int);
extern u8 target_021a2d24[];
extern int target_021a2c24, target_021a2c94;
}
extern "C" void LoadGraphicsEditorBuffers(u8 *editor) {
  if (*(u8 **)(editor + 0x251c)) {
    FreeHeapLocked(*(u8 **)(editor + 0x251c));
    *(u8 **)(editor + 0x251c) = 0;
  }
  if (*(u8 **)(editor + 0x2520)) {
    FreeHeapLocked(*(u8 **)(editor + 0x2520));
    *(u8 **)(editor + 0x2520) = 0;
  }
  *(u8 **)(editor + 0x251c) = AllocWithFlags(65536, 1);
  *(u8 **)(editor + 0x2520) = AllocWithFlags(65536, 1);
  if (target_021a2c24 == 3) {
    if (target_021a2c94 == 2)
      LoadAndVerifyGraphicsBuffer(target_021a2d24, 3, *(u8 **)(editor + 0x251c), 0xe00);
    else
      LoadAndVerifyGraphicsBuffer(target_021a2d24, 2, *(u8 **)(editor + 0x251c), 0xe00);
  } else {
    if (target_021a2c94 == 2)
      LoadAndVerifyGraphicsBuffer(target_021a2d24, 1, *(u8 **)(editor + 0x251c), 0xe00);
    else
      LoadAndVerifyGraphicsBuffer(target_021a2d24, 0, *(u8 **)(editor + 0x251c), 0xe00);
  }
  if (target_021a2c24 == 3) {
    if (target_021a2c94 == 2)
      LoadAndVerifyGraphicsBuffer(target_021a2d24, 7, *(u8 **)(editor + 0x2520), 0xb000);
    else
      LoadAndVerifyGraphicsBuffer(target_021a2d24, 6, *(u8 **)(editor + 0x2520), 0xb000);
  } else {
    if (target_021a2c94 == 2)
      LoadAndVerifyGraphicsBuffer(target_021a2d24, 5, *(u8 **)(editor + 0x2520), 0xb000);
    else
      LoadAndVerifyGraphicsBuffer(target_021a2d24, 4, *(u8 **)(editor + 0x2520), 0xb000);
  }
}
