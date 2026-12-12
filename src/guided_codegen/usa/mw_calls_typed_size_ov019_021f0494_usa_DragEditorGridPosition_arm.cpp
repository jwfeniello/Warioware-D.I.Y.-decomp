/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragEditorGridPosition ov019_021f0494_usa_DragEditorGridPosition
#define GetTouchHistoryEntry target_02005950
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  unsigned char low : 6, drag : 1, high : 1;
};
extern "C" {
extern u8 target_020c97d8[], target_020c975c[];
unsigned short *GetTouchHistoryEntry(u8 *, int);
void ResetEditorIdleTimer(u8 *);
}

extern "C" void DragEditorGridPosition(u8 *s, u8 *w) {
  if (!((Flags *)(w + 0x21))->drag)
    return;
  int id = w[0x1e];
  {
    int offset = *(short *)(w + 0x54);
    int coord = GetTouchHistoryEntry(target_020c97d8, id)[0];
    *(short *)(s + 0x2b82e) = coord - offset - 32;
  }
  {
    int offset = *(short *)(w + 0x56);
    int coord = GetTouchHistoryEntry(target_020c97d8, id)[1];
    *(short *)(s + 0x2b830) = coord - offset - 32;
  }
  if ((target_020c975c[0x78] ? *(int *)target_020c975c : 0) & 0x300) {
    *(short *)(s + 0x2b82e) = (*(short *)(s + 0x2b82e) + 4) & ~7;
    *(short *)(s + 0x2b830) = (*(short *)(s + 0x2b830) + 4) & ~7;
  }
  ResetEditorIdleTimer(s);
}
