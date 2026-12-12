/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTimedIntroCaption ov000_021e126c_usa_ShowTimedIntroCaption
#define gMessageBank target_021a2760
#define BuildTextGlyphs target_020123a0
#define SetControlVisibility target_0200ea20
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gMessageBank[];
void BuildTextGlyphs(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                     u8 *, int, int, int),
    SetControlVisibility(u8 *, int);
u8 *GetMessageString(u8 *, int);
}

extern "C" void ShowTimedIntroCaption(u8 *s, int number,
                                                         int time) {
  int elapsed = *(int *)(s + 0x9808) >> 12;
  int shown = *(int *)(s + 0x9810);
  if ((shown < number) && (elapsed > time)) {
    BuildTextGlyphs(s + 38468, *(int *)(s + 0x24d0), 0, 43, 6, 0, 16, 16, 16,
                    GetMessageString(gMessageBank, number + 0x3bffff), 0,
                    s + 0x2be0, 12, 2, 2);
    SetControlVisibility(s + 38468, 1);
    *(int *)(s + 0x9810) = number;
    if (number == 3) {
      BuildTextGlyphs(s + 38688, *(int *)(s + 0x24d0), 0, 50, 6, 0, 16, 16, 16,
                      GetMessageString(gMessageBank, 0x3c0001), 0, s + 0x2be0,
                      12, 2, 2);
      SetControlVisibility(s + 38688, 1);
    }
  }
}
