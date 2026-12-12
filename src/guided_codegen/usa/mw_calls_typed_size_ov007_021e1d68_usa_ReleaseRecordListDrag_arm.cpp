/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseRecordListDrag ov007_021e1d68_usa_ReleaseRecordListDrag
#define SetEntryAnimation target_02011960
#define gNoCallback target_020bfc00
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gTouchInput[];
unsigned short *GetTouchPosition(void *);
void PlaySoundEffect(void *, int);
}
union Callback {
  struct {
    int fn, adjust;
  };
  int words[2];
};
extern "C" {
extern Callback gNoCallback;
void SetEntryAnimation(void *, int, int), PlaySoundEffectAlt(void *, int);
}

extern "C" void ReleaseRecordListDrag(u8 *s, u8 *w) {
  *(Callback *)(w + 0x74) = gNoCallback;
  *(Callback *)(w + 0x5c) = gNoCallback;
  *(int *)(s + 0x11964) = 0;
  int r = (*(int *)(s + 0x11930)) % 16;
  if (r < 7)
    (*(int *)(s + 0x11930)) -= r;
  else
    (*(int *)(s + 0x11930)) += 16 - r;
  *(int *)(s + 0x1193c) = 8;
  *(int *)(s + 0x11934) = *(int *)(s + 0x1192c);
  for (int i = 0; i < 9; i++)
    SetEntryAnimation(s + 0x51fc + (i + 50) * 368, 0, 0);
  SetEntryAnimation(s + 0xa6cc, 0, 0);
  SetEntryAnimation(s + 0xa83c, 0, 0);
  PlaySoundEffectAlt(s + 0xf350, 8);
  PlaySoundEffect(s + 0xf350, 45);
}
