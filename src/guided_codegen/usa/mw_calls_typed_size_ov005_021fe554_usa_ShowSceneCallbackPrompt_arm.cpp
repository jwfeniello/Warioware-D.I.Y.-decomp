/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSceneCallbackPrompt ov005_021fe554_usa_ShowSceneCallbackPrompt
#define IsTransferReceiveModeActive target_021ea9f4
#define gMessageBank target_021a2760
#define ConfigureTransferPrompt target_021fff34
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define GetMessageString target_0200c3cc
#define StartTransferPromptAction target_021fc26c
#define RequestTransferChannelItem target_021ff748
/* NAMES END */
typedef unsigned char u8;
struct Header {
  char prefix[0x38];
};
struct Base {
  int field;
};
struct Scene : Header, Base {};
typedef void (Scene::*SceneAction)();
typedef void (Base::*BaseAction)();
extern "C" u8 target_02204fa0[], gMessageBank[];
extern "C" void ConfigureTransferPrompt(void *, int, int, SceneAction),
    ShowTransferMenuPrompt(void *, int, void *, void *),
    ConfigurePromptWindow_020386ec(void *, void *, BaseAction), PlaySoundEffect(void *, int);
extern "C" int IsTransferReceiveModeActive(void *), GetMessageString(void *, int);
extern "C" {
extern SceneAction target_02205130;
void StartTransferPromptAction(void *, SceneAction), RequestTransferChannelItem(void *, int);
}

extern "C" void ShowSceneCallbackPrompt(u8 *self) {
  StartTransferPromptAction(self, target_02205130);
  ConfigureTransferPrompt(self, 1, 1, *(SceneAction *)(target_02204fa0 + 0x10));
  RequestTransferChannelItem(self, 3);
  u8 *slot = IsTransferReceiveModeActive(self) ? self + 0x263c8 : self + 0x26258;
  int value = GetMessageString(gMessageBank, *(int *)(self + 0x28e5c));
  ShowTransferMenuPrompt(self, value, slot, self + 0x28b4c);

  ConfigurePromptWindow_020386ec(self,
                  (IsTransferReceiveModeActive(self) ? self + 0x263c8 : self + 0x26258),
                  static_cast<BaseAction>(*(SceneAction *)(self + 0x28e6c)));
  PlaySoundEffect(self + 0x4bb80, 38);
}
