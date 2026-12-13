/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateCompanyRoomSprites ov004_021e38d4_usa_hybrid
/* NAMES END */
typedef unsigned int u32;
#include "wwdiy/company.h"

typedef _Bool bool;

void target_021e396c(CompanyScene *, CompanySprite *, CompanySprite *);

/* Per-frame update of the room's two animated sprites (func_021e396c with
 * a pair of the room's sprites): the lobby, the job room, the class room
 * and the dojo; nothing for the other rooms. */
void UpdateCompanyRoomSprites(CompanyScene *scene, u32 room) {
    switch (room) {
    case COMPANY_ROOM_LOBBY:
        target_021e396c(scene, &scene->lobbySprites[0], &scene->lobbySprites[2]);
        return;
    case COMPANY_ROOM_CLASS:
        target_021e396c(scene, &scene->classSprites[2], &scene->classSprites[3]);
        return;
    case COMPANY_ROOM_JOBS:
        target_021e396c(scene, &scene->jobSprites[1], &scene->jobSprites[3]);
        return;
    case COMPANY_ROOM_DOJO:
        target_021e396c(scene, &scene->dojoSprites[67], &scene->dojoSprites[70]);
        return;
    case COMPANY_ROOM_PROBLEM:
        return;
    case COMPANY_ROOM_HINT:
        return;
    case COMPANY_ROOM_RESULT:
        return;
    case COMPANY_ROOM_9:
        return;
    default:
        return;
    }
}
