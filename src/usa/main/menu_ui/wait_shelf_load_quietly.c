#include "wwdiy/menu_ui.h"
#include "wwdiy/save.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"

typedef struct { unsigned int word[2]; } CallbackWords;
extern int gNoCallback;

/* A step of the button list: waits for a load into the work buffer to end,
 * then takes itself off. */
void WaitShelfLoadQuietly(Shelf *shelf) {
    if (UpdateSaveLoad(&gSaveManager, &gSaveWorkBuffer) == 0) {
        return;
    }
    *(CallbackWords *)&shelf->buttonList.step = *(const CallbackWords *)&gNoCallback;
}
