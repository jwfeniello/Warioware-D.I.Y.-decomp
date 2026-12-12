/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMessageTextPanel main_02044578_usa_Function
#define FillScenePanelCanvasRows target_02045a5c
#define PlaySoundEffect target_02005ba4
#define CanAdvanceEntryIndex target_02044aac
#define ParseMessage target_0200ba7c
#define UploadSpriteFrame target_02045a08
#define UpdateChildWidgetsWithTime target_0200fef8
#define GetInputStateByte810 target_020059d8
#define SetControlVisibility target_0200ea20
#define GetTextPanelOffset target_02045cd4
#define ReadMessageGlyph target_02042ebc
#define ScrollMessagePanel target_02044e04
#define ClampTextCursorRow target_02044d8c
#define DrawOrientedTaggedText target_0200bf04
#define MeasureTextLine target_0200b678
#define SelectMessageEntry target_02044bc4
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))

extern "C" void UpdateChildWidgetsWithTime(u8 *);
extern "C" void FillScenePanelCanvasRows(u8 *, int, int);
extern "C" int GetInputStateByte810(void *);
extern "C" void PlaySoundEffect(void *, int);
extern "C" void SetControlVisibility(void *, int);
extern "C" int CanAdvanceEntryIndex(u8 *);
extern "C" int GetTextPanelOffset(u8 *);
extern "C" void target_020431e0(void *, int, int);
extern "C" void ParseMessage(void);
extern "C" int ReadMessageGlyph(s8 *, s8 *, void *, void *, void (*)(void));
extern "C" void ScrollMessagePanel(u8 *, void *);
extern "C" void ClampTextCursorRow(u8 *);
extern "C" void DrawOrientedTaggedText(void *, int, int, int, s8 *, void (*)(void), int);
extern "C" int MeasureTextLine(void *, int, s8 *, int);
extern "C" void SelectMessageEntry(u8 *, int);
extern "C" void UploadSpriteFrame(u8 *, int, int);
extern "C" u8 target_020c97d8[];
extern "C" u8 target_020c975c[];
extern "C" u8 target_021a0a38[];
extern "C" s16 target_020b80f0[];

struct Flags {
  u8 b0 : 1;
  u8 b1 : 1;
  u8 b2 : 1;
  u8 b3 : 1;
  u8 b4 : 1;
  u8 b5 : 1;
  u8 b6 : 2;
};

struct Cursor {
  u8 color;
  u8 line;
  u8 marks[2];
  u8 blink;
  u8 pad;
  s16 x0;
  s16 x;
  s16 y;
};

struct Self {
  u8 pad0[0xc0];
  u8 sound[0x178 - 0xc0];
  u8 anim[0x190 - 0x178];
  u8 text[0x7a8 - 0x190];
  u8 icon[0x1368 - 0x7a8];
  u16 code;
  u8 pad136a[0x138c - 0x136a];
  u8 more;
  u8 pad138d[0x1394 - 0x138d];
  s32 str;
  u8 pad1398[0x13e0 - 0x1398];
  s32 pending;
  s32 pos;
  s32 delay;
  s32 wait;
  u8 speed;
  s8 cur;
  u8 max;
  u8 count;
  Cursor cursor;
  Flags fl;
};

extern "C" void UpdateMessageTextPanel(Self *self) {
  s8 buf[0x20];
  UpdateChildWidgetsWithTime((u8 *)self);
  if (self->fl.b0)
    return;
  if (self->fl.b1) {
    if (self->cur < (int)self->max) {
      self->cur = self->cur + 2;
      if (self->cur > (s8)self->max)
        self->cur = (s8)self->max;
      FillScenePanelCanvasRows((u8 *)self, self->cursor.line, (u8)self->cur);
      return;
    }
  } else {
    if (self->cur > 0) {
      if (self->cur < 0)
        self->cur = 0;
      FillScenePanelCanvasRows((u8 *)self, self->cursor.line, (u8)(self->cur = 0));
      return;
    }
  }
  if (GetInputStateByte810(target_020c97d8) != 0 || (I32(target_020c975c, 4) & 1)) {
    if (!self->fl.b4) {
      self->fl.b5 = 1;
    } else {
      PlaySoundEffect(self->sound, 0x19);
      self->fl.b4 = 0;
      SetControlVisibility(self->icon, 0);
    }
  }
  if (self->fl.b4) {
    self->fl.b5 = 0;
    return;
  }
  if (self->delay >= 0) {
    self->delay--;
    return;
  }
  if (self->wait >= 0) {
    if (self->fl.b5) {
      self->wait = 0;
    } else {
      self->wait--;
      return;
    }
  }
  if (CanAdvanceEntryIndex((u8 *)self) != 0)
    return;
  if (self->fl.b3 && self->count < 0x18) {
    self->fl.b5 = 0;
    self->count++;
    int r = GetTextPanelOffset((u8 *)self);
    target_020431e0(self->anim, r, self->max * 8 - 0x10);
    return;
  }
  if (self->fl.b2)
    return;
  if (self->str == 0)
    return;
outer : {
  s8 *p = (s8 *)(self->str + self->pos);
  if (p == 0 || *p == 0) {
    self->fl.b2 = 1;
    goto tail;
  }
  while (!self->fl.b2) {
    self->code = 0xffff;
    self->more = 0;
    self->pos += ReadMessageGlyph(p, buf, &self->cursor, &self->code, ParseMessage);
    if (self->code != 0xffff)
      ScrollMessagePanel((u8 *)self, &self->code);
    if (self->more == 0) {
      if (!(buf[0] == 10 && self->cursor.x == self->cursor.x0))
        break;
    }
    p = (s8 *)(self->str + self->pos);
    if (p == 0 || *p == 0)
      self->fl.b2 = 1;
  }
  if (self->code == 0xffff) {
    s8 c = buf[0];
    if (c == 0) {
      self->fl.b2 = 1;
      goto tail;
    }
    if (c == 10) {
      ClampTextCursorRow((u8 *)self);
      goto check;
    }
    int y = self->cursor.y;
    if (y >= 0x14)
      goto tail;
    DrawOrientedTaggedText(self->text, self->cursor.x + 8, y + 4, self->cursor.color, buf, ParseMessage, 0);
    int w = MeasureTextLine(target_021a0a38, 2, buf, 0);
    self->cursor.x = self->cursor.x + w;
    if (!self->fl.b5)
      self->wait = self->speed;
    else
      self->wait = 0;
  }
tail:
  if (self->pending < 0 && !self->fl.b3 && !self->fl.b4 && self->delay < 0 &&
      self->wait < 0 && CanAdvanceEntryIndex((u8 *)self) == 0) {
  check:
    if (self->fl.b5 && !self->fl.b2)
      goto outer;
  }
}
  if (self->pending >= 0) {
    SelectMessageEntry((u8 *)self, self->pending);
    return;
  }
  if (self->wait >= 0) {
    if (self->cursor.blink > 1)
      self->cursor.blink = 0;
    if (self->cursor.blink == 0) {
      u8 *q = &self->cursor.marks[self->cursor.line];
      switch (*q) {
      case 0:
      case 1:
      case 2:
      case 3:
        *q ^= 1;
        break;
      }
      UploadSpriteFrame((u8 *)self, self->cursor.line, self->cursor.marks[self->cursor.line]);
      PlaySoundEffect(self->sound, target_020b80f0[self->cursor.line]);
    }
    self->cursor.blink++;
  } else {
    self->cursor.blink = 0;
    self->cursor.marks[self->cursor.line] &= ~1;
    UploadSpriteFrame((u8 *)self, self->cursor.line, self->cursor.marks[self->cursor.line]);
  }
}
