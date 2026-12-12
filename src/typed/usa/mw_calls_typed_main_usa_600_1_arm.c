/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneOverlaysAndInit main_020273f0_usa_typed
#define ClearTileCellAndUpdate main_02028b6c_usa_typed
#define ResetTileRowAndPointer main_0202b428_usa_typed
#define LoadSceneOverlays target_02027794
#define DoNothing_021e0bb8 target_021e0bb8
#define ClearGameSlotTables target_02028b90
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;

extern int LoadSceneOverlays();
extern int DoNothing_021e0bb8();
extern void ClearGameSlotTables();

int  LoadSceneOverlaysAndInit(int a1, int a2)
{
  int result; 

  result = LoadSceneOverlays(a1, a2);
  if ( a2 == 7 )
    return DoNothing_021e0bb8(result);
  return result;
}

void  ClearTileCellAndUpdate(int a1, int a2, int a3)
{
  int v3; 

  v3 = a1 + 182 * a2 + 2 * a3 + 1536;
  *(u16 *)(v3 + 224) = 0;
  ClearGameSlotTables(a1, a2, a3, v3);
}

void  ResetTileRowAndPointer(int a1, int a2)
{
  *(u16 *)(a1 + 182 * a2 + 1940) = -8192;
  *(u32 *)(a1 + 166700) = a1 + 77824;
}

