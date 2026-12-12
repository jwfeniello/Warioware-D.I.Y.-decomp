/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReturnToEditorMainState ov019_021efe10_usa_typed
#define SetAnimationActive target_0200ee2c
#define CheckFileExistsWhenIdle target_0200604c
#define IsSceneEnabled target_02039dbc
#define AdvanceSequenceCounter target_02001c50
#define ApplySpriteIfEnabled target_02005b84
#define RebuildObjectAnimationTiles target_020343ac
#define HideEditorPanelWithMotion target_02039864
#define RefreshEditorObjectToolbar target_021fd5b0
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern int CheckFileExistsWhenIdle();
extern int IsSceneEnabled();
extern void AdvanceSequenceCounter();
extern void ApplySpriteIfEnabled();
extern void SetAnimationActive();
extern void RebuildObjectAnimationTiles();
extern void HideEditorPanelWithMotion();
extern void RefreshEditorObjectToolbar();

void  ReturnToEditorMainState(void *a1)
{
  *((u32 *)a1 + 44493) = 0;
  AdvanceSequenceCounter((char *)a1 + 177968, 0);
  *((u8 *)a1 + 88) &= ~0x80u;
  RefreshEditorObjectToolbar(a1, 0, 0, 0);
  RebuildObjectAnimationTiles((char *)a1 + 383872);
  HideEditorPanelWithMotion(a1);
  CheckFileExistsWhenIdle(((void *)0x20CA010u), 30);
  if ( IsSceneEnabled() != 0 )
    ApplySpriteIfEnabled((int)a1 + 10728, 360);
  SetAnimationActive((char *)a1 + 12792, 1);
  SetAnimationActive((char *)a1 + 21256, 0);
  SetAnimationActive((char *)a1 + 21624, 0);
}

