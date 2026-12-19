/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowDateTimeQuestion ov001_021e014c_usa_DisplayMenuDateAndTime
#define sprintf target_020ab084
#define MemClear target_020b68d0
#define SetMessageArg target_0200c250
#define InitTextStringBuffer target_0200c034
#define GetLatestDate target_0202d3c4
#define gMessageBank target_021a2760
#define str_02d_ov001 target_021e10b0
#define GetDateTimeFields target_0200131c
#define ExpandTextMarkers target_0200c084
#define SizePromptToText target_020388fc
#define FreeTextStringBuffer target_0200c05c
#define RTC_GetTime target_0209c634
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "wwdiy/main_menu.h"
typedef unsigned char u8;
extern "C" {
/* ShowDateTimeQuestion_data_021e10ac "%d" and 021e10b0 "%02d" (sprintf formats). */
extern u8 gMessageBank[], target_021e10ac[], str_02d_ov001[];
void MemClear(u8 *, int),
    GetDateTimeFields(int, int *, int *, int *, int *), InitTextStringBuffer(u8 *),
    SetMessageArg(u8 *, int, u8 *), ExpandTextMarkers(u8 *, u8 *),
    SizePromptToText(MainMenu *, MainMenuTilemap *, u8 *, int, int, int, int, int),
    FreeTextStringBuffer(u8 *);
int GetLatestDate(), RTC_GetTime(int *),
    sprintf(u8 *, const u8 *, ...);
u8 *GetMessageString(u8 *, int);
}

/* Puts "Is the current date/time of <year>/<month>/<day>, <hour>:<minute>
 * accurate?" into the prompt window: the date from GetLatestDate, the time
 * from the RTC (0:00 when it cannot be read), the minutes with two
 * digits. */
extern "C" void ShowDateTimeQuestion(MainMenu *menu) {
  /* A text string buffer (InitTextStringBuffer); the expanded text is at
   * +4. */
  u8 message[76];
  u8 yr[32], mo[32], dy[32], hr[32], mn[32];
  int time[3];
  int year, month, day, weekday;
  MemClear(yr, 32);
  MemClear(mo, 32);
  MemClear(dy, 32);
  MemClear(hr, 32);
  MemClear(mn, 32);
  GetDateTimeFields(GetLatestDate(), &year, &month, &day, &weekday);
  int hour = 0, minute = 0;
  if (!RTC_GetTime(time)) {
    hour = time[0];
    minute = time[1];
  }
  InitTextStringBuffer(message);
  sprintf(yr, target_021e10ac, year + 2000);
  sprintf(mo, target_021e10ac, month);
  sprintf(dy, target_021e10ac, day);
  sprintf(hr, target_021e10ac, hour);
  sprintf(mn, str_02d_ov001, minute);
  SetMessageArg(message, MAIN_MENU_ARG_YEAR, yr);
  SetMessageArg(message, MAIN_MENU_ARG_MONTH, mo);
  SetMessageArg(message, MAIN_MENU_ARG_DAY, dy);
  SetMessageArg(message, MAIN_MENU_ARG_HOUR, hr);
  SetMessageArg(message, MAIN_MENU_ARG_MINUTE, mn);
  ExpandTextMarkers(message, GetMessageString(gMessageBank, MAIN_MENU_MESSAGE(MAIN_MENU_MESSAGE_DATE_CORRECT)));
  SizePromptToText(menu, &menu->windowTilemap, *(u8 **)(message + 4), MAIN_MENU_PROMPT_WIDTH,
                   MAIN_MENU_PROMPT_ARGS);
  FreeTextStringBuffer(message);
}
