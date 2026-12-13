/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMicrogameRuntime_01ff9bc0 itcm_01ff9bc0_usa_m2c_sweep_sp2p4_byte_s
#define ConstructMicrogameRandom target_01ff8000
#define ConstructTempoTiming target_020346c0
#define ConstructArrayElements target_020b5f70
#define ConstructMicrogameObject target_01ff90cc
#define DestructMicrogameObject target_01ff90e0
/* NAMES END */
#include "wwdiy/microgame_engine.h"

void ConstructMicrogameRandom(RandomState *random, int seed);
void ConstructTempoTiming(int *timing);
void ConstructArrayElements(void *array, int count, int size, void *construct, void *destruct);
/* The MicrogameObject constructor and (empty) destructor. */
extern int ConstructMicrogameObject;
extern int DestructMicrogameObject;

/* Constructor of MicrogameRuntime: builds the tempo timing block, the 15
 * objects and the random generator, then sets the defaults: no game or
 * display yet, tempo 120 and no step counted (beat and firstBeat -1). */
MicrogameRuntime *ConstructMicrogameRuntime_01ff9bc0(MicrogameRuntime *runtime) {
    int slot;

    ConstructTempoTiming(runtime->clock);
    ConstructArrayElements(runtime->objects, MICROGAME_OBJECTS, sizeof(MicrogameObject),
                           &ConstructMicrogameObject, &DestructMicrogameObject);
    ConstructMicrogameRandom(&runtime->random, 0);
    slot = 0;
    runtime->game = 0;
    runtime->display = 0;
    runtime->untimed = 0;
    runtime->paused = 0;
    runtime->wasFrozen = 0;
    runtime->frozen = 0;
    runtime->screenTouched = 0;
    runtime->onceEffectPlayed = 0;
    runtime->time = 0;
    runtime->timeAfterResult = 0;
    runtime->tickRemainder = 0;
    *(int *)runtime->reserved38 = 0;  /* an int that the engine only clears */
    runtime->tempo = MICROGAME_DEFAULT_TEMPO;
    runtime->won = 0;
    runtime->lost = 0;
    runtime->wonThisTick = 0;
    runtime->lostThisTick = 0;
    runtime->flipX = 0;
    runtime->flipY = 0;
    runtime->beat = -1;
    runtime->firstBeat = -1;
    runtime->sounds.count = 0;
    do {
        runtime->sounds.soundIds[slot] = 0;
        runtime->sounds.x[slot] = 0;
        slot += 1;
    } while (slot < MICROGAME_SOUND_SLOTS);
    return runtime;
}
