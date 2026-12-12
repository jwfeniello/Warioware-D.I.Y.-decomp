/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSlidingScenePanels ov011_021e2804_usa_UpdateSlidingScenePanels
#define SetControlVisibility target_0200ea20
#define UpdateSlidingPanelControls target_021e2aa8
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
void UpdateSlidingPanelControls(u8 *), SetSpriteAnimationIndex(u8 *, int),
    SetControlVisibility(u8 *, int);
}

extern "C" void UpdateSlidingScenePanels(u8 *s) {
  if (!s[0x150ac])
    return;
  if (s[0x150ad]) {
    if ((unsigned)((*(int *)(s + 0x1494c)) - 4) > 3)
      return;
    ++(*(short *)(s + 0x12e18));
    ++(*(short *)(s + 0x12f88));
    ++(*(short *)(s + 0x130f8));
    ++(*(short *)(s + 0x13268));
    if ((*(short *)(s + 0x12e18)) >= 25) {
      (*(short *)(s + 0x12e18)) = 25;
      (*(short *)(s + 0x12f88)) = 25;
      (*(short *)(s + 0x130f8)) = 25;
      (*(short *)(s + 0x13268)) = 25;
      s[0x150ad] = 0;
      (*(int *)(s + 0x150b8)) = 3;
      UpdateSlidingPanelControls(s);
    }
    return;
  }
  ++(*(int *)(s + 0x150b0));
  if ((*(int *)(s + 0x150b8)) > 0) {
    if ((*(int *)(s + 0x150b0)) <= 11)
      (*(int *)(s + 0x150b4)) = 0;
    else if ((*(int *)(s + 0x150b0)) <= 14)
      (*(int *)(s + 0x150b4)) = 24;
    else if ((*(int *)(s + 0x150b0)) <= 17)
      (*(int *)(s + 0x150b4)) = 48;
    else if ((*(int *)(s + 0x150b0)) <= 22)
      (*(int *)(s + 0x150b4)) = 64;
    else if ((*(int *)(s + 0x150b0)) <= 27)
      (*(int *)(s + 0x150b4)) = 72;
    else if ((*(int *)(s + 0x150b0)) <= 37)
      (*(int *)(s + 0x150b4)) = 64;
    else if ((*(int *)(s + 0x150b0)) <= 47)
      (*(int *)(s + 0x150b4)) = 72;
    else if ((*(int *)(s + 0x150b0)) <= 57)
      (*(int *)(s + 0x150b4)) = 64;
    else if ((*(int *)(s + 0x150b0)) <= 87)
      (*(int *)(s + 0x150b4)) = 72;
    else if ((*(int *)(s + 0x150b0)) <= 90)
      (*(int *)(s + 0x150b4)) = 48;
    else if ((*(int *)(s + 0x150b0)) <= 93)
      (*(int *)(s + 0x150b4)) = 24;
    else
      (*(int *)(s + 0x150b4)) = 0;
  } else {
    SetSpriteAnimationIndex(s + 0x1331c, 24);
    (*(int *)(s + 0x150b4)) += 3;
  }
  (*(short *)(s + 0x12e1a)) = (*(int *)(s + 0x150b4)) + 144;
  (*(short *)(s + 0x12f8a)) = (*(int *)(s + 0x150b4)) - 48;
  (*(short *)(s + 0x130fa)) = (*(int *)(s + 0x150b4)) + 144;
  (*(short *)(s + 0x1326a)) = (*(int *)(s + 0x150b4)) - 48;
  if ((*(short *)(s + 0x12f8a)) >= 208) {
    (*(short *)(s + 0x12e18)) = -39;
    (*(short *)(s + 0x12e1a)) = 144;
    (*(short *)(s + 0x12f88)) = -39;
    (*(short *)(s + 0x12f8a)) = -48;
    (*(short *)(s + 0x130f8)) = -39;
    (*(short *)(s + 0x130fa)) = 144;
    (*(short *)(s + 0x13268)) = -39;
    (*(short *)(s + 0x1326a)) = -48;
    SetControlVisibility(s + 0x12e04, 1);
    SetControlVisibility(s + 0x12f74, 1);
    SetControlVisibility(s + 0x130e4, 0);
    SetControlVisibility(s + 0x13254, 0);
    s[0x150ad] = 1;
  }
}
