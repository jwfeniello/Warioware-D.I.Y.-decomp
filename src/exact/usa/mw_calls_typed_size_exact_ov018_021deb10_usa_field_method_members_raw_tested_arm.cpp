/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetInstrumentPickerSprites ov018_021deb10_usa_field_method_members_raw
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define CopySoundTrackIcon target_021dee6c
#define SetSpriteAnimationIndex target_0200aa2c
#define RefreshSongEditorTileStrip target_021dfe80
/* NAMES END */
typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

extern "C" void SetSpriteAnimationIndex(void *, s16);
extern "C" void UpdateAnimationTimer(void *);
extern "C" void SetWidgetPosition(void *, s32, s32);
extern "C" void SetControlVisibility(void *, s32);
extern "C" void SetEntryAnimation(void *, s32, s32);
extern "C" void CopySoundTrackIcon(void *, void *);
extern "C" void RefreshSongEditorTileStrip(void *);

struct Object_0200ea20 {
  void method_0200ea20(s32);
};

struct Anim {
  u8 pad0[0x14];
  s16 x;
  s16 y;
  u8 pad18[4];
};

struct Sprite {
  u8 pad0[0x14];
  s16 x;
  s16 y;
  u8 pad18[0x24 - 0x18];
  Anim anim;
  u8 visible : 1;
  u8 pad41[0xc8 - 0x41];
  u8 label[0x140 - 0xc8];
  s16 labelValue;
  u8 pad142[0x170 - 0x142];
};

struct Screen {
  u8 pad0[0x20];
  u8 flags0 : 7;
  u8 active : 1;
  u8 pad21[0x380 - 0x21];
  Object_0200ea20 panelA;
  u8 pad381[0x458 - 0x381];
  Sprite sprites[40];
  Object_0200ea20 panelB;
  u8 pad3dd9[0x3eb0 - 0x3dd9];
  Sprite altSprites[47];
  u8 pad8240[0x8270 - 0x8240];
  s32 mode;
  u8 selection;
  u8 pad8275[3];
  u32 state;
};

extern "C" void ResetInstrumentPickerSprites(Screen *s) {
  s->panelA.method_0200ea20(s->mode != 4);
  s->panelB.method_0200ea20(s->mode == 4);
  if (s->mode != 4) {
    int i = 0;
    do {
      Sprite *sp = &s->sprites[i];
      SetEntryAnimation(sp, 0, 0);
      SetControlVisibility(sp, 1);
      UpdateAnimationTimer(&sp->anim);
      i++;
      sp->visible = 1;
    } while (i < 40);
    u8 sel = s->selection;
    Sprite *row = &s->sprites[6 - sel / 8];
    row->visible = 0;
    Sprite *col = &s->sprites[sel % 8 + 10];
    s->sprites[8].x = 0;
    s->sprites[8].anim.x = row->x;
    SetSpriteAnimationIndex(s->sprites[8].label, row->labelValue);
    Anim *a = &s->sprites[9].anim;
    a->x = 0;
    a->y = 0;
    s->sprites[9].x = row->x;
    s->sprites[9].y = 0x34;
    s->sprites[35].x = 0;
    s->sprites[35].y = 0;
    s->sprites[35].anim.x = col->x;
    s->sprites[35].anim.y = col->y;
    s->sprites[7].visible = 0;
    UpdateAnimationTimer(&s->sprites[38].anim);
    s->sprites[38].visible = 0;
    s->sprites[18].visible = 0;
    s->sprites[18].x = 0x29;
    s->sprites[18].y = 0x78;
    s->sprites[19].x = 0x40;
    s->sprites[19].y = 0x48;
    SetWidgetPosition(&s->sprites[19], -0x17, 0x30);
    s->active = 0;
  } else {
    int i = 0;
    do {
      Sprite *sp = &s->altSprites[i];
      SetEntryAnimation(sp, 0, 0);
      SetControlVisibility(sp, 1);
      sp->visible = 1;
      UpdateAnimationTimer(&sp->anim);
      i++;
    } while (i < 47);
    Sprite *col = &s->altSprites[s->selection % 8 + 1];
    s->altSprites[42].x = 0;
    s->altSprites[42].y = 0;
    s->altSprites[42].anim.x = col->x;
    s->altSprites[42].anim.y = col->y;
    UpdateAnimationTimer(&s->altSprites[45].anim);
    s->altSprites[45].visible = 0;
    s->altSprites[9].visible = 0;
    s->altSprites[9].x = 0x29;
    s->altSprites[9].y = 0x68;
    s->altSprites[10].x = 0x40;
    s->altSprites[10].y = 0x38;
    SetWidgetPosition(&s->altSprites[10], -0x17, 0x30);
    s->active = 0;
  }
  RefreshSongEditorTileStrip(s);
  CopySoundTrackIcon(s, s->mode != 4 ? &s->sprites[18] : &s->altSprites[9]);
  CopySoundTrackIcon(s, s->mode != 4 ? &s->sprites[19] : &s->altSprites[10]);
  s->state = 0x10;
}
