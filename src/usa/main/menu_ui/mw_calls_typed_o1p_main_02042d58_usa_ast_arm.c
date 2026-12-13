/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetCaseDay main_02042d58_usa_ast
#define GetItemObtainedDay target_0202a6a0
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned int u32;
typedef unsigned short u16;

/* SaveRecord.obtainedDay[kind][slot] (0 for a slot out of range). */
extern unsigned short GetItemObtainedDay();

/* The creation's day for the case's date: with unknown1CC ==
 * CASE_DATE_OBTAINED the day the save record's item `slot` was obtained,
 * else the CreationHeader's u16 at 0xAC (header). */
unsigned short GetCaseDay(CreationCase *box, const u16 *header, int *record, int slot)
{
  u32 kind;
  if (box->unknown1CC == CASE_DATE_OBTAINED)
  {
    kind = box->kind;
    return GetItemObtainedDay(record, kind, slot);
  }
  else
  {
    return header[0xAC / 2];
  }
}
