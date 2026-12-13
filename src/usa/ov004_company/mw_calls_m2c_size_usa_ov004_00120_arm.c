/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollCompanyListDown ov004_021ea188_usa_m2c
#define GetCompanyListTop target_021ea4b8
/* NAMES END */
typedef unsigned int u32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/company.h"

extern s16 gCompanyStepTop;
extern s16 gCompanyJobTop;
/* Declared without parameters: the call below passes nothing and relies
 * on the scene and room still being in r0 and r1. */
s16 GetCompanyListTop();

/* Moves the list of `room` down one row unless its top row is already the
 * last (listLastTop): the job list's gCompanyJobTop or the step list's
 * gCompanyStepTop. */
void ScrollCompanyListDown(CompanyScene *scene, u8 room) {
    switch (room) {
    case COMPANY_ROOM_JOBS:
        if (gCompanyJobTop != scene->listLastTop) {
            gCompanyJobTop += 1;
        }
        return;
    case COMPANY_ROOM_STEPS:
        if (scene->listLastTop != GetCompanyListTop()) {
            gCompanyStepTop += 1;
        }
        return;
    }
}
