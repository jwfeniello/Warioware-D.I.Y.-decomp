typedef unsigned char u8;
struct Flags {
  unsigned char low : 6, drag : 1, high : 1;
};
extern "C" {
int target_02206258(u8 *), target_020b3f68(int, int);
extern u8 target_020c97d8[];
unsigned short *target_02005950(u8 *, int);
void target_021eb858(short *, short, short), target_02005ba4(u8 *, int),
    target_021fb614(u8 *), target_02039d3c(u8 *);
}

extern "C" void ov019_021f020c_usa_DragEditorRangeStart(u8 *s, u8 *w) {
  if (((Flags *)(s + 0x1dc89))->drag)
    return;
  if (!((Flags *)(w + 0x21))->drag)
    return;
  int scale = target_02206258(s);
  short start = *(short *)(w + 0x50);
  int left = target_020b3f68((start - *(short *)(w + 0x14)) * scale, 192);
  short offset = *(short *)(w + 0x54);
  int touch = *target_02005950(target_020c97d8, w[0x1e]);
  short old = *(short *)(s + 0x2b82e);
  int right = touch - (start + offset);
  *(short *)(s + 0x2b82e) = left + target_020b3f68(right * scale, 192);
  target_021eb858(&(*(short *)(s + 0x2b82e)), 0, scale - 1);
  if (*(short *)(s + 0x2b82e) != old)
    target_02005ba4(s + 0x29d8, 219);
  if (*(short *)(s + 0x2b82e) >= *(short *)(s + 0x2b832))
    *(short *)(s + 0x2b832) = *(short *)(s + 0x2b82e) + 1;
  target_021fb614(s);
  target_02039d3c(s);
}
