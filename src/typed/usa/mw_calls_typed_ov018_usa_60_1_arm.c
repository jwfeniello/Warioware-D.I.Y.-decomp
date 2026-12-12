/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideScoreControlsWhileBusy ov018_021eb444_usa_typed
#define SetControlVisibility target_0200ea20
#define IsSoundSlotEnabled target_021ec084
#define SetSpriteAnimationIndex target_0200aa2c
#define SetEntryAnimation target_02011960
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
/* NAMES END */
typedef unsigned int u32;

extern int IsSoundSlotEnabled();
extern void SetSpriteAnimationIndex();
extern void SetControlVisibility();
extern void SetEntryAnimation();
extern void SetMusicSettingSpriteFrame107();
extern void SetMusicSettingSpriteFrame10C();

void  HideScoreControlsWhileBusy(void *a1)
{
  if ( IsSoundSlotEnabled() != 0 )
  {
    SetControlVisibility((char *)a1 + 9708, 0);
    SetControlVisibility((char *)a1 + 15932, 0);
    SetControlVisibility((char *)a1 + 14828, 0);
    SetControlVisibility((char *)a1 + 15196, 0);
    SetEntryAnimation((char *)a1 + 13724, 0, 1);
    SetMusicSettingSpriteFrame107(a1, 1);
    SetMusicSettingSpriteFrame10C(a1, 1);
    *((u32 *)a1 + 3492) = 0;
    *((u32 *)a1 + 3584) = 0;
    *((u32 *)a1 + 3676) = 0;
    SetSpriteAnimationIndex((char *)a1 + 44444, -1);
    SetControlVisibility((char *)a1 + 44612, 0);
  }
}

