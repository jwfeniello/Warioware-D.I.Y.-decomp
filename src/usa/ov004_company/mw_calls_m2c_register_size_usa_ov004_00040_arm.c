/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreCompanyListSelection ov004_021e657c_usa_m2c_register
#define SetCompanyListTop target_021ea114
#define SetCompanyListSelection target_021ea444
#define GetCompanyListSelection target_021ea560
#define GetCompanyListTop target_021ea4b8
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/company.h"

/* Declared without parameters, as the matched code was built: several
 * calls below pass nothing and rely on the scene and room still being in
 * r0 and r1. */
void SetCompanyListTop();
void SetCompanyListSelection();
extern unsigned char gSaveManagerHigh[];  /* gSaveManager + 0x28000 */
extern u8 gCompanyLesson;
s16 GetCompanyListTop();
s16 GetCompanyListSelection();

/* SaveManager.selection[0] (0x28B48), as an offset from gSaveManagerHigh. */
#define SAVE_SELECTION_HIGH 0xB48
/* The list shows four rows; the top row is at most 12 in the job list
 * (16 jobs) and the selection minus 3 in the step list. */
#define JOB_LIST_LAST_TOP 12
#define LIST_ROWS_ABOVE 3

/* Chooses the starting entry of a room's list. Jobs: when no entry is
 * selected yet (GetCompanyListSelection is -1), the save's
 * selection, with the top row at most 12. Lessons: the first game lesson
 * with a step left. Steps: the last cleared step of a lesson with steps
 * left (top row three above it), else the stored selection. */
void RestoreCompanyListSelection(CompanyScene *scene, u8 room) {
    s16 entry;
    CompanyScene *s;
    u8 r;
    u8 progress0;
    u8 progress2;
    u8 progress1;

    r = room;
    s = scene;
    switch (r) {
    case COMPANY_ROOM_JOBS:
        if (GetCompanyListSelection() != -1) {
            return;
        }
        entry = (s16) *(s32 *)(gSaveManagerHigh + SAVE_SELECTION_HIGH);
        SetCompanyListSelection(s, r, entry);
        if ((s32) entry > JOB_LIST_LAST_TOP) {
            entry = JOB_LIST_LAST_TOP;
        }
        SetCompanyListTop(s, r, entry);
        return;
    case COMPANY_ROOM_LESSONS:
        if ((u32) s->lessonProgress[0] <= COMPANY_LESSON_0_STEPS) {
            gCompanyLesson = 0;
            return;
        }
        if ((u32) s->lessonProgress[1] <= COMPANY_LESSON_1_STEPS) {
            gCompanyLesson = 1;
            return;
        }
        if ((u32) s->lessonProgress[2] <= COMPANY_LESSON_2_STEPS) {
            gCompanyLesson = 2;
        }
        return;
    case COMPANY_ROOM_STEPS:
        switch (gCompanyLesson) {
        case 0:
            progress0 = s->lessonProgress[0];
            if ((u32) progress0 <= COMPANY_LESSON_0_STEPS) {
                entry = progress0 - 1;
                SetCompanyListSelection(scene, room, entry);
                entry -= LIST_ROWS_ABOVE;
                if ((s32) entry < 0) {
                    entry = 0;
                }
                SetCompanyListTop(s, r, entry);
                return;
            }
            SetCompanyListSelection(s, r, GetCompanyListSelection());
            SetCompanyListTop(s, r, GetCompanyListTop(s, r));
            return;
        case 1:
            progress1 = s->lessonProgress[1];
            if ((u32) progress1 <= COMPANY_LESSON_1_STEPS) {
                entry = progress1 - 1;
                SetCompanyListSelection(scene, room, entry);
                entry -= LIST_ROWS_ABOVE;
                if ((s32) entry < 0) {
                    entry = 0;
                }
                SetCompanyListTop(s, r, entry);
                return;
            }
            SetCompanyListSelection(s, r, GetCompanyListSelection());
            SetCompanyListTop(s, r, GetCompanyListTop(s, r));
            return;
        case 2:
            progress2 = s->lessonProgress[2];
            if ((u32) progress2 <= COMPANY_LESSON_2_STEPS) {
                entry = progress2 - 1;
                SetCompanyListSelection(scene, room, entry);
                entry -= LIST_ROWS_ABOVE;
                if ((s32) entry < 0) {
                    entry = 0;
                }
                SetCompanyListTop(s, r, entry);
                return;
            }
            SetCompanyListSelection(s, r, GetCompanyListSelection());
            SetCompanyListTop(s, r, GetCompanyListTop(s, r));
            return;
        }
        break;
    }
}
