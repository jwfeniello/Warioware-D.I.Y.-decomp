/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateStaffRoll ov011_021deca4_usa_Function
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIfChanged target_0200aa6c
#define SetSpriteAnimationIndex target_0200aa2c
#define GetTouchPosition target_020059b4
#define LowerHangingFigure target_021e26e8
#define DisplayTwoLineSceneMessage target_021e14fc
#define RaiseHangingFigure target_021e2aa8
#define gTouchInput target_020c97d8
#define SpawnStaffPenTrail target_021e19d8
#define SetupStaffSection target_021e06b8
#define LoadScreenTilemap target_02009380
#define AdvanceStepSequence target_02001c50
#define PlaySoundEffect target_02005ba4
#define StopSoundEffect target_02005bb0
#define NNS_SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
#define UpdateFallingSceneParticles target_021e24f4
#define UpdateHangingFigure target_021e2804
#define UpdateStaffBoard target_021e2b54
#define SendStaffTargetsAway target_021e14b8
#define UpdateStaffTarget target_021e0b74
#define InterpolateQuadraticOut target_0200c558
#define LinearInterpolate target_0200c4b8
#define GetPaletteIndexForTarget target_02007eb0
#define LoadPaletteFileToBuffer target_02007a6c
#define StopMusic target_02005f8c
#define StartDisplayFade target_02012198
#define UpdateStaffBurstParticles target_021e22f8
#define UpdateStaffExplosions target_021e18fc
#define gSaveManagerHigh target_021cad24
#define str_StaffCopyRights_Nintendo_NSCR target_021e635c
#define str_StaffrollB_NCLR target_021e637c
#define gSound target_020ca010
#define gMainBg1 target_021a0ae4
#define gScreens target_020c94f4
#define gPalettes target_021a0a6c
/* NAMES END */
#include "wwdiy/staff_roll.h"
typedef unsigned short u16;
typedef unsigned char u8;

/* The touch state GetTouchPosition returns. */
struct TouchPosition {
    u16 x;
    u16 y;
    u16 touching;                  /* nonzero while the screen is touched */
};

extern "C" {
void AdvanceStepSequence(StaffSequence *, int);
TouchPosition *GetTouchPosition(u8 *);
void SpawnStaffPenTrail(StaffRoll *, int, int);
void PlaySoundEffect(u8 *, int);
void StopSoundEffect(u8 *, int);
void NNS_SndPlayerSetTrackPan(u8 *, int, int);
void NNS_SndPlayerSetTrackPitch(u8 *, int, int);
void UpdateFallingSceneParticles(StaffRoll *);
void UpdateHangingFigure(StaffRoll *);
void UpdateStaffBoard(StaffRoll *);
void LowerHangingFigure(StaffRoll *);
void SetControlVisibility(void *, int);
void SetSpriteAnimationIfChanged(u8 *, int);
void SetSpriteAnimationIndex(u8 *, int);
void DisplayTwoLineSceneMessage(StaffRoll *, int);
void RaiseHangingFigure(StaffRoll *);
/* func_ov011_021e06b8 (not matched yet): sets section `section` up: draws
 * its names into the name sprites, picks a formation and starts the
 * targets. */
void SetupStaffSection(StaffRoll *, int section);
void SendStaffTargetsAway(StaffRoll *);
void UpdateStaffTarget(StaffRoll *, int);
void LoadScreenTilemap(BgLayer *, u8 *, int, int);
int InterpolateQuadraticOut(int, int, int, int, int);
int LinearInterpolate(int, int, int, int, int);
int GetPaletteIndexForTarget(int);
void LoadPaletteFileToBuffer(PaletteBuffer *, u8 *, int, int, int);
void StopMusic(u8 *, int);
void StartDisplayFade(void *, int, int, int, int);
void UpdateStaffBurstParticles(StaffRoll *);
void UpdateStaffExplosions(StaffRoll *);

extern u8 gTouchInput[];
extern u8 gSaveRecord2000[];
extern u8 gSaveManagerHigh[];
/* str_StaffCopyRights_IS_NSCR "StaffCopyRights_IS.NSCR",
 * 021e635c "StaffCopyRights_Nintendo.NSCR", 021e637c "StaffrollB.NCLR". */
extern u8 target_021e6344[];
extern u8 str_StaffCopyRights_Nintendo_NSCR[];
extern u8 str_StaffrollB_NCLR[];
extern u8 gSound[];   /* data_020ca010, the sound manager */
}

/* A control's virtual slot 3: its update, given the frame time. */
struct UpdatableControl {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void Update(int frameTime);
};
#define UPDATE(control) ((UpdatableControl *)(control))->Update(STAFF_FRAME_TIME(scene))
#define NEXT_STEP() AdvanceStepSequence(&scene->sequence, STAFF_FRAME_TIME(scene))
#define TIME scene->sequence.time
#define BOARD scene->stageSprites[STAFF_STAGE_BOARD]
#define BOARD_LEFT scene->stageSprites[STAFF_STAGE_BOARD_LEFT]
#define BOARD_RIGHT scene->stageSprites[STAFF_STAGE_BOARD_RIGHT]
#define HANGER_ATTRIBUTES(n) scene->stageSprites[n].attributes

/* Eases the speed down by `step` to at least `min`. */
#define Decay(scene, step, min) do { int s_ = scene->speed - (step); scene->speed = s_; if (s_ < (min)) scene->speed = (min); } while (0)

/* The pen sound: pan by x, pitch by y (higher up, higher pitch). */
#define PAN_MIN (-128)
#define PAN_MAX 127
#define PITCH_MIN (-0x8000)
#define PITCH_MAX 0x7FFF
/* Palettes of the sub BG palette 13 in StaffrollB.NCLR during the last
 * line, by the ending sprite's y. */
#define ENDING_PALETTE_SLOT 13
#define ENDING_PALETTE_BYTES 0x20

/* The staff roll's update (slot 5 of its vtable). While paused it only
 * updates the pause button, the pause menu and the fade. Otherwise:
 * the touch pen leaves a trail (with a sprite between this and the last
 * frame's point) and plays the pen sound, panned and pitched by the
 * touch; the falling sprites, the hanging figure and the board run; then
 * the sequence step (enum StaffRollStep):
 *   0 waits for the intro, lowers the hanging figure;
 *   1 opens the board; 2 shows the section's role on it;
 *   3 lifts the figure and sets the section up;
 *   4 runs the targets (the speed rises while all names are freed), ends
 *     them after STAFF_TOUCH_TIME, and after STAFF_SECTION_TIME goes to
 *     the next section: to step 1, or straight on to 4 for a section
 *     without a role; after the last one to 5 (a name that escaped
 *     clears the perfect flag);
 *   5 the board again with "Thanks for watching" or, for a perfect run,
 *     "Perfect! Congratulations!" (and the save unlock);
 *   6 scrolls sub BG3 up; 7 "Keep on playing!" while the ending sprite
 *     moves and the sub BG palette changes;
 *   8 fades the music and the screens out, then STAFF_STEP_EXIT leaves.
 * Then the particles and explosions run and the scene's control updates. */
extern "C" void UpdateStaffRoll(StaffRoll *scene)
{
    if (scene->paused != 0) {
        UPDATE(&scene->pauseList);
        UPDATE(&scene->pauseButtonList);
        UPDATE(&scene->fade);
    } else {

    NEXT_STEP();
    scene->unknown14968 = 0;
    int down = GetTouchPosition(gTouchInput)->touching != 0;
    if (down) {
        u16 x = GetTouchPosition(gTouchInput)->x;
        u16 y = GetTouchPosition(gTouchInput)->y;
        SpawnStaffPenTrail(scene, (short)x, (short)y);
        if (scene->touchX != -1) {
            int midX = (int)(x + scene->touchX) / 2;
            int midY = (int)(y + scene->touchY) / 2;
            SpawnStaffPenTrail(scene, (short)midX, (short)midY);
        } else {
            PlaySoundEffect(scene->sounds[STAFF_SOUND_PEN_HANDLE], STAFF_SOUND_PEN);
        }
        int pan = (int)x - STAFF_PAN_CENTER;
        if (pan < PAN_MIN)
            pan = PAN_MIN;
        if (pan > PAN_MAX)
            pan = PAN_MAX;
        NNS_SndPlayerSetTrackPan(scene->sounds[STAFF_SOUND_PEN_HANDLE], STAFF_SOUND_FULL_TRACKS, pan);
        int pitch = -(int)(y - STAFF_PITCH_CENTER_Y) * 8;
        if (pitch < PITCH_MIN)
            pitch = PITCH_MIN;
        if (pitch > PITCH_MAX)
            pitch = PITCH_MAX;
        NNS_SndPlayerSetTrackPitch(scene->sounds[STAFF_SOUND_PEN_HANDLE], STAFF_SOUND_FULL_TRACKS, pitch);
        scene->touchX = x;
        scene->touchY = y;
    } else {
        if (scene->touchX != -1)
            StopSoundEffect(scene->sounds[STAFF_SOUND_PEN_HANDLE], STAFF_SOUND_STOP);
        scene->touchX = -1;
        scene->touchY = -1;
    }

    UpdateFallingSceneParticles(scene);
    UpdateHangingFigure(scene);
    UpdateStaffBoard(scene);

    switch (scene->sequence.step) {
    case STAFF_ROLL_INTRO:
        if (TIME >= STAFF_INTRO_TIME) {
            LowerHangingFigure(scene);
            scene->sequence.next = STAFF_ROLL_OPEN_BOARD;
            NEXT_STEP();
        }
        break;
    case STAFF_ROLL_OPEN_BOARD:
        Decay(scene, STAFF_SPEED_EASE, STAFF_SPEED_NORMAL);
        if (TIME >= STAFF_BOARD_TIME) {
            SetControlVisibility(&BOARD, 1);
            SetSpriteAnimationIfChanged(BOARD.image, STAFF_ANIM_BOARD_OPEN);
            SetControlVisibility(&BOARD_LEFT, 1);
            SetSpriteAnimationIndex(BOARD_LEFT.image, STAFF_ANIM_BOARD_SIDE);
            SetControlVisibility(&BOARD_RIGHT, 1);
            SetSpriteAnimationIndex(BOARD_RIGHT.image, STAFF_ANIM_BOARD_SIDE);
            scene->sequence.next = STAFF_ROLL_SHOW_ROLE;
            NEXT_STEP();
        }
        break;
    case STAFF_ROLL_SHOW_ROLE:
        Decay(scene, STAFF_SPEED_EASE, STAFF_SPEED_NORMAL);
        if (TIME >= STAFF_ROLE_TIME) {
            DisplayTwoLineSceneMessage(scene, gStaffSections[scene->section].role + STAFF_MSG_ROLES);
            SetSpriteAnimationIndex(BOARD.image, STAFF_ANIM_BOARD);
            SetControlVisibility(&BOARD_LEFT, 0);
            SetControlVisibility(&BOARD_RIGHT, 0);
            scene->sequence.next = STAFF_ROLL_START_SECTION;
            NEXT_STEP();
        }
        break;
    case STAFF_ROLL_START_SECTION:
        Decay(scene, STAFF_SPEED_EASE, STAFF_SPEED_NORMAL);
        if (TIME >= STAFF_TARGETS_TIME) {
            RaiseHangingFigure(scene);
            SetupStaffSection(scene, scene->section);
            scene->sequence.next = STAFF_ROLL_SECTION;
            NEXT_STEP();
        }
        break;
    case STAFF_ROLL_SECTION: {
        if (TIME > STAFF_TOUCH_TIME)
            SendStaffTargetsAway(scene);
        int allFreed = 1;
        int i;
        if (scene->targetCount == 0)
            allFreed = 0;
        for (i = 0; i < scene->targetCount; i++) {
            UpdateStaffTarget(scene, i);
            if (STAFF_ELEMENT(scene, targets, i)->targets[0].hitsLeft != 0)
                allFreed = 0;
        }
        if (allFreed) {
            int speed = scene->speed + STAFF_SPEED_RISE;
            scene->speed = speed;
            if (speed > STAFF_SPEED_MAX)
                scene->speed = STAFF_SPEED_MAX;
        } else {
            Decay(scene, STAFF_SPEED_EASE, STAFF_SPEED_NORMAL);
        }
        if (TIME < STAFF_SECTION_TIME)
            break;
        for (i = 0; i < scene->targetCount; i++) {
            if (STAFF_ELEMENT(scene, targets, i)->targets[0].hitsLeft != 0) {
                scene->streak = 0;
                scene->perfect = 0;
            }
        }
        scene->section = scene->section + 1;
        for (i = 0; i < STAFF_TARGETS; i++) {
            SetControlVisibility(&scene->targetSprites[STAFF_CREATURE(i)], 0);
            SetControlVisibility(&scene->targetSprites[STAFF_PLATE(i)], 0);
            SetControlVisibility(&scene->targetSprites[STAFF_NAME(i)], 0);
        }
        int section = scene->section;
        if (section >= STAFF_SECTIONS) {
            /* the hanging figure's main-screen sprites: OAM priority 1 */
            HANGER_ATTRIBUTES(STAFF_STAGE_HANGER_MAIN) =
                (HANGER_ATTRIBUTES(STAFF_STAGE_HANGER_MAIN) & ~SCENE_SPRITE_PRIORITY_MASK) | (1 << SCENE_SPRITE_PRIORITY_SHIFT);
            HANGER_ATTRIBUTES(STAFF_STAGE_HANGER_HIT_MAIN) =
                (HANGER_ATTRIBUTES(STAFF_STAGE_HANGER_HIT_MAIN) & ~SCENE_SPRITE_PRIORITY_MASK) | (1 << SCENE_SPRITE_PRIORITY_SHIFT);
            LoadScreenTilemap(&gMainBg1, target_021e6344, 0, 0);
            LowerHangingFigure(scene);
            scene->endingStep = STAFF_ENDING_WAIT;
            scene->sequence.next = STAFF_ROLL_THANKS;
            NEXT_STEP();
        } else if (gStaffSections[section].role == STAFF_NO_ROLE) {
            SetupStaffSection(scene, section);
            scene->sequence.next = STAFF_ROLL_SECTION;
            NEXT_STEP();
        } else {
            LowerHangingFigure(scene);
            scene->sequence.next = STAFF_ROLL_OPEN_BOARD;
            NEXT_STEP();
        }
        break;
    }
    case STAFF_ROLL_THANKS:
        Decay(scene, STAFF_SPEED_EASE_ENDING, STAFF_SPEED_ENDING);
        if (scene->endingStep == STAFF_ENDING_WAIT && TIME > STAFF_BOARD_TIME) {
            SetControlVisibility(&BOARD, 1);
            SetSpriteAnimationIfChanged(BOARD.image, STAFF_ANIM_BOARD_OPEN);
            SetControlVisibility(&BOARD_LEFT, 1);
            SetSpriteAnimationIfChanged(BOARD_LEFT.image, STAFF_ANIM_BOARD_SIDE);
            SetControlVisibility(&BOARD_RIGHT, 1);
            SetSpriteAnimationIfChanged(BOARD_RIGHT.image, STAFF_ANIM_BOARD_SIDE);
            scene->endingStep = STAFF_ENDING_BOARD_OPEN;
        }
        if (scene->endingStep == STAFF_ENDING_BOARD_OPEN && TIME > STAFF_MESSAGE_TIME) {
            if (scene->perfect != 0) {
                DisplayTwoLineSceneMessage(scene, STAFF_MSG_PERFECT);
                if (gSaveRecord2000[STAFF_SAVE_PERFECT_UNLOCK] == 0) {
                    gSaveRecord2000[STAFF_SAVE_PERFECT_UNLOCK] = 1;
                    gSaveManagerHigh[STAFF_SAVE_HIGH_DIRTY] = 1;
                }
            } else {
                DisplayTwoLineSceneMessage(scene, STAFF_MSG_THANKS);
            }
            SetSpriteAnimationIndex(BOARD.image, STAFF_ANIM_BOARD);
            SetControlVisibility(&BOARD_LEFT, 0);
            SetControlVisibility(&BOARD_RIGHT, 0);
            scene->endingStep = STAFF_ENDING_MESSAGE;
        }
        if (scene->endingStep == STAFF_ENDING_MESSAGE && TIME > STAFF_CLOSE_BOARD_TIME) {
            RaiseHangingFigure(scene);
            scene->endingStep = STAFF_ENDING_BOARD_CLOSED;
        }
        if (TIME > STAFF_SECTION_TIME) {
            scene->sequence.next = STAFF_ROLL_EARTH;
            NEXT_STEP();
        }
        break;
    case STAFF_ROLL_EARTH: {
        Decay(scene, STAFF_SPEED_EASE_ENDING, STAFF_SPEED_ENDING);
        int scroll = InterpolateQuadraticOut(TIME >> 12, 1, 240, STAFF_FX(48), 0);
        scene->earthScroll = scroll;
        gScreens[SCREEN_SUB].bgScroll[3][1] = scroll >> 12;
        if (TIME > STAFF_ENDING_SKY_TIME) {
            LowerHangingFigure(scene);
            scene->endingStep = STAFF_ENDING_WAIT;
            LoadScreenTilemap(&gMainBg1, str_StaffCopyRights_Nintendo_NSCR, 0, 0);
            scene->sequence.next = STAFF_ROLL_KEEP_PLAYING;
            NEXT_STEP();
        }
        break;
    }
    case STAFF_ROLL_KEEP_PLAYING: {
        Decay(scene, STAFF_SPEED_EASE_ENDING, STAFF_SPEED_ENDING);
        int y = LinearInterpolate(TIME >> 12, 1, 240, STAFF_FX(31), STAFF_FX(35));
        scene->stageSprites[STAFF_STAGE_ENDING].y = y >> 12;
        int palette = 13;
        if (y >= STAFF_FX(34))
            palette = 11;
        else if (y >= STAFF_FX(32))
            palette = 12;
        int buffer = GetPaletteIndexForTarget(GRAPHICS_SUB_ENGINE | GRAPHICS_BG);
        LoadPaletteFileToBuffer(&gPalettes[buffer], str_StaffrollB_NCLR,
                                 ENDING_PALETTE_SLOT * ENDING_PALETTE_BYTES, palette << 5, ENDING_PALETTE_BYTES);
        if (scene->endingStep == STAFF_ENDING_WAIT && TIME > STAFF_BOARD_TIME) {
            SetControlVisibility(&BOARD, 1);
            SetSpriteAnimationIfChanged(BOARD.image, STAFF_ANIM_BOARD_OPEN);
            SetControlVisibility(&BOARD_LEFT, 1);
            SetSpriteAnimationIfChanged(BOARD_LEFT.image, STAFF_ANIM_BOARD_SIDE);
            SetControlVisibility(&BOARD_RIGHT, 1);
            SetSpriteAnimationIfChanged(BOARD_RIGHT.image, STAFF_ANIM_BOARD_SIDE);
            scene->endingStep = STAFF_ENDING_BOARD_OPEN;
        }
        if (scene->endingStep == STAFF_ENDING_BOARD_OPEN && TIME > STAFF_MESSAGE_TIME) {
            DisplayTwoLineSceneMessage(scene, STAFF_MSG_KEEP_PLAYING);
            SetSpriteAnimationIndex(BOARD.image, STAFF_ANIM_BOARD);
            SetControlVisibility(&BOARD_LEFT, 0);
            SetControlVisibility(&BOARD_RIGHT, 0);
            scene->endingStep = STAFF_ENDING_MESSAGE;
        }
        if (scene->endingStep == STAFF_ENDING_MESSAGE && TIME > STAFF_CLOSE_BOARD_TIME) {
            RaiseHangingFigure(scene);
            scene->endingStep = STAFF_ENDING_BOARD_CLOSED;
        }
        if (TIME > STAFF_SECTION_TIME) {
            scene->sequence.next = STAFF_ROLL_FADE_OUT;
            NEXT_STEP();
        }
        break;
    }
    case STAFF_ROLL_DONE:
        break;
    case STAFF_ROLL_FADE_OUT:
        if (TIME > STAFF_FADE_OUT_TIME) {
            StopMusic(gSound, 16);
            StartDisplayFade(&scene->fade, SCENE_FADE_OUT, STAFF_FADE_COLOR, 1, 1);
            SceneCallback step;
            step.function = gStaffSteps[STAFF_STEP_EXIT].function;
            step.adjust = gStaffSteps[STAFF_STEP_EXIT].adjust - SCENE_CALLBACK_ADJUST;
            scene->fade.done = step;
            scene->sequence.next = STAFF_ROLL_DONE;
            NEXT_STEP();
        }
        break;
    }

    UpdateStaffBurstParticles(scene);
    UpdateStaffExplosions(scene);
    UPDATE(&scene->base.control);
    }
}
