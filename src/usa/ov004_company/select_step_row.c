#include "wwdiy/company.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"
typedef int s32;
typedef short s16;
typedef unsigned char u8;

/* listSprites[13]: the cursor on the selected row. */
#define ROW_CURSOR 13

void SetCompanyListSelection(CompanyScene *scene, s32 room, s32 selection);
s32 GetCompanyListTop(CompanyScene *, u8);
s32 GetCompanyListSelection(CompanyScene *, u8);

/* A row of the steps list pressed (stepSprites[6]-[9], id = row): selects
 * the step on that row, unless it is already selected, and moves the row
 * cursor there. */
void SelectStepRow(CompanyScene *scene, CompanySprite *row) {
    s16 step;
    u8 room;
    u8 offset;

    room = gCompanyRoom;
    offset = row->id;
    { s32 top = GetCompanyListTop(scene, room); step = top + offset; }
    if (step == GetCompanyListSelection(scene, room)) {
        return;
    }
    PlaySoundEffect(scene->base.sounds[0], COMPANY_SOUND_SELECT);
    SetCompanyListSelection(scene, room, step);
    MoveDisplayObjectToObject(&scene->listSprites[ROW_CURSOR], row, 8, 4);
}
