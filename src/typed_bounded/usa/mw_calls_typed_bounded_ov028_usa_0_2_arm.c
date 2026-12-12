/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSceneAndApplySprite ov028_021df3c4_usa_typed_bounded
#define IsSceneEnabled target_02039dbc
#define ApplySpriteIfEnabled target_02005b84
#define SetAnimationActive target_0200ee2c
#define DrawRecordSlotPreview target_021df540
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern int IsSceneEnabled();
extern u8 target_021df94c[];
extern void ApplySpriteIfEnabled();
extern void SetAnimationActive();
extern void DrawRecordSlotPreview();

void  ResetSceneAndApplySprite(void *a1)
{
  *((u32 *)a1 + 3216) = 0;
  DrawRecordSlotPreview(a1);
  SetAnimationActive((char *)a1 + 11976, 0);
  if ( IsSceneEnabled() != 0 )
    ApplySpriteIfEnabled((char *)a1 + 12900, ((u16 *)target_021df94c)[*((u32 *)a1 + 3224)]);
}

