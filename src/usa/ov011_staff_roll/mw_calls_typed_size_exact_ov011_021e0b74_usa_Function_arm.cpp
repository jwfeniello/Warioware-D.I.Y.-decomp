/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateStaffTarget ov011_021e0b74_usa_Function
#define SetSpriteAnimationIfChanged target_0200aa6c
#define LinearInterpolate target_0200c4b8
#define gTouchInput target_020c97d8
#define PlaySoundEffect target_02005ba4
#define GetTouchPosition target_020059b4
#define SetSpriteAnimationIndex target_0200aa2c
#define StartLoneTargetMotion target_021e1a54
#define MoveLoneTarget target_021e1c88
#define GlideLoneTargetToCenter target_021e1fd0
#define PositionStaffTargetSprites target_021e13f0
#define WasTouchPressed target_020059d8
#define SetControlVisibility target_0200ea20
#define ShowStaffScore target_021e16f4
#define AimLoneTargetAtCenter target_021e1f7c
#define SpawnTargetBurstParticles target_021e20c4
#define StartStaffExplosion target_021e18b0
#define SpawnStaffSpark target_021e17ac
/* NAMES END */
#include "wwdiy/staff_roll.h"
typedef unsigned char u8;
typedef unsigned short u16;

extern "C" {
extern u8 gTouchInput[];
void SetSpriteAnimationIfChanged(u8 *, int);
void SetSpriteAnimationIndex(u8 *, int);
int LinearInterpolate(int, int, int, int, int);
void StartLoneTargetMotion(StaffRoll *, int);
void MoveLoneTarget(StaffRoll *, int);
void GlideLoneTargetToCenter(StaffRoll *, int);
void PositionStaffTargetSprites(StaffRoll *, int, int, int);
/* Nonzero on the frame the screen is touched, probably. */
int WasTouchPressed(void *);
/* The touch position: x, y. */
u16 *GetTouchPosition(void *);
void PlaySoundEffect(u8 *, int);
/* Declared with one parameter: the retail call passes only the sprite and
 * leaves r1 as it is. */
void SetControlVisibility(MenuSprite *);
void ShowStaffScore(StaffRoll *);
void AimLoneTargetAtCenter(StaffRoll *, int);
void SpawnTargetBurstParticles(StaffRoll *, short, short, int);
void StartStaffExplosion(StaffRoll *, int, int);
void SpawnStaffSpark(StaffRoll *, int, int, int);
}

/* MenuSprite.attributes as bit fields: the OAM palette is bits 12-15. */
struct SpriteAttributes {
    u16 rest : 12;
    u16 palette : 4;
};
#define PALETTE_OF(sprite) (((SpriteAttributes *)&(sprite)->attributes)->palette)
/* targetSprites[n].image (see STAFF_SPRITES) */
#define IMAGE(n) STAFF_SPRITES(scene->targetSprites)[n].image

/* Runs target i for a frame, then handles a touch on its creature.
 *
 * Each frame: counts `frames`; while not freed, a guarded creature
 * blinks (STAFF_GUARDED_PERIOD, 30 frames closed) and a staying one turns
 * `angle`; a freed one that is leaving fades its name's palette after
 * STAFF_NAME_FADE_DELAY frames. Then by state: wait `delay`; come in from
 * start to rest in enterFrames (the lone target then starts moving);
 * stay (the creature shows its leaving animation for the last
 * STAFF_LEAVE_WARNING frames; the lone target moves, or glides to the
 * centre once freed); leave to the end position in leaveFrames, or, when
 * freed, show the plate's leaving animation.
 *
 * A touch counts on the frame it starts, up to STAFF_TOUCH_TIME into the
 * section, while the target stays, inside the creature's box (by kind,
 * around its drawn position; a guarded one also needs the touch below it
 * and its open phase, else STAFF_SOUND_GUARDED_MISS). Each hit takes one
 * of hitsLeft; the last frees the name: hides the creature, shows the
 * plate's freed animation and palette, counts the score (and streak),
 * changes the board's colour every STAFF_POINTS_PER_COLOR points and
 * allows one more reveal step, bursts the creature into particles and
 * sparks (an explosion for BIG and GUARDED). Other hits on BIG and
 * GUARDED play their hit sounds. */
extern "C" void UpdateStaffTarget(StaffRoll *scene, int i) {
    StaffTarget *target = &scene->targets[i];
    target->frames++;
    if (target->hitsLeft) {
        if (target->kind == STAFF_KIND_GUARDED && target->timer < target->stayFrames - STAFF_LEAVE_WARNING) {
            if (target->frames % STAFF_GUARDED_PERIOD < 30)
                SetSpriteAnimationIfChanged(IMAGE(i), STAFF_ANIM_CREATURE + STAFF_KIND_GUARDED);
            else
                SetSpriteAnimationIfChanged(IMAGE(i), STAFF_ANIM_GUARDED_OPEN);
        }
        if (target->state == STAFF_TARGET_STAY && target->timer < target->stayFrames - STAFF_LEAVE_WARNING) {
            target->angle += 0x400;
            if (target->angle > 0xffff)
                target->angle -= 0xffff;
        }
    } else if (target->state == STAFF_TARGET_LEAVE) {
        int fade = ++target->fadeFrames;
        if (fade > STAFF_NAME_FADE_DELAY) {
            u16 palette = (u16)((fade - STAFF_NAME_FADE_DELAY) / 2 + STAFF_NAME_PALETTE_FADE);
            if (palette > STAFF_NAME_PALETTE_LAST)
                palette = STAFF_NAME_PALETTE_LAST;
            MenuSprite *name = &scene->targetSprites[STAFF_NAME(i)];
            PALETTE_OF(name) = palette;
        }
    }

    switch (target->state) {
    case STAFF_TARGET_WAIT:
        if (++target->timer >= target->delay) {
            target->state = STAFF_TARGET_ENTER;
            target->timer = 0;
        }
        break;
    case STAFF_TARGET_ENTER: {
        int timer = ++target->timer;
        if (timer <= target->enterFrames) {
            target->x = LinearInterpolate(timer, 0, target->enterFrames, target->startX, target->restX);
            target->y = LinearInterpolate(target->timer, 0, target->enterFrames, target->startY, target->restY);
        } else {
            target->x = target->restX;
            target->y = target->restY;
            target->state = STAFF_TARGET_STAY;
            target->timer = 0;
            if (scene->targetCount == 1)
                StartLoneTargetMotion(scene, i);
        }
        break;
    }
    case STAFF_TARGET_STAY:
        if (target->hitsLeft) {
            int timer = ++target->timer;
            if (timer >= target->stayFrames - STAFF_LEAVE_WARNING)
                SetSpriteAnimationIfChanged(IMAGE(i), (short)(target->kind + STAFF_ANIM_CREATURE_LEAVING));
            if (target->timer >= target->stayFrames) {
                target->state = STAFF_TARGET_LEAVE;
                target->timer = 0;
            }
            if (scene->targetCount == 1)
                MoveLoneTarget(scene, i);
        } else {
            if (scene->targetCount == 1)
                GlideLoneTargetToCenter(scene, i);
        }
        break;
    case STAFF_TARGET_LEAVE:
        if (target->hitsLeft) {
            int timer = ++target->timer;
            if (timer > target->leaveFrames)
                target->timer = target->leaveFrames;
            if (target->timer <= target->leaveFrames) {
                target->x = LinearInterpolate(target->timer, 0, target->leaveFrames, target->restX, target->endX);
                target->y = LinearInterpolate(target->timer, 0, target->leaveFrames, target->restY, target->endY);
            }
        } else {
            SetSpriteAnimationIfChanged(IMAGE(STAFF_PLATE(i)), (short)(target->kind % 5 + STAFF_ANIM_PLATE_LEAVING));
        }
        break;
    }

    PositionStaffTargetSprites(scene, i, target->x, (short)target->y);
    if (!WasTouchPressed(gTouchInput))
        return;
    if (scene->sequence.time > STAFF_TOUCH_TIME)
        return;
    if (target->state != STAFF_TARGET_STAY)
        return;
    int creatureX, creatureY, touchX;
    MenuSprite *creature;
    touchX = *GetTouchPosition(gTouchInput);
    int touchY = GetTouchPosition(gTouchInput)[1];
    creature = &scene->targetSprites[STAFF_CREATURE(i)];
    short spriteY = scene->targetSprites[i].y, spriteX = scene->targetSprites[i].x;
    creatureX = (short)(spriteX + creature->motionX);
    creatureY = (short)(spriteY + creature->motionY);
    int dx = touchX - creatureX;
    int dy = touchY - creatureY;
    /* The touch boxes, by kind: half width and half height. */
    switch (scene->targets[i].kind) {
    case 0:
        if (dx > 10 || dx < -10 || dy > 10 || dy < -10)
            return;
        break;
    case 1:
        if (dx > 9 || dx < -9 || dy > 12 || dy < -12)
            return;
        break;
    case 2:
        if (dx > 12 || dx < -12 || dy > 8 || dy < -8)
            return;
        break;
    case 3:
        if (dx > 15 || dx < -15 || dy > 10 || dy < -10)
            return;
        break;
    case 4:
        if (dx > 12 || dx < -12 || dy > 12 || dy < -14)
            return;
        break;
    case STAFF_KIND_BIG:
        if (dx > 28 || dx < -28 || dy > 24 || dy < -16)
            return;
        break;
    case STAFF_KIND_GUARDED: {
        /* A hit needs the open phase and the touch within 16 pixels across
         * and up to 24 above the creature's base; a touch elsewhere in the
         * larger box is a miss. */
        int miss = 0;
        if (scene->targets[i].timer < scene->targets[i].stayFrames - STAFF_LEAVE_WARNING &&
            scene->targets[i].state == STAFF_TARGET_STAY) {
            int phase = scene->targets[i].frames % STAFF_GUARDED_PERIOD;
            if (phase < 45)
                miss = 1;
            if (phase > 85)
                miss = 1;
        }
        if (dx > 16)
            miss = 1;
        if (dx < -16)
            miss = 1;
        if (dy > 0)
            miss = 1;
        if (dy < -24)
            miss = 1;
        if (dx > 56 || dx < -56 || dy > 24 || dy < -32)
            return;
        if (miss) {
            PlaySoundEffect(scene->sounds[STAFF_SOUND_EFFECTS], STAFF_SOUND_GUARDED_MISS);
            return;
        }
        break;
    }
    }

    if (scene->targets[i].hitsLeft == 0)
        return;
    if (--scene->targets[i].hitsLeft <= 0) {
        scene->targets[i].hitsLeft = 0;
        SetControlVisibility(creature);
        SetSpriteAnimationIndex(IMAGE(STAFF_PLATE(i)), (short)(scene->targets[i].kind % 5 + STAFF_ANIM_PLATE_FREED));
        MenuSprite *name = &scene->targetSprites[STAFF_NAME(i)];
        PALETTE_OF(name) = STAFF_NAME_PALETTE_FREED;
        int oldScore = scene->score;
        scene->score = oldScore + 1;
        scene->streak++;
        if (scene->score > STAFF_SCORE_MAX)
            scene->score = STAFF_SCORE_MAX;
        ShowStaffScore(scene);
        if (scene->score / STAFF_POINTS_PER_COLOR != oldScore / STAFF_POINTS_PER_COLOR) {
            scene->nextColor = scene->color + 1;
            scene->colorFade = 0;
            if (scene->nextColor >= STAFF_COLORS)
                scene->nextColor = 0;
            int limit = scene->revealIndex + 1;
            scene->revealLimit = limit;
            if (limit >= STAFF_REVEALS)
                scene->revealLimit = STAFF_REVEALS;
        }
        if (scene->targetCount == 1)
            AimLoneTargetAtCenter(scene, i);
        SpawnTargetBurstParticles(scene, creatureX, creatureY, scene->targets[i].kind);
        if ((unsigned)(scene->targets[i].kind - STAFF_KIND_BIG) <= STAFF_KIND_GUARDED - STAFF_KIND_BIG)
            StartStaffExplosion(scene, scene->targetSprites[i].x,
                            scene->targetSprites[i].y);
        else
            SpawnStaffSpark(scene, scene->targetSprites[i].x,
                            scene->targetSprites[i].y, 0);
    } else if (scene->targets[i].kind == STAFF_KIND_BIG) {
        PlaySoundEffect(scene->sounds[STAFF_SOUND_EFFECTS], STAFF_SOUND_BIG_HIT);
    } else if (scene->targets[i].kind == STAFF_KIND_GUARDED) {
        PlaySoundEffect(scene->sounds[STAFF_SOUND_EFFECTS], STAFF_SOUND_GUARDED_HIT);
    }
}
