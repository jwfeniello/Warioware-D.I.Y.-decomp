/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleTextEditorInput main_0203bc80_usa_Function
#define PlaySoundEffect target_02005ba4
#define IsBlankChar target_0203ce5c
#define DynamicCast target_020b6384
#define SetSpriteAnimationIndex target_0200aa2c
#define ValidateTextEditorLines target_0203cd60
#define ValidateTextEditorBackupLines target_0203cdd0
#define RenderTextInputCanvas target_0203c5c4
#define gFont target_021a0a38
/* NAMES END */
typedef unsigned char u8;
typedef short s16;
typedef int s32;

struct Self;
struct Obj;
typedef void (Obj::*MemberFn)(Self *);
typedef void (*TextFn)(u8 *);

struct Self {
  u8 pad0[0x20];
  u8 flags;                 /* 0x20 */
  u8 pad1[0x58 - 0x21];
  Obj *obj;                 /* 0x58 */
  u8 pad2[0x6d8 - 0x5c];
  u8 sound[0xaf30 - 0x6d8]; /* 0x6d8 */
  u8 bit0 : 1;              /* 0xaf30 */
  u8 bit1 : 1;
  u8 bit2 : 1;
  u8 bit3 : 1;
  u8 pad3[0xb4d0 - 0xaf31];
  s32 mode;                 /* 0xb4d0 */
  s32 pad4;
  s32 count;                /* 0xb4d8 */
  s32 pad5;
  u8 text[0x24][3];         /* 0xb4e0 */
  u8 orig[0x24][3];         /* 0xb54c */
  u8 saved[0x24][3];        /* 0xb5b8 */
  u8 done;                  /* 0xb624 */
  u8 pad6;
  u8 busy;                  /* 0xb626 */
  u8 pad7;
  s16 id;                   /* 0xb628 */
  u8 pad8[6];
  MemberFn onDone;          /* 0xb630 */
  u8 pad9[8];
  MemberFn onCancel;        /* 0xb640 */
  TextFn textFn;            /* 0xb648 */
};

extern "C" u8 *DynamicCast(u8 *, void *, void *, int);
extern "C" void SetSpriteAnimationIndex(u8 *, int);
extern "C" int ValidateTextEditorLines(Self *);
extern "C" int ValidateTextEditorBackupLines(Self *);
extern "C" void RenderTextInputCanvas(Self *, u8 *);
extern "C" void PlaySoundEffect(u8 *, int);
extern "C" int IsBlankChar(Self *, u8 *);
extern "C" u8 target_020c0544[];
extern "C" u8 target_020c0588[];
extern "C" u8 gFont[];

extern "C" void HandleTextEditorInput(Self *self, u8 *obj) {
  if (obj != 0)
    obj = DynamicCast(obj, target_020c0544, target_020c0588, -1);
  SetSpriteAnimationIndex(obj + 0xc8, (s16)(self->id + 1));

  for (int i = 0; i < self->count; i++) {
    if (self->text[i][0] == 0) {
      self->text[i][0] = 0x20;
      self->text[i][1] = 0;
      self->text[i][2] = 0;
    }
  }

  if (self->busy == 0 && ValidateTextEditorLines(self)) {
    if (ValidateTextEditorBackupLines(self) && self->bit3 && self->textFn != 0) {
      self->textFn(self->text[0]);
    } else {
      for (int i = 0; i < 0x24; i++)
        for (int j = 0; j < 3; j++)
          self->text[i][j] = self->orig[i][j];
    }
    RenderTextInputCanvas(self, gFont);
    PlaySoundEffect(self->sound, 7);
    if (self->obj != 0 && self->onCancel != 0)
      (self->obj->*self->onCancel)(self);
    return;
  }

  for (int i = 0; i < 0x24; i++)
    for (int j = 0; j < 3; j++)
      self->saved[i][j] = self->text[i][j];
  self->done = 1;
  self->flags |= 0x80;
  PlaySoundEffect(self->sound, 7);

  int k;
  for (k = 0; k < self->count; k++) {
    if (!IsBlankChar(self, self->saved[k]))
      break;
  }
  if (self->mode == 0 && k != self->count) {
    if (k != 0) {
      for (int i = 0; i < self->count - k; i++)
        for (int j = 0; j < 3; j++)
          self->saved[i][j] = self->saved[i + k][j];
      for (int i = self->count - k; i < self->count; i++)
        for (int j = 0; j < 3; j++)
          self->saved[i][j] = 0;
    }
    for (int i = self->count - 1; i >= 0; i--) {
      if (!IsBlankChar(self, self->saved[i]))
        break;
      for (int j = 0; j < 3; j++)
        self->saved[i][j] = 0;
    }
  }
  if (self->obj != 0 && self->onDone != 0)
    (self->obj->*self->onDone)(self);
}
