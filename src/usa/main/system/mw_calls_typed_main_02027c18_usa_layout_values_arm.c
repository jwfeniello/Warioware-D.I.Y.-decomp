/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitGameStartup main_02027c18_usa_layout_values
#define InitGameSystems target_02027f3c
#define InitLidCallbacks target_02026910
#define gRandom target_01ffe200
#define gBackupDevice target_0219f920
#define SeedMicrogameRandomState target_01ff813c
#define InitBackupDevice target_02006cb0
/* NAMES END */
#include "wwdiy/scene_manager.h"
typedef unsigned char u8;

extern int InitLidCallbacks();
extern int InitGameSystems();
extern int target_0209c634();
extern u8 gRandom[];
extern u8 gBackupDevice[];
extern u8 target_021a2b3c[];       /* gLid, a LidHolder */
extern void SeedMicrogameRandomState();
extern void InitBackupDevice();

/* RTC time as target_0209c634 (0x0209c634, probably RTC_GetTime)
 * returns it. */
typedef struct RtcTime {
    int hour;
    int minute;
    int second;
} RtcTime;

/* Slot 2 of CGameApp (start): seeds the random generator with the seconds
 * of the day from the RTC, sets up the card backup device and the lid
 * callbacks, then InitGameSystems (0x02027f3c). */
int InitGameStartup(GameApp *app)
{
  RtcTime time;

  app->unknown14 = 0;
  target_0209c634(&time);
  SeedMicrogameRandomState(((void *)gRandom), time.second + 60 * time.minute + 3600 * time.hour);
  InitBackupDevice(((void *)gBackupDevice));
  InitLidCallbacks((int)((void *)target_021a2b3c));
  return InitGameSystems((int)app, 0);
}
