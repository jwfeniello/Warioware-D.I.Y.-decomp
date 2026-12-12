/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisplayMenuDateAndTime ov001_021e014c_usa_DisplayMenuDateAndTime
#define MemClear target_020b68d0
#define SetMessageArg target_0200c250
#define sprintf target_020ab084
#define SetupPrompt_021e10ac target_021e10ac
#define GetDateTimeFields target_0200131c
#define InitTextStringBuffer target_0200c034
#define ExpandTextMarkers target_0200c084
#define SizePromptToText target_020388fc
#define FreeTextStringBuffer target_0200c05c
#define GetLatestDate target_0202d3c4
#define WaitRtcCommand_c5c0 target_0209c634
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_021a2760[], SetupPrompt_021e10ac[], target_021e10b0[];
void MemClear(u8 *, int),
    GetDateTimeFields(int, int *, int *, int *, int *), InitTextStringBuffer(u8 *),
    SetMessageArg(u8 *, int, u8 *), ExpandTextMarkers(u8 *, u8 *),
    SizePromptToText(u8 *, u8 *, u8 *, int, int, int, int, int),
    FreeTextStringBuffer(u8 *);
int GetLatestDate(), WaitRtcCommand_c5c0(int *),
    sprintf(u8 *, const u8 *, ...);
u8 *GetMessageString(u8 *, int);
}

extern "C" void DisplayMenuDateAndTime(u8 *s) {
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
  if (!WaitRtcCommand_c5c0(time)) {
    hour = time[0];
    minute = time[1];
  }
  InitTextStringBuffer(message);
  sprintf(yr, SetupPrompt_021e10ac, year + 2000);
  sprintf(mo, SetupPrompt_021e10ac, month);
  sprintf(dy, SetupPrompt_021e10ac, day);
  sprintf(hr, SetupPrompt_021e10ac, hour);
  sprintf(mn, target_021e10b0, minute);
  SetMessageArg(message, 6, yr);
  SetMessageArg(message, 7, mo);
  SetMessageArg(message, 13, dy);
  SetMessageArg(message, 14, hr);
  SetMessageArg(message, 15, mn);
  ExpandTextMarkers(message, GetMessageString(target_021a2760, 0x10005));
  SizePromptToText(s, s + 0x2618, *(u8 **)(message + 4), 512, 1, 11, 12, 20);
  FreeTextStringBuffer(message);
}
