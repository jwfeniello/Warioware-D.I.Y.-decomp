/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragEditorRangeStart ov019_021f020c_usa_DragEditorRangeStart
#define _s32_div_f target_020b3f68
#define GetEditorTimelineScale target_02206258
#define GetTouchHistoryEntry target_02005950
#define ClampS16_021eb858 target_021eb858
#define PlaySoundEffect target_02005ba4
#define RefreshEditorRangeControls target_021fb614
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  unsigned char low : 6, drag : 1, high : 1;
};
extern "C" {
int GetEditorTimelineScale(u8 *), _s32_div_f(int, int);
extern u8 target_020c97d8[];
unsigned short *GetTouchHistoryEntry(u8 *, int);
void ClampS16_021eb858(short *, short, short), PlaySoundEffect(u8 *, int),
    RefreshEditorRangeControls(u8 *), ResetEditorIdleTimer(u8 *);
}

extern "C" void DragEditorRangeStart(u8 *s, u8 *w) {
  if (((Flags *)(s + 0x1dc89))->drag)
    return;
  if (!((Flags *)(w + 0x21))->drag)
    return;
  int scale = GetEditorTimelineScale(s);
  short start = *(short *)(w + 0x50);
  int left = _s32_div_f((start - *(short *)(w + 0x14)) * scale, 192);
  short offset = *(short *)(w + 0x54);
  int touch = *GetTouchHistoryEntry(target_020c97d8, w[0x1e]);
  short old = *(short *)(s + 0x2b82e);
  int right = touch - (start + offset);
  *(short *)(s + 0x2b82e) = left + _s32_div_f(right * scale, 192);
  ClampS16_021eb858(&(*(short *)(s + 0x2b82e)), 0, scale - 1);
  if (*(short *)(s + 0x2b82e) != old)
    PlaySoundEffect(s + 0x29d8, 219);
  if (*(short *)(s + 0x2b82e) >= *(short *)(s + 0x2b832))
    *(short *)(s + 0x2b832) = *(short *)(s + 0x2b82e) + 1;
  RefreshEditorRangeControls(s);
  ResetEditorIdleTimer(s);
}
