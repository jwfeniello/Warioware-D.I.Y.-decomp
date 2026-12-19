/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideTransferPromptAndRestart ov005_021fbd50_usa_selection_callback
#define UpdateTransferChoiceWidgets target_02201a5c
#define StartMotionDelay target_0200f274
#define HideTransferPromptWidgets target_021fba44
/* NAMES END */
typedef unsigned char u8;

struct Receiver {};

typedef void (Receiver::*Callback)(void *);

struct Header {
    char prefix[0x38];
};

struct Base {
    int field;
};

struct Scene : Header, Base {};

typedef void (Scene::*SceneAction)();
typedef void (Base::*BaseAction)();
typedef void (Receiver::*Choice)(int, u8, int);
extern "C" u8 target_02205fa0[];
extern "C" void UpdateTransferChoiceWidgets(void *, int, int, int), StartMotionDelay(void *, int),
    HideTransferPromptWidgets(void *);

extern "C" void HideTransferPromptAndRestart(u8 *self, int index, Choice cb, u8 value) {
    if (index)
        UpdateTransferChoiceWidgets(self, index, 1, 1);
    *(Base **)(self + 0x2684) = static_cast<Base *>((Scene *)self);
    StartMotionDelay(self + 0x262c, 8);
    *(BaseAction *)(self + 0x26e0) =
        static_cast<BaseAction>(*(SceneAction *)(target_02205fa0 + 0x2b8));
    HideTransferPromptWidgets(self);
    self[0x264c] |= 0x80;
    *(Choice *)(self + 0x2544) = cb;
    self[0x254c] = value;
    if (*(Choice *)(self + 0x2544))
        (((Receiver *)self)->*(*(Choice *)(self + 0x2544)))(1, self[0x254c], 1);
}
