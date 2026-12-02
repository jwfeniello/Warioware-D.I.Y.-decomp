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
extern "C" u8 target_02204fa0[], target_021a2760[];
extern "C" void target_021fff34(void *, int, int, SceneAction),
    target_021fcb2c(void *, int, void *, void *),
    target_020386ec(void *, void *, BaseAction), target_02005ba4(void *, int);
extern "C" int target_021ea9f4(void *), target_0200c3cc(void *, int);
extern "C" {
extern SceneAction target_02205130;
void target_021fc26c(void *, SceneAction), target_021ff748(void *, int);
}

extern "C" void ov005_021fe554_usa_ShowSceneCallbackPrompt(u8 *self) {
  target_021fc26c(self, target_02205130);
  target_021fff34(self, 1, 1, *(SceneAction *)(target_02204fa0 + 0x10));
  target_021ff748(self, 3);
  u8 *slot = target_021ea9f4(self) ? self + 0x263c8 : self + 0x26258;
  int value = target_0200c3cc(target_021a2760, *(int *)(self + 0x28e5c));
  target_021fcb2c(self, value, slot, self + 0x28b4c);

  target_020386ec(self,
                  (target_021ea9f4(self) ? self + 0x263c8 : self + 0x26258),
                  static_cast<BaseAction>(*(SceneAction *)(self + 0x28e6c)));
  target_02005ba4(self + 0x4bb80, 38);
}
