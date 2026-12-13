/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GlideLoneTargetToCenter ov011_021e1fd0_usa_m2c_records_sweep_sp2p4_natural_s
/* NAMES END */
#include "wwdiy/staff_roll.h"

/* Moves the freed lone target i toward the centre (STAFF_CENTER_X,
 * STAFF_CENTER_Y) by the velocity SetSceneCenteringVelocity set, stopping
 * each axis once it gets there; the name's position and rest position
 * follow. */
void GlideLoneTargetToCenter(StaffRoll *scene, int i) {
    StaffTarget *target;

    scene->lone.x += scene->lone.vx;
    target = &scene->targets[i];
    if (scene->lone.vx < 0 && scene->lone.x < STAFF_FX(STAFF_CENTER_X)) {
        scene->lone.x = STAFF_FX(STAFF_CENTER_X);
        scene->lone.vx = 0;
    }
    if (scene->lone.vx > 0 && scene->lone.x > STAFF_FX(STAFF_CENTER_X)) {
        scene->lone.x = STAFF_FX(STAFF_CENTER_X);
        scene->lone.vx = 0;
    }
    scene->lone.y += scene->lone.vy;
    if (scene->lone.vy < 0 && scene->lone.y < STAFF_FX(STAFF_CENTER_Y)) {
        scene->lone.y = STAFF_FX(STAFF_CENTER_Y);
        scene->lone.vy = 0;
    }
    if (scene->lone.vy > 0 && scene->lone.y > STAFF_FX(STAFF_CENTER_Y)) {
        scene->lone.y = STAFF_FX(STAFF_CENTER_Y);
        scene->lone.vy = 0;
    }
    target->x = scene->lone.x >> 12;
    target->y = scene->lone.y >> 12;
    target->restX = target->x;
    target->restY = target->y;
}
