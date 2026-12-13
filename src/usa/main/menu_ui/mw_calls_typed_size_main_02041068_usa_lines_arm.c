/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCaseRecordHeader main_02041068_usa_lines
#define _s32_div_f target_020b3f68_a2
#define SetEntryAnimation target_02011960_a3
#define SetLetterAndNumberSprites target_02041808_a4
#define GetControlTextId target_02042cfc_a2
#define SetControlVisibility target_0200ea20_a2
#define DrawMenuSubPageEntry target_02040e78_a3
#define DrawAlignedSpriteLabel target_02041598_a10
#define DrawDateTimeSprites target_020419f4_a5
#define SetCaseKind target_020422a8_a2
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long long u64;
typedef s32 M2C_UNK;

/* CreationHeader fields (not yet named in wwdiy/save.h): the title at 0x48,
 * cut at 0x5A, and a byte at 0xCE, the length in seconds, probably. */
#define HEADER_TITLE 0x48
#define HEADER_TITLE_END 0x5a
#define HEADER_LENGTH 0xce

extern u16 GetControlTextId(void *, void *);
/* The runtime's signed division: the quotient in the low word, the
 * remainder in the high word. */
extern u64 _s32_div_f(s32, s32);
/* A value per kind passed to SetLetterAndNumberSprites. */
extern s8 target_020b8038[];
extern void SetControlVisibility(void *, s32);
extern void SetEntryAnimation(void *, s32, s32);
extern void DrawMenuSubPageEntry(void *, void *, s32);
extern void DrawAlignedSpriteLabel(void *, M2C_UNK *, M2C_UNK *, s32, s32, u8, u8, u8, u8, u8);
extern void SetLetterAndNumberSprites(void *, u32, s8, void *);
extern void DrawDateTimeSprites(void *, void *, s32, u8, u8);
extern void SetCaseKind(void *, s32);

/* Draws a record's header on the case: switches the case to the record
 * layout if needed, draws the title on titleLabel, hides sprite228, draws
 * the letter and number sprites, and shows the length (header byte 0xCE,
 * probably seconds) as minutes and two digits of seconds on lengthDigits.
 * The divisions keep the retail calls to the runtime (quotient and
 * remainder in one result); plain / and % compile differently. */
void DrawCaseRecordHeader(CreationCase *box, u8 *header, int arg2)

{
  u8 length;
  u16 textId;
  MenuSprite *digit;
  u64 minutes;
  int seconds;
  u64 result;

  if (header != (u8 *)0x0) {
    box->unknown1C5 = 0;
    if (box->kind != 1) {
      SetCaseKind(box,1);
    }
    DrawMenuSubPageEntry(box,header,arg2);
    if (box->titleLabel != 0) {
      header[HEADER_TITLE_END] = 0;
      DrawAlignedSpriteLabel(box,(int *)box->titleLabel,(int *)(header + HEADER_TITLE),8,2,14,1,1,0,0);
    }
    if (box->sprite228 != 0) {
      SetControlVisibility(box->sprite228,0);
    }
    SetLetterAndNumberSprites(box,6,target_020b8038[box->kind],header);
    textId = GetControlTextId(box,header);
    DrawDateTimeSprites(box,box->letterSprites,(u32)textId,1,1);
    length = header[HEADER_LENGTH];
    minutes = _s32_div_f((u32)length,60);
    result = _s32_div_f((u32)length,60);
    seconds = (int)(result >> 0x20);
    digit = box->lengthDigits[0];
    if (digit != 0) {
      minutes = _s32_div_f((int)minutes,10);
      SetEntryAnimation(digit,0,(int)(minutes >> 0x20));
    }
    digit = box->lengthDigits[1];
    if (digit != 0) {
      minutes = _s32_div_f(seconds,10);
      SetEntryAnimation(digit,0,(int)minutes);
    }
    digit = box->lengthDigits[2];
    if (digit != 0) {
      minutes = _s32_div_f(seconds,10);
      SetEntryAnimation(digit,0,(int)(minutes >> 0x20));
    }
  }
  return;
}
