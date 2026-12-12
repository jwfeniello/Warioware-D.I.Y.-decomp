/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateEditorTimelineCounter ov019_021fb778_usa_UpdateEditorTimelineCounter
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define GetEntryAt target_0201168c
#define DynamicCast target_020b6384
#define GetEditorTimelineScale target_02206258
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_020c0544[], target_020c0588[];
int GetEditorTimelineScale(u8 *);
u8 *GetEntryAt(u8 *, int), *DynamicCast(u8 *, u8 *, u8 *, int);
void SetEntryAnimation(u8 *, int, int), SetControlVisibility(u8 *, int);
}

extern "C" void UpdateEditorTimelineCounter(u8 *editor,
                                                               u8 *track,
                                                               u8 *widgets,
                                                               int frame) {
  int duration = GetEditorTimelineScale(editor);
  short position = frame * 192 / duration;
  u8 *dial = GetEntryAt(widgets, 0);
  if (dial)
    dial = DynamicCast(dial, target_020c0544, target_020c0588, -1);
  u8 *tens = GetEntryAt(widgets, 1);
  if (tens)
    tens = DynamicCast(tens, target_020c0544, target_020c0588, -1);
  u8 *ones = GetEntryAt(widgets, 2);
  if (ones)
    ones = DynamicCast(ones, target_020c0544, target_020c0588, -1);
  u8 *quarter = GetEntryAt(widgets, 3);
  if (quarter)
    quarter = DynamicCast(quarter, target_020c0544, target_020c0588, -1);
  u8 *marker = GetEntryAt(widgets, 4);
  if (marker)
    marker = DynamicCast(marker, target_020c0544, target_020c0588, -1);
  *(short *)(track + 0x38) = position;
  *(short *)(dial + 0x38) = position;
  *(short *)(tens + 0x38) = position;
  *(short *)(ones + 0x38) = position;
  *(short *)(quarter + 0x38) = position;
  *(short *)(marker + 0x38) = position;
  if (frame < duration) {
    SetEntryAnimation(dial, 0, 0);
    SetControlVisibility(tens, 1);
    SetControlVisibility(ones, 1);
    SetControlVisibility(quarter, 1);
    SetControlVisibility(marker, 1);
    int count = frame / 4 + 1;
    if (count < 10) {
      SetControlVisibility(tens, 0);
      SetEntryAnimation(ones, 0, count);
      SetEntryAnimation(quarter, 0, frame % 4 + 1);
    } else {
      SetEntryAnimation(tens, 0, count / 10);
      SetEntryAnimation(ones, 0, count % 10);
      SetEntryAnimation(quarter, 0, frame % 4 + 1);
    }
  } else {
    SetEntryAnimation(dial, 1, 0);
    SetControlVisibility(tens, 0);
    SetControlVisibility(ones, 0);
    SetControlVisibility(quarter, 0);
    SetControlVisibility(marker, 0);
  }
}
