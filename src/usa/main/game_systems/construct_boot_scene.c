#include "wwdiy/scene_manager.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_system.h"

extern int ConstructBootScene_data_020c0d54;                /* the vtables of CBoot's base class */
extern int gBootSceneVtable;                /* CBoot's vtable */
extern int vtable_CBoot;                /* ... for its Task */

/* The constructor of CBoot (RTTI name), the scene of mode 0 the game starts
 * in: it sets up the scene globals and goes on to the title screen. Without
 * members of its own: the common scene part, then the Task at 0x38. */
void *ConstructBootScene(SceneObjectBase *scene) {
    unsigned char *object = (unsigned char *)scene;

    ConstructTask(object + 0x38);
    ConstructSceneObjectBase(object, &ConstructBootScene_data_020c0d54);
    *(int **)object = &gBootSceneVtable;
    *(int **)(object + 0x38) = &vtable_CBoot;
    return object;
}
