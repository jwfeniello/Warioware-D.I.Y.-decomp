typedef unsigned char u8;
extern "C" {
extern u8 target_020c0544[], target_020c0588[];
int target_02206258(u8 *);
u8 *target_0201168c(u8 *, int), *target_020b6384(u8 *, u8 *, u8 *, int);
void target_02011960(u8 *, int, int), target_0200ea20(u8 *, int);
}

extern "C" void ov019_021fb778_usa_UpdateEditorTimelineCounter(u8 *editor,
                                                               u8 *track,
                                                               u8 *widgets,
                                                               int frame) {
  int duration = target_02206258(editor);
  short position = frame * 192 / duration;
  u8 *dial = target_0201168c(widgets, 0);
  if (dial)
    dial = target_020b6384(dial, target_020c0544, target_020c0588, -1);
  u8 *tens = target_0201168c(widgets, 1);
  if (tens)
    tens = target_020b6384(tens, target_020c0544, target_020c0588, -1);
  u8 *ones = target_0201168c(widgets, 2);
  if (ones)
    ones = target_020b6384(ones, target_020c0544, target_020c0588, -1);
  u8 *quarter = target_0201168c(widgets, 3);
  if (quarter)
    quarter = target_020b6384(quarter, target_020c0544, target_020c0588, -1);
  u8 *marker = target_0201168c(widgets, 4);
  if (marker)
    marker = target_020b6384(marker, target_020c0544, target_020c0588, -1);
  *(short *)(track + 0x38) = position;
  *(short *)(dial + 0x38) = position;
  *(short *)(tens + 0x38) = position;
  *(short *)(ones + 0x38) = position;
  *(short *)(quarter + 0x38) = position;
  *(short *)(marker + 0x38) = position;
  if (frame < duration) {
    target_02011960(dial, 0, 0);
    target_0200ea20(tens, 1);
    target_0200ea20(ones, 1);
    target_0200ea20(quarter, 1);
    target_0200ea20(marker, 1);
    int count = frame / 4 + 1;
    if (count < 10) {
      target_0200ea20(tens, 0);
      target_02011960(ones, 0, count);
      target_02011960(quarter, 0, frame % 4 + 1);
    } else {
      target_02011960(tens, 0, count / 10);
      target_02011960(ones, 0, count % 10);
      target_02011960(quarter, 0, frame % 4 + 1);
    }
  } else {
    target_02011960(dial, 1, 0);
    target_0200ea20(tens, 0);
    target_0200ea20(ones, 0);
    target_0200ea20(quarter, 0);
    target_0200ea20(marker, 0);
  }
}
