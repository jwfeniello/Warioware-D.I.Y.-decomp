/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChooseCompanyStartRoom ov004_021e419c_usa_SelectMenuStorageMode_v0
#define CountMenuStorageEntries target_0202a29c
#define InitMenuScene target_021dfe7c
#define gSaveManager target_021a2d24
#define gCompanyDojoResult target_021a2b62
#define HasStorageNotification target_0202a328
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
extern u8 gSaveManager[], gCompanyRoom, gCompanyDojoResult, target_021a2cd4[];
int CountMenuStorageEntries(u8 *, int), HasStorageNotification(u8 *);
void InitMenuScene(CompanyScene *);
}

/* Chooses the starting room before the scene is set up: when a kind's
 * maker is ready to open (CountMenuStorageEntries) or a storage notice is
 * pending, the scene starts in the class room with startState 1, 3, 4 or
 * 5 (kinds 1 and 2 keep the room); the result room becomes the dojo when
 * data_021a2b62 is 2. Then InitMenuScene, and two fields of
 * data_021a2cd4 are cleared. */
extern "C" void ChooseCompanyStartRoom(CompanyScene *s) {
  u8 *d = gSaveManager;
  if (CountMenuStorageEntries(d, COMPANY_LESSON_GAMES) && gCompanyRoom != COMPANY_ROOM_JOBS) {
    s->startState = 1;
    gCompanyRoom = COMPANY_ROOM_CLASS;
  } else if (CountMenuStorageEntries(d, COMPANY_LESSON_RECORDS))
    s->startState = 3;
  else if (CountMenuStorageEntries(d, COMPANY_LESSON_COMICS))
    s->startState = 4;
  else if (HasStorageNotification(d) && gCompanyRoom != COMPANY_ROOM_JOBS) {
    s->startState = 5;
    gCompanyRoom = COMPANY_ROOM_CLASS;
  }
  if (gCompanyRoom != COMPANY_ROOM_JOBS) {
    switch (gCompanyRoom) {
    case COMPANY_ROOM_RESULT:
      if (gCompanyDojoResult == 2)
        gCompanyRoom = COMPANY_ROOM_DOJO;
      break;
    }
  }
  InitMenuScene(s);
  target_021a2cd4[28] = 0;
  *(int *)(target_021a2cd4 + 24) = 0;
}
