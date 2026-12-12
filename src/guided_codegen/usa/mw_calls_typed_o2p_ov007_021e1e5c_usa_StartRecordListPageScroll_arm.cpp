/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartRecordListPageScroll ov007_021e1e5c_usa_StartRecordListPageScroll
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gTouchInput[];
unsigned short *GetTouchPosition(void *);
void PlaySoundEffect(void *, int);
}
struct Callback {
  int fn, adjust;
};
extern "C" u8 target_021e5260[];

extern "C" void StartRecordListPageScroll(u8 *s,
                                                             u8 *control) {
  int y = GetTouchPosition(gTouchInput)[1];
  int top = *(short *)(s + 0xa6e2);
  int bottom = *(short *)(s + 0xa852);
  {
    Callback cb = *(Callback *)(target_021e5260 + 0x160);
    cb.adjust -= 112;
    *(Callback *)(control + 0x74) = cb;
  }
  {
    Callback cb = *(Callback *)(target_021e5260 + 0xa8);
    cb.adjust -= 112;
    *(Callback *)(control + 0x7c) = cb;
  }
  {
    Callback cb = *(Callback *)(target_021e5260 + 0xa0);
    cb.adjust -= 112;
    *(Callback *)(control + 0x5c) = cb;
  }
  if (y < top) {
    (*(int *)(s + 0x11930)) -= 80;
    if ((*(int *)(s + 0x11930)) < 0)
      (*(int *)(s + 0x11930)) = 0;
    *(int *)(s + 0x1193c) = 8;
    *(int *)(s + 0x11934) = *(int *)(s + 0x1192c);
  } else if (y > bottom) {
    (*(int *)(s + 0x11930)) += 80;
    if ((*(int *)(s + 0x11930)) > (*(int *)(s + 0x11938)))
      (*(int *)(s + 0x11930)) = (*(int *)(s + 0x11938));
    *(int *)(s + 0x1193c) = 8;
    *(int *)(s + 0x11934) = *(int *)(s + 0x1192c);
  }
  *(int *)(s + 0x11f7c) = 16;
  PlaySoundEffect(s + 0xf350, 5);
}
