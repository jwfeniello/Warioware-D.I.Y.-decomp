/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructDisplaySettings main_02003b3c_usa_call
#define SetBg0Control main_02004b64_usa_call
#define SetBg1Control main_02004b98_usa_call
#define SetBg2ControlText main_02004bcc_usa_call
#define SetBg3ControlAffine main_02004bf8_usa_call
#define SetBg2ControlAffine main_02004c24_usa_call
#define SetBg3ControlExtended main_02004c50_usa_call
#define SetSubBg0Control main_02004c7c_usa_call
#define SetSubBg1Control main_02004cb0_usa_call
#define SetSubBg2ControlText main_02004ce4_usa_call
#define SetSubBg3ControlAffine main_02004d10_usa_call
#define SetSubBg2ControlAffine main_02004d3c_usa_call
#define SetSubBg3ControlExtended main_02004d68_usa_call
#define ConstructGlobalKeyInput main_02004de0_usa_call
#define SetKeyRepeat main_02004f40_usa
#define SetDefaultKeyRepeat main_02004f4c_usa
#define CopyTouchSample main_02004fdc_usa
#define InitTouchInput main_02005024_usa_call
#define EndTouchInput main_0200506c_usa_call
#define WasTouchPressed main_020059d8_usa
#define WasTouchReleased main_020059e0_usa
#define StartTouchSampling main_02005a70_usa_call
#define StopTouchSampling main_02005ab4_usa_call
#define StopTouchPlayback main_02005b48_usa
#define TP_WaitBusy target_0209b048
#define TP_CheckError target_0209b060
#define ResetScreenSettings target_02003b50
#define ConstructKeyInput target_02004df4
#define TP_Init target_0209a95c
#define TP_GetUserInfo target_0209a9d4
#define TP_SetCalibrateParam target_0209aa68
#define TP_RequestAutoSamplingStartAsync target_0209ab90
#define TP_RequestAutoSamplingStopAsync target_0209ac90
/* NAMES END */
#include "wwdiy/key_input.h"
#include "wwdiy/system_small.h"

void ResetScreenSettings(DisplaySettings *settings);
void ConstructKeyInput(KeyInput *input);
void target_02005a70(TouchInput *touch);       /* StartTouchSampling, below */

/* The static constructor of gScreens: the display settings in their start
 * state. */
DisplaySettings *ConstructDisplaySettings(DisplaySettings *settings)
{
  ResetScreenSettings(settings);
  return settings;
}

/* ---- The BG control registers -----------------------------------------
 * ApplyDisplaySettings sets each BG up with one of these. `size` is the
 * screen size (0-3), `screenBase` and `charBase` say where its map and its
 * tiles are. Text BGs have `colorMode` (0 16 palettes of 16 colours, 1 one of
 * 256); BG0 and BG1 choose an extended palette slot; affine and bitmap BGs
 * choose whether they `wrap` outside their area. The BG's priority and mosaic
 * bits stay as they are. */
#define REG_BG0CNT (*(unsigned short *)0x04000008)
#define REG_BG1CNT (*(unsigned short *)0x0400000A)
#define REG_BG2CNT (*(unsigned short *)0x0400000C)
#define REG_BG3CNT (*(unsigned short *)0x0400000E)
#define REG_SUB_BG0CNT (*(unsigned short *)0x04001008)
#define REG_SUB_BG1CNT (*(unsigned short *)0x0400100A)
#define REG_SUB_BG2CNT (*(unsigned short *)0x0400100C)
#define REG_SUB_BG3CNT (*(unsigned short *)0x0400100E)
#define BG_KEEP_BITS 0x43              /* priority (bits 0-1) and mosaic (bit 6) */
#define BG_CHAR_BASE(block) ((block) << 2)
#define BG_COLOR_MODE(mode) ((mode) << 7)
#define BG_SCREEN_BASE(block) ((block) << 8)
#define BG_BIT13(value) ((value) << 13)  /* the palette slot, or wrap */
#define BG_SIZE(size) ((size) << 14)

/* The main engine's BGs, as text (BG0-BG2)... */
void SetBg0Control(int size, int colorMode, int screenBase, int charBase, int paletteSlot)
{
  REG_BG0CNT = REG_BG0CNT & BG_KEEP_BITS | BG_SIZE(size) | BG_COLOR_MODE(colorMode) |
               BG_SCREEN_BASE(screenBase) | BG_CHAR_BASE(charBase) | BG_BIT13(paletteSlot);
}

/* BG1 the same. */
void SetBg1Control(int size, int colorMode, int screenBase, int charBase, int paletteSlot)
{
  REG_BG1CNT = REG_BG1CNT & BG_KEEP_BITS | BG_SIZE(size) | BG_COLOR_MODE(colorMode) |
               BG_SCREEN_BASE(screenBase) | BG_CHAR_BASE(charBase) | BG_BIT13(paletteSlot);
}

/* BG2 has no choice of palette slot. */
void SetBg2ControlText(int size, int colorMode, int screenBase, int charBase)
{
  REG_BG2CNT = REG_BG2CNT & BG_KEEP_BITS | BG_SIZE(size) | BG_COLOR_MODE(colorMode) |
               BG_SCREEN_BASE(screenBase) | BG_CHAR_BASE(charBase);
}

/* ... as affine (rotated and scaled) BGs ... */
void SetBg3ControlAffine(int size, int wrap, int screenBase, int charBase)
{
  REG_BG3CNT = REG_BG3CNT & BG_KEEP_BITS | BG_SIZE(size) | BG_SCREEN_BASE(screenBase) |
               BG_CHAR_BASE(charBase) | BG_BIT13(wrap);
}

/* BG2 the same. */
void SetBg2ControlAffine(int size, int wrap, int screenBase, int charBase)
{
  REG_BG2CNT = REG_BG2CNT & BG_KEEP_BITS | BG_SIZE(size) | BG_SCREEN_BASE(screenBase) |
               BG_CHAR_BASE(charBase) | BG_BIT13(wrap);
}

/* ... and as an extended BG, the kind BG3 is in BG modes 3 to 5. With a tile
 * base it is an affine map with 16-bit entries, not a bitmap. */
void SetBg3ControlExtended(int size, int wrap, int screenBase, int charBase)
{
  REG_BG3CNT = REG_BG3CNT & BG_KEEP_BITS | BG_SIZE(size) | BG_CHAR_BASE(charBase) |
               BG_SCREEN_BASE(screenBase) | BG_BIT13(wrap);
}

/* The same six for the sub engine. */
void SetSubBg0Control(int size, int colorMode, int screenBase, int charBase, int paletteSlot)
{
  REG_SUB_BG0CNT = REG_SUB_BG0CNT & BG_KEEP_BITS | BG_SIZE(size) | BG_COLOR_MODE(colorMode) |
                   BG_SCREEN_BASE(screenBase) | BG_CHAR_BASE(charBase) | BG_BIT13(paletteSlot);
}

/* BG1 of the sub engine, text. */
void SetSubBg1Control(int size, int colorMode, int screenBase, int charBase, int paletteSlot)
{
  REG_SUB_BG1CNT = REG_SUB_BG1CNT & BG_KEEP_BITS | BG_SIZE(size) | BG_COLOR_MODE(colorMode) |
                   BG_SCREEN_BASE(screenBase) | BG_CHAR_BASE(charBase) | BG_BIT13(paletteSlot);
}

/* BG2, text. */
void SetSubBg2ControlText(int size, int colorMode, int screenBase, int charBase)
{
  REG_SUB_BG2CNT = REG_SUB_BG2CNT & BG_KEEP_BITS | BG_SIZE(size) | BG_COLOR_MODE(colorMode) |
                   BG_SCREEN_BASE(screenBase) | BG_CHAR_BASE(charBase);
}

/* BG3, affine. */
void SetSubBg3ControlAffine(int size, int wrap, int screenBase, int charBase)
{
  REG_SUB_BG3CNT = REG_SUB_BG3CNT & BG_KEEP_BITS | BG_SIZE(size) | BG_SCREEN_BASE(screenBase) |
                   BG_CHAR_BASE(charBase) | BG_BIT13(wrap);
}

/* BG2, affine. */
void SetSubBg2ControlAffine(int size, int wrap, int screenBase, int charBase)
{
  REG_SUB_BG2CNT = REG_SUB_BG2CNT & BG_KEEP_BITS | BG_SIZE(size) | BG_SCREEN_BASE(screenBase) |
                   BG_CHAR_BASE(charBase) | BG_BIT13(wrap);
}

/* BG3, extended. */
void SetSubBg3ControlExtended(int size, int wrap, int screenBase, int charBase)
{
  REG_SUB_BG3CNT = REG_SUB_BG3CNT & BG_KEEP_BITS | BG_SIZE(size) | BG_CHAR_BASE(charBase) |
                   BG_SCREEN_BASE(screenBase) | BG_BIT13(wrap);
}

/* ---- Buttons ---- */

/* The static constructor of gKeyInput. */
KeyInput *ConstructGlobalKeyInput(KeyInput *input)
{
  ConstructKeyInput(input);
  return input;
}

/* Sets how a held button repeats: `delay` frames after the press, then every
 * `interval` frames. The music editor changes it while it is open. */
void SetKeyRepeat(KeyInput *input, int delay, int interval)
{
  input->repeatDelay = delay;
  input->repeatInterval = interval;
}

/* Back to the usual repeat: after 16 frames, then every frame. */
void SetDefaultKeyRepeat(KeyInput *input)
{
  input->repeatDelay = 16;
  input->repeatInterval = 1;
}

/* ---- The touch screen ---- */

/* The SDK's touch panel library (the last one takes the request's flag). */
void TP_Init(void);
void TP_GetUserInfo(void *calibration);
void TP_SetCalibrateParam(void *calibration);
void TP_RequestAutoSamplingStartAsync(int firstLine, int perFrame, TouchSample *buffer, int length);
void TP_RequestAutoSamplingStopAsync(void);
void TP_WaitBusy(int request);
int TP_CheckError(int request);
#define TOUCH_REQUEST_START 2
#define TOUCH_REQUEST_STOP 4
#define TOUCH_SAMPLES_PER_FRAME 4

/* Copies a sample (TouchSample), halfword by halfword. */
void CopyTouchSample(unsigned short *dest, const unsigned short *source)
{
  dest[0] = source[0];
  dest[1] = source[1];
  dest[2] = source[2];
  dest[3] = source[3];
}

/* Starts the touch input at boot: sets the panel library up with the
 * calibration from the system settings and starts sampling. */
int InitTouchInput(TouchInput *touch)
{
  unsigned char calibration[8];        /* TPCalibrateParam */

  TP_Init();
  TP_GetUserInfo(calibration);
  TP_SetCalibrateParam(calibration);
  target_02005a70(touch);
  TOUCH_STATE(touch)->pressed = 0;
  TOUCH_STATE(touch)->released = 0;
  TOUCH_STATE(touch)->paused = 0;
  touch->playing = 0;
  touch->untouchedFrames = 0;            /* frames without a touch */
  return 0;
}

/* The touch input's end, called when the game shuts down
 * (ShutdownGameSystems); empty. */
void EndTouchInput(void)
{
}

/* Whether the pen went down this frame (not whether it is down now). */
int WasTouchPressed(TouchInput *touch)
{
  return TOUCH_STATE(touch)->pressed;
}

/* Whether the pen was lifted this frame. */
int WasTouchReleased(TouchInput *touch)
{
  return TOUCH_STATE(touch)->released;
}

/* Starts sampling the panel into the history ring, four times a frame,
 * unless it already runs. */
void StartTouchSampling(TouchInput *touch)
{
  if (TOUCH_STATE(touch)->sampling == 0) {
    TP_RequestAutoSamplingStartAsync(0, TOUCH_SAMPLES_PER_FRAME, touch->history, TOUCH_HISTORY);
    TP_WaitBusy(TOUCH_REQUEST_START);
    TP_CheckError(TOUCH_REQUEST_START);
    TOUCH_STATE(touch)->sampling = 1;
  }
}

/* Stops it; the Center does that while it starts the network. */
void StopTouchSampling(TouchInput *touch)
{
  if (TOUCH_STATE(touch)->sampling != 0) {
    TP_RequestAutoSamplingStopAsync();
    TP_WaitBusy(TOUCH_REQUEST_STOP);
    TP_CheckError(TOUCH_REQUEST_STOP);
    TOUCH_STATE(touch)->sampling = 0;
  }
}

/* Ends the playback of recorded touches (StartTouchPlayback): the panel
 * counts again. */
void StopTouchPlayback(TouchInput *touch)
{
  touch->playing = 0;
}
