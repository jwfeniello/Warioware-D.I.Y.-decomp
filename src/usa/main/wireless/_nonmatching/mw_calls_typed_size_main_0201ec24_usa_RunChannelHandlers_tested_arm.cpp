/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunChannelHandlers main_0201ec24_usa_RunChannelHandlers
#define IsMpStepPending target_0201e46c
#define LookupMpStepHandler target_0201d52c
#define MpAssertFailed target_0201856c
#define FailMpStep target_0201ef1c
#define CompleteMpStep target_0201eef0
#define FinishMpStep target_0201ee1c
#define UpdateMpBusyFlag target_0201ebe0
/* NAMES END */
typedef unsigned char u8;

struct Receiver {};

typedef int (Receiver::*Action)();

struct Record {
    int state;
    Action handler;
};

extern "C" Record target_020b76a8[];
extern "C" void LookupMpStepHandler(Action *, int, int);
extern "C" void MpAssertFailed(int), FailMpStep(void *, int), CompleteMpStep(void *, int),
    FinishMpStep(void *), UpdateMpBusyFlag(void *);
extern "C" int IsMpStepPending(void *);

extern "C" void RunChannelHandlers(u8 *self) {
    while (!self[0x23bc]) {
        int waiting = 0, done = 0;
        while (!waiting && *(int *)(self + 0x237c) != 11) {
            Action fn;
            Action temp;
            LookupMpStepHandler(&temp, *(int *)(self + 0x2378), *(volatile int *)(self + 0x237c));
            fn = temp;
            if (!fn)
                MpAssertFailed(0x1ae2);
            if (fn) {
                self[0x23bc] = 1;
                int result = (((Receiver *)self)->*fn)();
                waiting = (result == 1);
                done = (result == 2);
                if (!waiting) {
                    if (done)
                        FailMpStep(self, 11);
                    else
                        CompleteMpStep(self, 11);
                    FinishMpStep(self);
                }
            }
            if (done)
                break;
        }
        if (done || waiting || IsMpStepPending(self))
            break;
        for (unsigned i = 0; i < 3; i++) {
            if (*(int *)(self + 0x2378) == target_020b76a8[i].state) {
                (((Receiver *)self)->*((Record *)((char *)target_020b76a8 + 12 * i))->handler)();
                break;
            }
        }
        if (!IsMpStepPending(self))
            break;
    }
    UpdateMpBusyFlag(self);
}