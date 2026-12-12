/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectPreviewScenePage ov013_021e0110_usa_SelectPreviewScenePage
#define SetControlVisibility target_0200ea20
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define gBgLayers target_021a0ad0
#define LoadTileResourceAt target_02008fac
#define ResetScrollState target_02017330
#define ShowPreviewEntryAnimations target_021e1684
#define AreAllSoundPatternsActive target_021e2044
/* NAMES END */
typedef unsigned char u8;
struct Widget {
  u8 pad[0x164];
  unsigned short low : 10, priority : 2, top : 4;
  u8 tail[14];
};
extern "C" {
extern u8 gBgLayers[], gMessageBank[];
void LoadTileResourceAt(u8 *, int, void *), SetControlVisibility(u8 *, int),
    ResetScrollState(u8 *), ShowPreviewEntryAnimations(u8 *);
int AreAllSoundPatternsActive(u8 *);
u8 *GetMessageString(u8 *, int);
}
static inline void setWidgetPriority(Widget *w, int value) {
  w->priority = (u8)value;
}

extern "C" void SelectPreviewScenePage(u8 *s) {
  *(int *)(s + 0x18624) = *(short *)(s + 0x265e);
  for (int i = 0; i < 2; ++i) {
    int sel = *(int *)(s + 0x18624);
    Widget *w = ((Widget *)(s + 0x2670)) + i;
    setWidgetPriority(w, i != sel);
  }
  LoadTileResourceAt(gBgLayers, 0, s + 0x2528 + *(int *)(s + 0x18624) * 20);
  switch (*(int *)(s + 0x18624)) {
  case 0:
    SetControlVisibility(s + 0x2ff0, 1);
    SetControlVisibility(s + 0x5798, 0);
    SetControlVisibility(s + 0x6ff0, 1);
    if (AreAllSoundPatternsActive(s)) {
      SetControlVisibility(s + 0x5b50, 1);
      SetControlVisibility(s + 0x5d98, 0);
    } else {
      SetControlVisibility(s + 0x5b50, 0);
      SetControlVisibility(s + 0x5d98, 1);
    }
    SetControlVisibility(s + 0x6150, 0);
    *(u8 **)(s + 0x2324) = GetMessageString(gMessageBank, 0xd0001);
    break;
  case 1:
    SetControlVisibility(s + 0x2ff0, 0);
    SetControlVisibility(s + 0x5798, 1);
    SetControlVisibility(s + 0x6ff0, 0);
    SetControlVisibility(s + 0x5b50, 0);
    SetControlVisibility(s + 0x5d98, 0);
    SetControlVisibility(s + 0x6150, 1);
    *(u8 **)(s + 0x2324) = GetMessageString(gMessageBank, 0xd0000);
    break;
  }
  ResetScrollState(s + 0x22e4);
  s[0x2334] = 1;
  ShowPreviewEntryAnimations(s);
}
