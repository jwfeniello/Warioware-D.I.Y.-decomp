/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSoundEditorMode ov018_021f66a4_usa_recovered_operand
#define GetArrangementBarX target_021f44b0_a2
#define SetEntryAnimation target_02011960_a3
#define gMusicSong target_021a2c1c
#define MoveWidgetToAbsolutePositionAlt target_0200f084_a5
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8_a2
#define HasActiveSoundPattern target_021f7958_a1
#define SelectSoundPanelLayout target_021f75bc_a2
#define SetControlVisibility target_0200ea20_a2
#define RefreshArrangementBarControls_021f3af0 target_021f3af0_a1
#define RefreshArrangementStripPositions target_021f3c7c_a1
#define SelectSoundPattern target_021f6550_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/music.h"

typedef unsigned int uint;
typedef int bool;
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_MoveWidgetToAbsolutePositionAlt_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
};
struct Data_SetEntryAnimation_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[358];
    s16 field_16e;
};
struct Data_func_ov018_021f3af0_arg0 {
    u8 padding_0[45364];
    u8 field_b134;
};
struct Data_func_ov018_021f6550_arg0 {
    u8 padding_0[55848];
    u16 field_da28;
    u16 field_da2a;
    u8 padding_da2c[364];
    u16 field_db98;
    u16 field_db9a;
    u8 padding_db9c[364];
    u16 field_dd08;
    u16 field_dd0a;
    u8 padding_dd0c[59588];
    u8 field_1c5d0;
    u8 padding_1c5d1[1];
    u8 field_1c5d2;
    u8 padding_1c5d3[17433];
    u32 field_209ec;
};
/* The music editor; only the fields this file names. Its controls are
 * reached through the CONTROL macros below. */
struct Data_func_ov018_021f66a4_arg0 {
    u8 padding_0[0xe66c];
    u8 pattern_entries[MUSIC_PATTERNS][0x170]; /* 0xe66c, one per pattern */
    u8 padding_108ec[0x1c5cc - 0x108ec];
    u32 mode;            /* 0x1c5cc, set by SetSoundEditorMode */
    u8 padding_1c5d0[0x34];
    s32 mode2_slot;      /* 0x1c604, arrangement slot marked in mode 2 */
    s32 mode3_slot;      /* 0x1c608, arrangement slot marked in mode 3 */
    s32 mode3_pattern;   /* 0x1c60c, pattern tested in mode 3 */
};
struct Data_func_ov018_021f75bc_arg0 {
    u8 padding_0[43384];
    u32 field_a978;
    u32 field_a97c;
    u8 padding_a980[360];
    u32 field_aae8;
    u32 field_aaec;
};
extern s16 GetArrangementBarX(s32, s32);
extern s32 IsSoundPatternInactive_021ed3c8(MusicSong *, s32);
extern s32 HasActiveSoundPattern(void *);
extern u8 target_021a2bf4[];
extern u8 target_021a2bfc[];
extern MusicSong *gMusicSong;
extern u8 target_0220ad1c[];
extern u8 target_0220b5de[];
extern void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
extern void MoveWidgetToAbsolutePositionAlt(struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *, s16, s32, u16, int);
extern void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);
extern void RefreshArrangementBarControls_021f3af0(struct Data_func_ov018_021f3af0_arg0 *);
extern void RefreshArrangementStripPositions(void *);
extern void SelectSoundPattern(struct Data_func_ov018_021f6550_arg0 *, u32);
extern void SelectSoundPanelLayout(struct Data_func_ov018_021f75bc_arg0 *, s32);

/* Editor controls are 0x170-byte objects at fixed offsets in the editor. */
#define CONTROL(offset) ((struct Data_SetControlVisibility_arg0 *)((u8 *)editor + (offset)))
#define SHOW(offset, visible) SetControlVisibility(CONTROL(offset), (visible))
/* Bit 0x80 of byte 0x20 of a control, set and cleared alongside the
 * visibility calls; probably a hidden or disabled flag. */
#define CONTROL_FLAGS(offset) (((u8 *)editor)[(offset) + 0x20])
#define CONTROL_FLAG_OFF 0x80
/* s16 per arrangement slot, 0x40 bytes apart, passed with GetArrangementBarX
 * as a position pair. */
#define SLOT_POS(slot) (*(s16 *)(((slot) + 0x19) * 0x40 + ((u32)target_0220b5de)))
/* Position pair of the slot marker control at editor +0xc4e0. */
#define MARKER_POS_A (*(s16 *)((u8 *)editor + 0xc4f0))
#define MARKER_POS_B (*(s16 *)((u8 *)editor + 0xc4f2))

/* Switches the sound editor to `mode` (0-5) and shows, hides and moves its
 * controls to match. Modes 2-4 move the slot marker onto an arrangement slot
 * (mode 4: the last pattern of the song); mode 5 selects pattern
 * target_021a2bf4. Entering or leaving mode 2 also switches the panel
 * layout. */
void SetSoundEditorMode(struct Data_func_ov018_021f66a4_arg0 *editor, uint mode)

{
  u32 pattern_count;
  short pos;
  short bar_x;
  int result;
  int slot;
  uint previous_mode;

  previous_mode = editor->mode;
  editor->mode = mode;
  switch(mode) {
  case 0:
    result = IsSoundPatternInactive_021ed3c8(gMusicSong,(*(s32 *)target_021a2bfc));
    if (!(result == 0)) {
      SHOW(0xb844, 1);
      SHOW(0xbd6c, 0);
    }
    else {
      SHOW(0xb844, 0);
      SHOW(0xbd6c, 1);
    }
    result = HasActiveSoundPattern(editor);
    if (!(result == 0)) {
      SHOW(0xb91c, 1);
    }
    else {
      SHOW(0xb91c, 0);
    }
    SHOW(0xc64c, 0);
    SHOW(0xc124, 0);
    CONTROL_FLAGS(0xe594) = CONTROL_FLAGS(0xe594) & ~CONTROL_FLAG_OFF;
    SHOW(0x12cdc, 1);
    SHOW(0x12fbc, 0);
    CONTROL_FLAGS(0xaa7c) = CONTROL_FLAGS(0xaa7c) & ~CONTROL_FLAG_OFF;
    CONTROL_FLAGS(0xa90c) = CONTROL_FLAGS(0xa90c) & ~CONTROL_FLAG_OFF;
    break;
  case 1:
    SHOW(0xb844, 0);
    SHOW(0xbd6c, 0);
    SHOW(0xc124, 0);
    SHOW(0xc64c, 0);
    CONTROL_FLAGS(0xe594) = CONTROL_FLAGS(0xe594) & ~0x80u;
    SHOW(0x12cdc, 1);
    SHOW(0x12fbc, 0);
    CONTROL_FLAGS(0xaa7c) = CONTROL_FLAGS(0xaa7c) & ~CONTROL_FLAG_OFF;
    CONTROL_FLAGS(0xa90c) = CONTROL_FLAGS(0xa90c) & ~CONTROL_FLAG_OFF;
    break;
  case 2:
    SHOW(0xb844, 0);
    SHOW(0xbd6c, 0);
    SHOW(0xc124, 1);
    SHOW(0xc64c, 0);
    SHOW(0xc1fc, 1);
    SHOW(0xc36c, 1);
    slot = editor->mode2_slot;
    bar_x = GetArrangementBarX((int)editor,slot);
    MARKER_POS_A = SLOT_POS(slot);
    MARKER_POS_B = bar_x;
    CONTROL_FLAGS(0xe594) = CONTROL_FLAGS(0xe594) & ~CONTROL_FLAG_OFF;
    SHOW(0x12cdc, 1);
    SHOW(0x12fbc, 0);
    CONTROL_FLAGS(0xaa7c) = CONTROL_FLAGS(0xaa7c) | CONTROL_FLAG_OFF;
    CONTROL_FLAGS(0xa90c) = CONTROL_FLAGS(0xa90c) | CONTROL_FLAG_OFF;
    break;
  case 3:
    result = IsSoundPatternInactive_021ed3c8(gMusicSong,editor->mode3_pattern);
    if (!(result == 0)) {
      SHOW(0xb844, 1);
      SHOW(0xbd6c, 0);
    }
    else {
      SHOW(0xb844, 0);
      SHOW(0xbd6c, 1);
    }
    result = HasActiveSoundPattern(editor);
    if (!(result == 0)) {
      SHOW(0xb91c, 1);
    }
    else {
      SHOW(0xb91c, 0);
    }
    SHOW(0xc124, 1);
    SHOW(0xc64c, 0);
    SHOW(0xc1fc, 0);
    SHOW(0xc36c, 0);
    slot = editor->mode3_slot;
    bar_x = GetArrangementBarX((int)editor,slot);
    MARKER_POS_A = SLOT_POS(slot);
    MARKER_POS_B = bar_x;
    CONTROL_FLAGS(0xe594) = CONTROL_FLAGS(0xe594) & ~CONTROL_FLAG_OFF;
    SHOW(0x12cdc, 0);
    SHOW(0x12fbc, 1);
    CONTROL_FLAGS(0xaa7c) = CONTROL_FLAGS(0xaa7c) | CONTROL_FLAG_OFF;
    CONTROL_FLAGS(0xa90c) = CONTROL_FLAGS(0xa90c) | CONTROL_FLAG_OFF;
    break;
  case 4:
    SHOW(0xb844, 0);
    SHOW(0xbd6c, 0);
    SHOW(0xc124, 1);
    SHOW(0xc64c, 0);
    SHOW(0xc1fc, 0);
    SHOW(0xc36c, 0);
    pattern_count = (u8)gMusicSong->pattern_count;
    bar_x = GetArrangementBarX((int)editor,pattern_count - 1);
    MARKER_POS_A = SLOT_POS(pattern_count - 1);
    MARKER_POS_B = bar_x;
    CONTROL_FLAGS(0xe594) = CONTROL_FLAGS(0xe594) & ~CONTROL_FLAG_OFF;
    SHOW(0x12cdc, 1);
    SHOW(0x12fbc, 0);
    CONTROL_FLAGS(0xaa7c) = CONTROL_FLAGS(0xaa7c) | CONTROL_FLAG_OFF;
    CONTROL_FLAGS(0xa90c) = CONTROL_FLAGS(0xa90c) | CONTROL_FLAG_OFF;
    break;
  case 5:
    SHOW(0xb844, 0);
    SHOW(0xbd6c, 0);
    SHOW(0xc124, 0);
    SHOW(0xc64c, 1);
    SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *)editor->pattern_entries[*(u32 *)target_021a2bf4],0,
                  0);
    SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *)editor->pattern_entries[*(u32 *)target_021a2bf4],0,
                  1);
    pos = SLOT_POS(*(u32 *)target_021a2bf4);
    bar_x = GetArrangementBarX((int)editor,(*(u32 *)target_021a2bf4));
    /* Written as &editor[...] rather than CONTROL(): with the same form as the
     * SHOW below, the compiler shares the address and the code differs. */
    MoveWidgetToAbsolutePositionAlt((struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *)&((u8 *)editor)[0x12cdc],pos,(int)bar_x,0,
                  '\x04');
    SelectSoundPattern((struct Data_func_ov018_021f6550_arg0 *)editor,(*(u32 *)target_021a2bf4));
    CONTROL_FLAGS(0xe594) = CONTROL_FLAGS(0xe594) & ~CONTROL_FLAG_OFF;
    SHOW(0x12cdc, 1);
    SHOW(0x12fbc, 0);
  }
  if (editor->mode == 2) {
    SelectSoundPanelLayout((struct Data_func_ov018_021f75bc_arg0 *)editor,0);
    SHOW(0xcadc, 0);
    SHOW(0xcc4c, 0);
    CONTROL_FLAGS(0x108ec) = CONTROL_FLAGS(0x108ec) | CONTROL_FLAG_OFF;
    SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *)((u8 *)editor + 0xb6d4),0,2);
    CONTROL_FLAGS(0xb6d4) = CONTROL_FLAGS(0xb6d4) | CONTROL_FLAG_OFF;
    MoveWidgetToAbsolutePositionAlt((struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *)((u8 *)editor + 0xb114),(*(s16 *)(target_0220ad1c+0x42)),
                  ((*(s16 *)(target_0220ad1c+0x44)) + 0x20) * 0x10000 >> 0x10,8,'\x04');
    CONTROL_FLAGS(0xb114) = CONTROL_FLAGS(0xb114) | CONTROL_FLAG_OFF;
  }
  else {
    if (previous_mode == 2) {
      SelectSoundPanelLayout((struct Data_func_ov018_021f75bc_arg0 *)editor,1);
    }
    SHOW(0xcadc, 1);
    SHOW(0xcc4c, 1);
    CONTROL_FLAGS(0x108ec) = CONTROL_FLAGS(0x108ec) & ~CONTROL_FLAG_OFF;
    SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *)((u8 *)editor + 0xb6d4),0,0);
    CONTROL_FLAGS(0xb6d4) = CONTROL_FLAGS(0xb6d4) & ~CONTROL_FLAG_OFF;
    if (previous_mode == 2) {
      /* Volatile reads keep the retail load order. */
      int x = *(volatile s16 *)(target_0220ad1c + 0x42);
      int y = *(volatile s16 *)(target_0220ad1c + 0x44);
      MoveWidgetToAbsolutePositionAlt(
          (struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *)((u8 *)editor + 0xb114),
          x, y, 8, 4);
    }
    CONTROL_FLAGS(0xb114) = CONTROL_FLAGS(0xb114) & ~CONTROL_FLAG_OFF;
  }
  RefreshArrangementBarControls_021f3af0((struct Data_func_ov018_021f3af0_arg0 *)editor);
  RefreshArrangementStripPositions(editor);
  return;
}
