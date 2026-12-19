/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetOrbulonRocketAnimation ov024_021ef6ec_usa_m2c_context_tables_sweep_sp2p4_array0
/* NAMES END */
#include "wwdiy/orbulon_stage.h"

/* The cell animation (enum OrbulonSubAnimation) of the rocket with `lives`
 * stages in `pose`, or -1 without stages. The last stage has its standing
 * picture apart from the other poses. */
short GetOrbulonRocketAnimation(int stage, int lives, int pose) {
    short animation;

    if (lives <= 0)
        return ORBULON_NO_PICTURE;
    if (lives > STAGE_MAX_LIVES)
        return ORBULON_NO_PICTURE;
    if (lives == 1) {
        if (pose == ORBULON_POSE_STANDS)
            animation = ORBULON_PART_PINK;
        else
            animation = pose + ORBULON_SUB_ROCKET_1 - 1;
        return animation;
    }
    return (short)(pose + gOrbulonRocketAnimations[lives - 1]);
}
