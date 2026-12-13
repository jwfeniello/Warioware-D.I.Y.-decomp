/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectStepRow ov004_021e7734_usa_game_expression
#define MoveSpriteToObjectPos target_0200f144
#define SetCompanyListSelection target_021ea444
#define GetCompanyListTop target_021ea4b8
#define GetCompanyListSelection target_021ea560
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/company.h"
typedef int s32;
typedef short s16;
typedef unsigned char u8;

/* listSprites[13]: the cursor on the selected row. */
#define ROW_CURSOR 13

void MoveSpriteToObjectPos(CompanySprite *sprite, CompanySprite *target, s32, s32);
void SetCompanyListSelection(CompanyScene *scene, s32 room, s32 selection);
extern u8 gCompanyRoom;
s32 GetCompanyListTop(CompanyScene *, u8);
s32 GetCompanyListSelection(CompanyScene *, u8);
void PlaySoundEffect(void *sound, s32 id);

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
    MoveSpriteToObjectPos(&scene->listSprites[ROW_CURSOR], row, 8, 4);
}
