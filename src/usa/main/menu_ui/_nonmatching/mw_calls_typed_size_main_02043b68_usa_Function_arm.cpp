/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMessageWindowFrame main_02043b68_usa_Function
#define GetTilemapCell target_0200967c
#define SetTilemapCell target_020094f0
#define FillTilemapRange target_02008e20
#define QueueCanvasToVram target_01ff87cc
#define CopyTilemapRectangle target_0200906c
#define FillTilemapSequence target_02009770
#define FillTileRect_02008ec0 target_02008ec0
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;

#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))

typedef void (*Method)(void *, int);

extern "C" {
extern u8 target_021a0b48[];
void FillTilemapRange(void *, int);
void QueueCanvasToVram(void *, int, int);
void CopyTilemapRectangle(void *, int, int, int, int, void *, int, int);
void FillTilemapSequence(void *, int, int, int, int, int);
int GetTilemapCell(void *, int, int);
void SetTilemapCell(void *, int, int, int);
void FillTileRect_02008ec0(void *, int, int, int, int, int);

/* Draws the message window on sub BG2 open to `pos` columns (it grows and
 * shrinks by this, UpdateMessageWindow); a negative `pos` clears the text
 * and shows nothing. Copies the whole frame, maps the text into it, then
 * moves the frame's right edge to the column where the window ends and
 * empties what is right of that. */
void DrawMessageWindowFrame(u8 *obj, int pos) {
  u8 *bg = target_021a0b48;
  bg[0x10] = 1;
  FillTilemapRange(bg, 0);
  if (pos < 0) {
    Method m = (*(Method **)(obj + 0x50))[1];
    m(obj + 0x3c, 2);
    QueueCanvasToVram(obj, 0x26, 0x200);
    return;
  }
  int wide = U8(obj, 0xcd) != 0;
  int x0 = wide ? 0 : 5;
  int len = wide ? 0x1e : 0x17;
  int pad = wide ? 1 : 3;
  CopyTilemapRectangle(bg, x0, 0x13, U16(obj, 0x32), U16(obj, 0x34), obj + 0x28, 0, 0);
  int x = x0 + pad;
  FillTilemapSequence(bg, x, 0x14, 0xd010, len, 3);
  int right = pad + x0 + len;
  SetTilemapCell(bg, pos + x + 1, 0x13, GetTilemapCell(bg, right - 1, 0x13));
  SetTilemapCell(bg, pos + x + 1, 0x17, GetTilemapCell(bg, right - 1, 0x17));
  for (int i = 0; i < 5; i++)
    SetTilemapCell(bg, pos + x + 2, i + 0x13, GetTilemapCell(bg, right, i + 0x13));
  int c = pos + x + 3;
  if (0x20 - c != 0)
    FillTileRect_02008ec0(bg, c, 0x13, 0x20 - c, 5, 0);
}
}
