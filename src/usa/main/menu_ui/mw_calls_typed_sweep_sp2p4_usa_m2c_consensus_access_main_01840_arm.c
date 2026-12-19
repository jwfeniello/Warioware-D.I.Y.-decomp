/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCaseBack main_02041490_usa_m2c_consensus_access_sweep_sp2p4_calls
#define gSaveManagerHigh target_021cad24
#define gSaveManager target_021a2d24
#define _s32_div_f target_020b3f68
#define GetCaseDay target_02042d58
#define CopyClampedBufferRange target_01ff8488
#define SetControlVisibility target_0200ea20
#define DrawCaseDate target_020419f4
#define LayoutCaseBack target_02042078
#define DrawBarChart target_020427e8
/* NAMES END */
#include "wwdiy/menu_ui.h"
#include "wwdiy/save.h"

extern SaveManagerHigh gSaveManagerHigh;
extern SaveManager gSaveManager;
int _s32_div_f();
unsigned short GetCaseDay();
void CopyClampedBufferRange();
void SetControlVisibility();
void DrawCaseDate();
void LayoutCaseBack();
void DrawBarChart();

/* SaveManager.loadIndex through gSaveManagerHigh. */
#define SAVE_LOAD_INDEX (*(int *)&gSaveManagerHigh.pad28b14[0])
#define CASE_NO_CHART (-1)         /* CreationCase.dateSource */
#define DAYS_A_WEEK 7
#define CHART_DAYS (CASE_CHART_BARS * DAYS_A_WEEK)

/* Draws the back of the case of creation `header`: the date it came to
 * this save, the chart of its sales over the 12 weeks since then, and the
 * marker (backSprite2AC) on this week's bar while those weeks last. The
 * figures are those of slot `slot` of the save record `record` (null: the
 * loaded save; -1: the creation loaded last). */
void DrawCaseBack(CreationCase *box, CreationHeader *header, SaveRecord *record, int slot) {
    SaveRecord *chartRecord;
    int days;
    int visible;
    int chartSlot;
    unsigned short day;
    MenuSprite *marker;

    chartRecord = record;
    chartSlot = slot;
    if (header == 0) {
        return;
    }
    if (box->dateSource != CASE_NO_CHART) {
        if (chartRecord == 0) {
            chartRecord = &gSaveManager.record;
        }
        if (chartSlot == -1) {
            chartSlot = SAVE_LOAD_INDEX;
        }
        day = GetCaseDay(box, header, chartRecord, chartSlot);
        marker = box->backSprite2AC;
        if (marker != 0) {
            days = chartRecord->saveDay - day;
            if ((days > 0) && (days < CHART_DAYS)) {
                visible = 1;
            } else {
                visible = 0;
            }
            SetControlVisibility(marker, visible);
            box->backSprite2AC->id = (signed char)_s32_div_f(days, DAYS_A_WEEK);
            box->backSprite2AC->y = 0xC0;
        }
        DrawCaseDate(box, box->caseBackDateDigits, (int)day, 0U, 0);
        CopyClampedBufferRange(&box->image138, 0, box->chartBackground.pixels, 0, box->chartBackground.size);
        DrawBarChart(box, (int)header, chartRecord, box->dateSource, chartSlot);
    }
    LayoutCaseBack(box);
}
