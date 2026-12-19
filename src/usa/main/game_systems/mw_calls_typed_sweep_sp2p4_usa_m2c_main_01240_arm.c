/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructBootScene main_020284c0_usa_m2c_sweep_sp2p4_byte
#define ConstructTask target_0200138c
#define ConstructSceneObjectBase target_02028464
/* NAMES END */
#include "wwdiy/scene_manager.h"

void ConstructTask();
void ConstructSceneObjectBase();
extern int target_020c0d54;                /* the vtables of CBoot's base class */
extern int target_020c0d74;                /* CBoot's vtable */
extern int target_020c0dd0;                /* ... for its Task */

/* The constructor of CBoot (RTTI name), the scene of mode 0 the game starts
 * in: it sets up the scene globals and goes on to the title screen. Without
 * members of its own: the common scene part, then the Task at 0x38. */
void *ConstructBootScene(SceneObjectBase *scene) {
    unsigned char *object = (unsigned char *)scene;

    ConstructTask(object + 0x38);
    ConstructSceneObjectBase(object, &target_020c0d54);
    *(int **)object = &target_020c0d74;
    *(int **)(object + 0x38) = &target_020c0dd0;
    return object;
}
