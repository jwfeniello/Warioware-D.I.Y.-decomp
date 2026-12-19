/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishTransferPromptAndSave ov005_021fc4c8_usa_callback_transition
#define gSaveManager target_021a2d24
#define SaveShelf target_020400f8
#define StartTransferPromptAction target_021fc26c
#define ShowMenuActionNotice target_02201700
#define SetShelfSlotEntry target_0202a404
#define IsSaveDirty target_020400c8
/* NAMES END */
typedef unsigned char u8;

struct Receiver {};

typedef void (Receiver::*Callback)();
extern "C" Callback target_02205430;
extern "C" u8 gSaveManager[];
extern "C" void SaveShelf(void *), StartTransferPromptAction(void *, Callback),
    ShowMenuActionNotice(void *, Callback), SetShelfSlotEntry(void *, int, int, int);
extern "C" int IsSaveDirty(void *);

extern "C" void FinishTransferPromptAndSave(u8 *self, int index, Callback cb) {
    SaveShelf(self + 0x191f4);
    self[0x25b5] = IsSaveDirty(self + 0x191f4);
    if (self[0x25b5]) {
        *(int *)(self + 0x25d8) = index;
        self[0x264c] |= 0x80;
        StartTransferPromptAction(self, target_02205430);
        ShowMenuActionNotice(self, cb);
    } else {
        SetShelfSlotEntry(gSaveManager, *(int *)(self + 0x22b78), 90, 0);
        (((Receiver *)self)->*cb)();
    }
}
