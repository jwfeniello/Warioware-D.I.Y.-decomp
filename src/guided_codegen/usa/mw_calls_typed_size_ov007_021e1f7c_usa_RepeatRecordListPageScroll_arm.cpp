/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RepeatRecordListPageScroll ov007_021e1f7c_usa_RepeatRecordListPageScroll
#define PlaySoundEffect target_02005ba4
#define GetTouchPosition target_020059b4
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_020c97d8[];
unsigned short *GetTouchPosition(void *);
void PlaySoundEffect(void *, int);
}
struct Callback {
  int fn, adjust;
};
extern "C" u8 target_021e5260[];

extern "C" void RepeatRecordListPageScroll(u8 *s) {
  if (--*(int *)(s + 0x11f7c) >= 0)
    return;
  int y = GetTouchPosition(target_020c97d8)[1];
  int top = *(short *)(s + 0xa6e2);
  int bottom = *(short *)(s + 0xa852);
  if (y < top) {
    (*(int *)(s + 0x11930)) -= 80;
    if ((*(int *)(s + 0x11930)) < 0)
      (*(int *)(s + 0x11930)) = 0;
    *(int *)(s + 0x1193c) = 8;
    *(int *)(s + 0x11934) = *(int *)(s + 0x1192c);
    PlaySoundEffect(s + 0xf350, 5);
  } else if (y > bottom) {
    (*(int *)(s + 0x11930)) += 80;
    if ((*(int *)(s + 0x11930)) > (*(int *)(s + 0x11938)))
      (*(int *)(s + 0x11930)) = (*(int *)(s + 0x11938));
    *(int *)(s + 0x1193c) = 8;
    *(int *)(s + 0x11934) = *(int *)(s + 0x1192c);
    PlaySoundEffect(s + 0xf350, 5);
  }
  *(int *)(s + 0x11f7c) = 16;
}
