#include "wwdiy/company.h"
#include "wwdiy/save_access.h"
typedef unsigned char u8;

extern "C" {
extern u8 gCompanyRoom;
int GetJobStatus(SaveManager *, int kind, int job);
void ShowButtonStateAndPlaySound(void *scene, void *button, unsigned char state, int animation, int soundOffset);
void SetControlVisibility(void *, int);
void CopyTilemapRectangle(BgLayer *, int toX, int toY, int width, int height, CompanyTilemap *, int fromX, int fromY);
void ShowNumberSprites(CompanyScene *, CompanySprite *, int number, int, int shown);
void DrawCachedSpriteLabel(CompanyLabels *, int target, CompanySprite *, const char *, int fill, int color);
int GetCompanyListSelection(CompanyScene *, int room);
void UpdateJobSavedButton(CompanyScene *, int job);
}

#define LIST_ROWS 6
#define JOB_STATUS_NEW 1
#define TARGET_MAIN_OBJ 0x18
#define ROW_STATES 3 /* a row of jobTilemaps[2] by COMPANY_ENTRY_* */

/* Copies the frame of a list row in one of its states to main BG0. */
static inline void DrawRowFrame(CompanyTilemap *frames, int row, int state) {
    int height = frames->height / ROW_STATES;
    CopyTilemapRectangle(gBgLayers, 0, row * height, frames->width, height, frames, 0, state * height);
}

/* Draws the rows of the job list from job `first` on: the four shown and the
 * one above and below them. A row has its number, its name, its picture and
 * a mark for a new or finished job; a locked job shows only its number. */
extern "C" void DrawJobListRows(CompanyScene *scene, int first) {
    SaveManager *save = &gSaveManager;
    u8 room = gCompanyRoom;
    for (int i = 0; i < LIST_ROWS; i++) {
        if (first == 0 && i == 0)
            continue;
        if (first == scene->listLastTop && i == LIST_ROWS - 1)
            continue;
        int row = i - 1;
        if (GetJobStatus(save, 0, first + row) == JOB_STATUS_NEW) {
            ShowButtonStateAndPlaySound(scene, &scene->jobListSprites[COMPANY_JOB_LIST_MARK + i], 0, 0, 0);
            SetControlVisibility(&scene->jobListSprites[COMPANY_JOB_LIST_MARK + i], 1);
        } else if (GetJobStatus(save, 0, first + row) == COMPANY_STATUS_COMPLETE) {
            ShowButtonStateAndPlaySound(scene, &scene->jobListSprites[COMPANY_JOB_LIST_MARK + i], 0, 1, 0);
            SetControlVisibility(&scene->jobListSprites[COMPANY_JOB_LIST_MARK + i], 1);
        } else {
            SetControlVisibility(&scene->jobListSprites[COMPANY_JOB_LIST_MARK + i], 0);
        }
        DrawRowFrame(&scene->jobTilemaps[2], i, scene->jobStates[first + i - 1]);
        switch (scene->jobStates[first + i - 1]) {
        case COMPANY_ENTRY_PLAYED:
        case COMPANY_ENTRY_SAVED:
            ShowNumberSprites(scene, &scene->jobListSprites[COMPANY_JOB_LIST_NUMBER + i * 2], first + i, 1, 1);
            ShowButtonStateAndPlaySound(scene, &scene->jobListSprites[COMPANY_JOB_LIST_PICTURE + i], 0, first + row, 0);
            SetControlVisibility(&scene->jobListSprites[COMPANY_JOB_LIST_NAME + i], 1);
            DrawCachedSpriteLabel(&scene->labels, TARGET_MAIN_OBJ, &scene->jobListSprites[COMPANY_JOB_LIST_NAME + i],
                                  scene->jobNames[first + i - 1], 0, 1);
            if (i > 0 && i < LIST_ROWS - 1)
                SetControlVisibility(&scene->jobListSprites[COMPANY_JOB_LIST_ROW + i], 1);
            break;
        case COMPANY_ENTRY_LOCKED:
            ShowNumberSprites(scene, &scene->jobListSprites[COMPANY_JOB_LIST_NUMBER + i * 2], first + i, 1, 0);
            ShowButtonStateAndPlaySound(scene, &scene->jobListSprites[COMPANY_JOB_LIST_PICTURE + i], 0,
                                        first + i - 1 + COMPANY_JOBS, 0);
            SetControlVisibility(&scene->jobListSprites[COMPANY_JOB_LIST_NAME + i], 0);
            if (i > 0 && i < LIST_ROWS - 1)
                SetControlVisibility(&scene->jobListSprites[COMPANY_JOB_LIST_ROW + i], 0);
            break;
        }
    }
    UpdateJobSavedButton(scene, GetCompanyListSelection(scene, room));
}
