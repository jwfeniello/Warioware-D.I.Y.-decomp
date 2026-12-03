typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef unsigned u32;
#define M2C_FIELD(ptr, t, k) (*(t)((u8 *)(ptr) + (k)))
extern "C" {
extern u32 target_022089c4[];
int target_01ff9e08(u8 *);
int target_01ff9e28(u8 *);
int target_0200ea20(void *, int);
int target_0200ee2c(u8 *, int);
int target_020313b4(int);
int target_02037bd4(u8 *, u8 *, int, int, int);
int target_02037d3c(u8 *, u8 *, int);
int target_02039d3c(u8 *);
int target_0208c240(int, int);
extern int target_020c94f4;
extern int target_021cad24;
extern int target_021cb850;
int target_021e45fc(u8 *, int);
int target_021e8274(u8 *, int);
int target_022043bc(u8 *);
}
struct PlaybackState {
  u8 gap[0x9c1];
  u8 active;
  u8 gap2[6];
  int mode;
};

extern "C" void ov019_021e42c0_usa_RefreshEditorPlaybackControls(u8 *editor,
                                                                 u8 *control) {
  s32 flags;
  s32 enableFirst;
  s32 enableSecond;
  s32 visible;
  s32 state;
  s32 channel;
  int objectIndex;
  u16 plays;
  u8 *scriptState;

  if (((PlaybackState *)(editor + 0x2b000))->active != 0) {
    target_021e8274(editor, 0);
    flags = 0;
    target_02037bd4(editor, control, 0U, 1, flags);
    if (((PlaybackState *)(editor + 0x2b000))->mode == 0) {
      state = 0;
    } else {
      state = 2;
    }
    target_02037d3c(editor, control, state);
    target_021e45fc(editor + 0x2B99C,
                    (s32)target_022089c4[M2C_FIELD(editor, s32 *, 0x2B748)]);
    target_01ff9e28(editor + 0x2B99C);
    M2C_FIELD(editor, s32 *, 0x69CC) = 1;
    target_0200ee2c(editor + 0x3088, 0);
    target_0200ee2c(editor + 0x31F8, 0);
    target_0200ee2c(editor + 0x2AC8, 0);
    target_0200ee2c(editor + 0x2C38, 0);
    target_0200ee2c(editor + 0x4BD8, 0);
    target_0200ee2c(editor + 0x4D48, 0);
    target_0200ee2c(editor + 0x4EB8, 0);
    M2C_FIELD(editor, u8 *, 0x7CC0) =
        (u8)(M2C_FIELD(editor, u8 *, 0x7CC0) | 0x80);
    target_0200ea20(editor + 0x5028, 0);
    target_0200ea20(editor + 0x5198, 0);
    target_0200ea20(editor + 0x6240, 1);
    scriptState = M2C_FIELD(&target_021cad24, u8 **, 0xB2C) + 0xEA6C;
    plays = M2C_FIELD(scriptState, u16 *, 0xE);
    if ((u32)plays < 0x320U) {
      M2C_FIELD(scriptState, u16 *, 0xE) = (u16)(plays + 1);
    }
  } else {
    if (control != 0) {
      flags = 0;
      target_02037bd4(editor, control, 1U, 1, flags);
      target_02037d3c(editor, control, 1);
    }
    target_01ff9e08(editor + 0x2B99C);
    M2C_FIELD(editor, s32 *, 0x69CC) = 0;
    int *const model = &target_021cb850;
    if (target_020313b4((s32)(*model)) >= 1) {
      enableFirst = 1;
    } else {
      enableFirst = 0;
    }
    target_0200ee2c(editor + 0x3088, enableFirst);
    if (target_020313b4((s32)(*model)) >= 2) {
      enableSecond = 1;
    } else {
      enableSecond = 0;
    }
    target_0200ee2c(editor + 0x31F8, enableSecond);
    target_0200ee2c(editor + 0x2AC8, 1);
    target_0200ee2c(editor + 0x2C38, 1);
    target_0200ee2c(editor + 0x4BD8, 1);
    target_0200ee2c(editor + 0x4D48, 1);
    target_0200ee2c(editor + 0x4EB8, 1);
    M2C_FIELD(editor, u8 *, 0x7CC0) =
        (u8)(M2C_FIELD(editor, u8 *, 0x7CC0) & ~0x80);
    target_0200ea20(editor + 0x5028, 1);
    target_0200ea20(editor + 0x5198, 1);
    target_0200ea20(editor + 0x6240, 0);
    channel = 0;
    do {
      target_0208c240(channel + 0xB, 0);
      channel += 1;
    } while (channel < 4);
    target_0208c240(0xF, 0);
  }
  target_022043bc(editor);
  objectIndex = 0;
  M2C_FIELD(&target_020c94f4, s32 *, 0x14) = 0;
  M2C_FIELD(&target_020c94f4, s32 *, 0x4C) = 0;
  do {
    if ((((PlaybackState *)(editor + 0x2b000))->active != 0) ||
        (((u32)(M2C_FIELD(((objectIndex * 0x170) + (s32)editor), u8 *, 0x9488)
                << 0x1C) >>
          0x1F) != 0)) {
      visible = 1;
    } else {
      visible = 0;
    }
    target_0200ea20((void *)((objectIndex * 0x170) + (s32)(editor + 0x7ED8)),
                    visible);
    objectIndex += 1;
  } while (objectIndex < 0xF);
  target_02039d3c(editor);
}
