/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRecordCase main_02041068_usa_lines
#define _s32_div_f target_020b3f68_a2
#define SetEntryAnimation target_02011960_a3
#define DrawPackageNumber target_02041808_a4
#define DrawCaseCommonParts target_02040e78_a3
#define GetCaseShippedDay target_02042cfc_a2
#define SetControlVisibility target_0200ea20_a2
#define DrawAlignedSpriteLabel target_02041598_a10
#define DrawCaseDate target_020419f4_a5
#define SetCaseKind target_020422a8_a2
/* NAMES END */
#include "wwdiy/menu_ui.h"
#include "wwdiy/save.h"

typedef unsigned short u16;
typedef unsigned char u8;

extern u16 GetCaseShippedDay(void *, void *);
/* The runtime's signed division: the quotient in the low word, the
 * remainder in the high word. */
extern unsigned long long _s32_div_f(int, int);
/* A value per kind passed to DrawPackageNumber. */
extern signed char target_020b8038[];
extern void SetControlVisibility(void *, int);
extern void SetEntryAnimation(void *, int, int);
extern void DrawCaseCommonParts(void *, void *, int);
extern void DrawAlignedSpriteLabel(void *, int *, int *, int, int, u8, u8, u8, u8, u8);
extern void DrawPackageNumber(void *, unsigned int, signed char, void *);
extern void DrawCaseDate(void *, void *, int, u8, u8);
extern void SetCaseKind(void *, int);

/* Draws a record's header on the case: switches the case to the record
 * layout if needed, draws what all kinds have (DrawCaseCommonParts), the
 * maker's name on caseAuthor, the package number and the day, hides
 * sprite228, and shows the length as minutes and two digits of seconds on
 * lengthDigits. `chart` goes to CreationCase.dateSource.
 * The divisions keep the retail calls to the runtime (quotient and
 * remainder in one result); plain / and % compile differently. */
void DrawRecordCase(CreationCase *box, CreationHeader *header, int chart)
{
  u8 length;
  u16 day;
  MenuSprite *digit;
  unsigned long long minutes;
  int seconds;
  unsigned long long result;

  if (header != 0) {
    box->unknown1C5 = 0;
    if (box->kind != SAVE_KIND_RECORD) {
      SetCaseKind(box,SAVE_KIND_RECORD);
    }
    DrawCaseCommonParts(box,header,chart);
    if (box->caseAuthor != 0) {
      header->author[SAVE_NAME_BYTES - 1] = 0;
      DrawAlignedSpriteLabel(box,(int *)box->caseAuthor,(int *)header->author,8,2,14,1,1,0,0);
    }
    if (box->sprite228 != 0) {
      SetControlVisibility(box->sprite228,0);
    }
    DrawPackageNumber(box,6,target_020b8038[box->kind],header);
    day = GetCaseShippedDay(box,header);
    DrawCaseDate(box,box->caseDateDigits,(unsigned int)day,1,1);
    length = header->length;
    minutes = _s32_div_f((unsigned int)length,60);
    result = _s32_div_f((unsigned int)length,60);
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
