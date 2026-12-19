// Port-only changes to the game: things the cartridge does not do. Each mod
// replaces game functions (port_hook) when their overlay starts, and calls
// the game's own functions for the work. WWDIY_NOMODS=1 turns them off.
// Also here: practice mode (below); the .mio files are in mio.c, picture
// import into the graphics editor in image.c.
//
// Offsets and functions below are the ones documented in
// include/wwdiy/microgame_play.h and docs/microgame_engine.md.
#include "ds.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>

extern int port_overlay_active[128];

typedef void (*Fn1)(u32);
typedef void (*Fn2)(u32, u32);
#define CALL1(addr, a) ((Fn1)port_native(addr))(a)
#define CALL2(addr, a, b) ((Fn2)port_native(addr))(a, b)

// ---- Pause menu: a Try Again button --------------------------------------------
// ov020 (microgame play): the pause menu gets a third button next to Quit
// and Continue. It is the score screen's Try Again button; pressing it
// unpauses and starts the session over (score, level and tempo reset), as
// that button does after a game over.

#define OV_PLAY 20

// ov020 functions.
#define START_PLAY_SESSION 0x021e32fc      // StartPlaySession: builds the widgets, starts round 1
#define RESUME_PLAY 0x021e0ab8             // PLAY_STEP_RESUME's routine: unlock input, unpause
#define RESTART_PLAY_SESSION 0x021e0c7c    // PLAY_STEP_RESTART's routine
// main functions.
#define CONSTRUCT_SPRITE 0x02011718        // CSprite constructor (0x170 bytes)
#define ATTACH_SPRITES 0x020114b0          // AttachSpriteWidgetToVector
#define SET_CONTROL_VISIBILITY 0x0200ea20
#define FADE_OUT_MUSIC 0x0208c230          // ReleaseHandle_0208c230(handle, frames)
#define ACTIVATE_BUTTON 0x02037bd4         // ShowButtonStateAndPlaySound
#define START_MOTION_DELAY 0x0200f274      // StartMotionDelay(object, animation)

// ov020 data.
#define PAUSE_MENU_LAYOUTS 0x021e7a94      // 3 records: panel, continue, quit
#define SCORE_BUTTON_LAYOUTS 0x021e790c    // 2 records: retry, quit
#define PLAY_MODE 0x021a2c38               // gPlayMode
#define PLAY_STEPS 0x021e77e0              // gPlaySteps: {function, adjustment} each
#define PLAY_STEP_RESTART 5
#define PLAY_CALLBACK_ADJUST 0x70          // SCENE_CALLBACK_ADJUST
#define PLAY_MODE_SETS_TO_BOSS 10          // the pause menu hides Quit there

// MicrogamePlay offsets.
#define PLAY_CONTROL 0x38                  // the control every callback runs on
#define PLAY_CONTROL_FLAGS 0x58
#define PLAY_INPUT_LOCKED 0x80
#define PLAY_SCENE_SPRITE_PALETTE 0x24D0   // sprites[PLAY_SPRITES_SCENE].palette
#define PLAY_SCENE_SPRITE_CHARACTERS 0x24D4
#define PLAY_PAUSE_MENU 0x6684             // the pause menu's widget list
#define PLAY_PAUSE_ITEMS 0x675C            // pauseMenuItems[3], 0x170 bytes each
#define PLAY_MUSIC 0x411C8
// Widget (and widget list) offsets.
#define WIDGET_TIMER 0x0C
#define WIDGET_X 0x14
#define WIDGET_Y 0x16
#define WIDGET_RECEIVER 0x58               // the object callbacks run on
#define WIDGET_DONE 0xB4                   // callback run when its animation ends
#define WIDGET_ATTRIBUTES 0x164            // bits 12-15 the OAM palette
#define WIDGET_SIZE 0x170
// Layout record (DisplayLayout, 0x40 bytes).
#define LAYOUT_X 0x02
#define LAYOUT_Y 0x04
#define LAYOUT_PRESS 0x18                  // {function, adjustment}
#define LAYOUT_SIZE 0x40

#define BUTTON_PRESSED_ANIMATION 8
#define SPRITE_PARAM 0x200                 // StartPlaySession's last argument
#define MUSIC_FADE_FRAMES 30

// The button and its layout record. They live in the port's own memory
// (the scene object has no room for a fourth item); the game only
// ever reaches them through pointers.
static u8 retry_button[0x180] __attribute__((aligned(8)));
static u8 retry_layout[LAYOUT_SIZE] __attribute__((aligned(4)));
static void (*start_play_session)(u32 play);

// The pause menu's pressed delay ended: unpause (as Continue's ending does)
// and start the session over (as the score screen Retry's ending does),
// with the round's music faded out first.
static void retry_done(u32 play, u32 menu) {
    CALL2(RESUME_PLAY, play, menu);
    CALL2(FADE_OUT_MUSIC, play + PLAY_MUSIC, MUSIC_FADE_FRAMES);
    CALL1(RESTART_PLAY_SESSION, play);
}

// Press handler, as the score screen's Retry (PressRetryButton): input
// locked, the press played, and the pressed delay run on the pause menu
// list rather than on the button. The restart empties the pause menu, so
// it must not run while the menu is walking its buttons, only from the
// menu's own update.
static void press_retry(u32 play, u32 button) {
    typedef void (*Activate)(u32, u32, u32, int, int);
    DS8(play + PLAY_CONTROL_FLAGS) |= PLAY_INPUT_LOCKED;
    ((Activate)port_native(ACTIVATE_BUTTON))(play, button, 0, 1, 0);
    u32 menu = play + PLAY_PAUSE_MENU;
    // The game never gives the pause menu list a receiver (only the score
    // panel's list gets one), so its callbacks would run on nothing.
    DS32(menu + WIDGET_RECEIVER) = play + PLAY_CONTROL;
    DS32(menu + WIDGET_TIMER) = 0;
    CALL2(START_MOTION_DELAY, menu, BUTTON_PRESSED_ANIMATION);
    // PLAY_SET_CALLBACK(menu.done, PLAY_STEP_RESTART) with our function.
    DS32(menu + WIDGET_DONE) = (u32)(uintptr_t)retry_done;
    DS32(menu + WIDGET_DONE + 4) = DS32(PLAY_STEPS + 8 * PLAY_STEP_RESTART + 4) - PLAY_CALLBACK_ADJUST;
}

static u32 current_play;  // the live play scene (set at each session start)

static void start_play_session_with_retry(u32 play) {
    current_play = play;
    start_play_session(play);
    // The layout: Retry's look from the score screen, Continue's press
    // handler (so its adjustment is right), in the row between Quit and
    // Continue.
    memcpy(retry_layout, DSPTR(SCORE_BUTTON_LAYOUTS), LAYOUT_SIZE);
    memcpy(retry_layout + LAYOUT_PRESS, DSPTR(PAUSE_MENU_LAYOUTS + LAYOUT_SIZE + LAYOUT_PRESS), 8);
    *(u32 *)(retry_layout + LAYOUT_PRESS) = (u32)(uintptr_t)press_retry;
    // Quit and Continue move apart to make room; with only Continue shown
    // (PLAY_MODE_SETS_TO_BOSS) Retry stays hidden too.
    int shown = DS32(PLAY_MODE) != PLAY_MODE_SETS_TO_BOSS;
    u8 *items = DSPTR(play + PLAY_PAUSE_ITEMS);
    s16 *panel_x = (s16 *)(items + 0 * WIDGET_SIZE + WIDGET_X);
    s16 *continue_x = (s16 *)(items + 1 * WIDGET_SIZE + WIDGET_X);
    s16 *quit_x = (s16 *)(items + 2 * WIDGET_SIZE + WIDGET_X);
    *(s16 *)(retry_layout + LAYOUT_X) = *panel_x;
    *(s16 *)(retry_layout + LAYOUT_Y) = *(s16 *)(items + 1 * WIDGET_SIZE + WIDGET_Y);
    if (shown) {
        *quit_x -= 20;
        *continue_x += 20;
    }

    memset(retry_button, 0, sizeof retry_button);
    CALL1(CONSTRUCT_SPRITE, (u32)(uintptr_t)retry_button);
    typedef void (*Attach)(u32, u32, u32, int, u32, u32, u32, u32);
    ((Attach)port_native(ATTACH_SPRITES))(play + PLAY_PAUSE_MENU, (u32)(uintptr_t)retry_button,
                                          (u32)(uintptr_t)retry_layout, 1, play + PLAY_CONTROL,
                                          DS32(play + PLAY_SCENE_SPRITE_PALETTE),
                                          DS32(play + PLAY_SCENE_SPRITE_CHARACTERS), SPRITE_PARAM);
    // The same OAM palette as the other items (StartPlaySession's SET_PALETTE).
    u16 *attributes = (u16 *)(retry_button + WIDGET_ATTRIBUTES);
    *attributes = (u16)((*attributes & ~0xF000) | 0x9000);
    if (!shown)
        CALL2(SET_CONTROL_VISIBILITY, (u32)(uintptr_t)retry_button, 0);
}

// ---- Practice mode --------------------------------------------------------------
// During stage play (gPlayMode 2 or 10), P keeps the microgame being
// played: every following round is the same game, with no speed-up or
// boss rounds, the lives refilled and the tempo held where the player puts
// it with - and = (10 bpm a step; a faster tempo gets the game's own
// speed-up screen). P again goes back to the stage's normal order.

#define SELECT_NEXT_ROUND 0x021e4e28       // SelectNextRoundEntry(rounds)
#define PLAY_TEMPO 0x020c0b70              // gPlayTempo, bpm (120 at the start)
#define PLAY_MAX_LIVES 0x021a2c44          // gPlayMaxLives (0: lives not counted)
#define PLAY_MODE_SETS 2
#define PLAY_LIVES 0x411F4
#define PLAY_ROUNDS 0x409AC                // PlayRoundList
#define ROUNDS_SCENE 0x000
#define ROUNDS_SPEED_UP 0x004
#define ROUNDS_BOSS 0x005
#define ROUNDS_FLAG6 0x006
#define ROUNDS_SELECTED_KIND 0x80C
#define ROUNDS_SELECTED_ID 0x810
#define TEMPO_STEP 10
#define TEMPO_MIN 60
#define TEMPO_MAX 300

void port_status(const char *fmt, ...);

static void (*select_next_round)(u32 rounds);
static int practice;
static u32 practice_kind, practice_id;
static int practice_tempo, round_tempo;

static void select_next_round_practice(u32 rounds) {
    select_next_round(rounds);
    if (!practice) return;
    DS32(rounds + ROUNDS_SELECTED_KIND) = practice_kind;
    DS32(rounds + ROUNDS_SELECTED_ID) = practice_id;
    DS8(rounds + ROUNDS_BOSS) = 0;
    DS8(rounds + ROUNDS_FLAG6) = 0;
    // StepPlayOutro shows the speed-up screen (and sets the music's tempo)
    // when speedUp is set.
    DS8(rounds + ROUNDS_SPEED_UP) = practice_tempo > round_tempo;
    DS32(PLAY_TEMPO) = (u32)practice_tempo;
    round_tempo = practice_tempo;
}

static int in_stage_play(void) {
    u32 mode = DS32(PLAY_MODE);
    return port_overlay_active[OV_PLAY] && current_play && (mode == PLAY_MODE_SETS || mode == PLAY_MODE_SETS_TO_BOSS);
}

void mods_host_key(int vk) {
    if (vk == 'P') {
        if (practice) {
            practice = 0;
            port_status("Practice off: the stage goes on as normal");
            return;
        }
        if (!in_stage_play()) {
            port_status("Practice mode (P) works while playing a stage (Diamond Software, Game Blender)");
            return;
        }
        u32 rounds = current_play + PLAY_ROUNDS;
        practice_kind = DS32(rounds + ROUNDS_SELECTED_KIND);
        practice_id = DS32(rounds + ROUNDS_SELECTED_ID);
        // The round being played may itself be a boss round: no level-up after it.
        DS8(rounds + ROUNDS_BOSS) = 0;
        DS8(rounds + ROUNDS_FLAG6) = 0;
        practice_tempo = round_tempo = (int)DS32(PLAY_TEMPO);
        practice = 1;
        port_status("Practice on: this microgame repeats at %d BPM, lives refill. - / = change the speed, P stops", practice_tempo);
        return;
    }
    if (vk == VK_OEM_MINUS || vk == VK_SUBTRACT || vk == VK_OEM_PLUS || vk == VK_ADD) {
        if (!practice) return;
        int up = vk == VK_OEM_PLUS || vk == VK_ADD;
        practice_tempo += up ? TEMPO_STEP : -TEMPO_STEP;
        if (practice_tempo < TEMPO_MIN) practice_tempo = TEMPO_MIN;
        if (practice_tempo > TEMPO_MAX) practice_tempo = TEMPO_MAX;
        port_status("Practice: %d BPM from the next round", practice_tempo);
    }
}

// Between frames: keep the lives full while practising.
void mods_frame(void) {
    if (!practice) return;
    if (!port_overlay_active[OV_PLAY] || !current_play) { practice = 0; return; }
    int max = (int)DS32(PLAY_MAX_LIVES);
    if (max > 0) DS32(current_play + PLAY_LIVES) = (u32)max;
}

// ---- Installing ---------------------------------------------------------------

void image_overlay_started(u32 id);
void image_overlay_ended(u32 id);

static int mods_off(void) {
    static int off = -1;
    if (off < 0) off = getenv("WWDIY_NOMODS") != 0;
    return off;
}

void mods_overlay_started(u32 id) {
    if (mods_off()) return;
    image_overlay_started(id);
    if (id == OV_PLAY) {
        current_play = 0;
        practice = 0;
        void *orig = port_hook(MOD_OVERLAY + OV_PLAY, START_PLAY_SESSION, (void *)start_play_session_with_retry);
        if (orig) start_play_session = (void (*)(u32))orig;
        else port_log("mods: StartPlaySession is not native; no Retry in the pause menu");
        orig = port_hook(MOD_OVERLAY + OV_PLAY, SELECT_NEXT_ROUND, (void *)select_next_round_practice);
        if (orig) select_next_round = (void (*)(u32))orig;
        else port_log("mods: SelectNextRoundEntry is not native; no practice mode");
    }
}

void mods_overlay_ended(u32 id) {
    image_overlay_ended(id);
    if (id == OV_PLAY) {
        current_play = 0;
        practice = 0;
    }
}
