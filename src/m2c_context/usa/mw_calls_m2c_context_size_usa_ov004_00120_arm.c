/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollCompanyListUp ov004_021ea1f0_usa_context
#define SetCompanyListSelection ov004_021ea444_usa_context
#define SetCompanyListTop ov004_021ea114_usa_context
#define GetCompanyListTop target_021ea4b8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/company.h"

extern s16 gCompanyJob;
extern s16 gCompanyStep;
extern s16 gCompanyStepTop;
extern s16 gCompanyJobTop;
extern s32 GetCompanyListTop();
extern u8 gCompanyLesson;

/* Moves the list of `room` up one row unless its top row is 0. */
void ScrollCompanyListUp(CompanyScene *scene, s32 room) {
    switch (room) {
    case COMPANY_ROOM_JOBS:
        if (gCompanyJobTop != 0) {
            gCompanyJobTop -= 1;
        }
        return;
    case COMPANY_ROOM_STEPS:
        if (GetCompanyListTop(scene, room) != 0) {
            gCompanyStepTop -= 1;
        }
        return;
    }
}

/* Stores `entry` as the selected entry of the list of `room`: the job, or
 * the step of lesson gCompanyLesson in the shared step numbering. */
void SetCompanyListSelection(s32 scene, s16 room, s32 entry) {
    switch (room) {
    case COMPANY_ROOM_JOBS:
        gCompanyJob = (s16) entry;
        return;
    case COMPANY_ROOM_STEPS:
        switch (gCompanyLesson) {
        case 2:
            gCompanyStep = entry + COMPANY_STEP_BASE_2;
            return;
        case 0:
            gCompanyStep = (s16) entry;
            return;
        case 1:
            gCompanyStep = entry + COMPANY_STEP_BASE_1;
            return;
        }
        break;
    }
}

/* Stores `top` as the top row of the list of `room`, likewise. */
void SetCompanyListTop(s32 scene, s16 room, s32 top) {
    switch (room) {
    case COMPANY_ROOM_JOBS:
        gCompanyJobTop = (s16) top;
        return;
    case COMPANY_ROOM_STEPS:
        switch (gCompanyLesson) {
        case 2:
            gCompanyStepTop = top + COMPANY_TOP_BASE_2;
            return;
        case 0:
            gCompanyStepTop = (s16) top;
            return;
        case 1:
            gCompanyStepTop = top + COMPANY_TOP_BASE_1;
            return;
        }
        break;
    }
}
