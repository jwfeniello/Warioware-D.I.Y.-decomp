/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowEditorModeConfirmPrompt ov019_021e4be0_usa_Function
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptActions_02038290 target_02038290
#define ExpandTextMarkers target_0200c084
#define StopSoundHandle_02005be0 target_02005be0
#define InitTextStringBuffer target_0200c034
#define FreeTextStringBuffer target_0200c05c
#define SetMessageArg target_0200c250
#define ClearObjectNameEntry target_02030f94
#define ProcessMicrogameSubobject target_02030d4c
#define ReadMicrogameRuleBits target_02030d60
#define SetEditorPanelInputDisabled target_021e31d0
#define PlaySoundEffect target_02005ba4
#define SizePromptToText target_020388fc
#define ConfigurePromptWindow_02038514 target_02038514
#define HideEditorPanelWithMotion target_02039864
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))

struct Vec2 {
  s32 x;
  s32 y;
};
struct Receiver { u8 base[56]; };
struct Parent { int entry; };
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Callback)();

extern "C" void InitTextStringBuffer(void *);
extern "C" void FreeTextStringBuffer(void *);
extern "C" void ExpandTextMarkers(void *, int);
extern "C" void SetMessageArg(void *, int, int);
extern "C" int GetMessageString(void *, int);
extern "C" int ClearObjectNameEntry(int, int);
extern "C" int ProcessMicrogameSubobject(int, int);
extern "C" int ReadMicrogameRuleBits(int, int);
extern "C" void SetEditorPanelInputDisabled(void *, int);
extern "C" void StopSoundHandle_02005be0(void *, int);
extern "C" void PlaySoundEffect(void *, int);
extern "C" void SizePromptToText(void *, void *, int, int, int, int, int, int);
extern "C" void ConfigurePromptWindow_02038514(void *, Callback, Callback);
extern "C" void ActivateButtonAndPlaySound(void *, int, int, int, int);
extern "C" void ConfigurePromptActions_02038290(void *, int, Callback, Callback, Callback, Callback, Callback);
extern "C" void HideEditorPanelWithMotion(void *);
extern "C" int target_021cb850;
extern "C" u8 target_021a2760[];
extern "C" u8 target_0220b5e0[];
extern "C" Callback target_020bfc00;
#define CB(o) static_cast<Callback>(((Action *)target_0220b5e0)[(o) / 8])

#define SET(v, o)                                      v.x = I32(target_0220b5e0, o);                       v.y = I32(target_0220b5e0, (o) + 4) - 0x70

#define PLACE(self, s) \
  SizePromptToText(self, self + 0x29b0, s, 0x280, 1, 0xb, 0xc, 0x14)

extern "C" void ShowEditorModeConfirmPrompt(u8 *self, int arg) {
  u8 str[0x4c];
  InitTextStringBuffer(str);
  int *cb = &target_021cb850;
  SetMessageArg(str, 2, ClearObjectNameEntry(*cb, I32(self, 0x2b768)));
  SetEditorPanelInputDisabled(self, 1);
  StopSoundHandle_02005be0(self + 0x29e0, 0);
  switch (I32(self, 0x2b730)) {
  case 0: {
    int a = ProcessMicrogameSubobject(*cb, I32(self, 0x2b814));
    int b = ReadMicrogameRuleBits(*cb, I32(self, 0x2b814));
    if (a != 0 || b != 0) {
      int id = 0x14000a;
      if (a == 0)
        id += 1;
      else if (b != 0)
        id += 2;
      ExpandTextMarkers(str, GetMessageString(target_021a2760, id));
      PLACE(self, I32(str, 4));
      ConfigurePromptWindow_02038514(self, CB(0x408), target_020bfc00);
      PlaySoundEffect(self + 0x29d8, 3);
    } else {
      ActivateButtonAndPlaySound(self, arg, 0, 1, 0);
      ExpandTextMarkers(str, GetMessageString(target_021a2760, 0x140009));
      PLACE(self, I32(str, 4));
      ConfigurePromptActions_02038290(self, 0, CB(0x400), CB(0x3f8), target_020bfc00, target_020bfc00, target_020bfc00);
    }
    break;
  }
  case 1: {
    ActivateButtonAndPlaySound(self, arg, 0, 1, 0);
    PLACE(self, GetMessageString(target_021a2760, I32(self, 0x2b76c) + 0x140003));
    ConfigurePromptActions_02038290(self, 0, CB(0x3f0), CB(0x850), target_020bfc00, target_020bfc00, target_020bfc00);
    break;
  }
  case 0xd: {
    ActivateButtonAndPlaySound(self, arg, 0, 1, 0);
    if (I32(self, 0x2b808) < 6)
      PLACE(self, GetMessageString(target_021a2760, 0x140002));
    else
      PLACE(self, GetMessageString(target_021a2760, 0x140001));
    ConfigurePromptActions_02038290(self, 0, CB(0x848), CB(0x830), target_020bfc00, target_020bfc00, target_020bfc00);
    break;
  }
  case 0x40: {
    ActivateButtonAndPlaySound(self, arg, 0, 1, 0);
    PLACE(self, GetMessageString(target_021a2760, I32(self, 0x2b76c) + 0x14000e));
    ConfigurePromptActions_02038290(self, 0, CB(0x828), CB(0x810), target_020bfc00, target_020bfc00, target_020bfc00);
    break;
  }
  case 0x41: {
    ActivateButtonAndPlaySound(self, arg, 0, 1, 0);
    PLACE(self, GetMessageString(target_021a2760, 0x14000d));
    ConfigurePromptActions_02038290(self, 0, CB(0x3c0), CB(0x3b8), target_020bfc00, target_020bfc00, target_020bfc00);
    break;
  }
  }
  HideEditorPanelWithMotion(self);
  StopSoundHandle_02005be0(self + 0x29e0, 0);
  FreeTextStringBuffer(str);
}
