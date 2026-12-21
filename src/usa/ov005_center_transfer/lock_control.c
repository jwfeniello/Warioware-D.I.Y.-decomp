#include "wwdiy/center_exchange.h"

/* Locks a control against touches; what flag 0x20 is is not known. */
void LockControl(CenterScene *scene, MenuSprite *control) {
    control->flags &= ~0x20;
    control->flags |= SCENE_CONTROL_LOCKED;
}
