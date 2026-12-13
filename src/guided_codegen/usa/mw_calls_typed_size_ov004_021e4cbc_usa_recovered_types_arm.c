/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowCompanyRoomMessage ov004_021e4cbc_usa_recovered_types
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetMessageWindowText target_02043ae4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/company.h"

extern s32 gMessageBank;
extern u8 gCompanyDoor;
extern u8 gCompanyLessonKind;
s8 * GetMessageString(void *, s32);
void SetMessageWindowText(void *, s32);

#define SHOW(scene, index) \
    SetMessageWindowText((scene)->base.messageWindow, (s32) GetMessageString(&gMessageBank, COMPANY_MESSAGE(index)))

/* Shows the opening message of `room` in the message window: in the lobby
 * the selected door's (0x16C, 0x167, 0x168); in the job room message 0
 * ("Which job you wanna take?"); in the class room the selected kind's
 * (0x190, 0x192, 0x191); in the dojo "There are new techniques" (0xE6)
 * when a technique's state is 1, else "Select the technique" (0xE5). */
void ShowCompanyRoomMessage(CompanyScene *scene, u32 room) {
    s32 found;
    s32 i;

    switch (room) {
    case COMPANY_ROOM_LOBBY:
        switch (gCompanyDoor) {
        case COMPANY_DOOR_CLASS:
            SHOW(scene, 0x16C);
            return;
        case COMPANY_DOOR_JOBS:
            SHOW(scene, 0x167);
            return;
        case COMPANY_DOOR_DOJO:
            SHOW(scene, 0x168);
            return;
        }
        break;
    case COMPANY_ROOM_JOBS:
        SHOW(scene, 0x000);
        return;
    case COMPANY_ROOM_CLASS:
        switch (gCompanyLessonKind) {
        case COMPANY_LESSON_GAMES:
            SHOW(scene, 0x190);
            return;
        case COMPANY_LESSON_RECORDS:
            SHOW(scene, 0x192);
            return;
        case COMPANY_LESSON_COMICS:
            SHOW(scene, 0x191);
            return;
        }
        break;
    case COMPANY_ROOM_DOJO:
        found = 0;
        i = 0;
        while (i < COMPANY_TECHNIQUES) {
            if (scene->techniqueStates[i] == 1) {
                found = 1;
                break;
            }
            i++;
        }
        if (found != 0) {
            SHOW(scene, 0x0E6);
            return;
        }
        SHOW(scene, 0x0E5);
        return;
    default:
        return;
    }
}
