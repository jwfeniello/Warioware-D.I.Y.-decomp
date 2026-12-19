/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LookUpTransferRecordSlot ov005_021f9718_usa_LookUpTransferRecordSlot
#define HandleTransferPromptChoiceState target_021fe940
#define Transfer_FindFriendIndex target_02026664
#define LookUpSaveRecordSlot target_0202669c
#define GetTransferContext_020263b8 target_020263b8
#define QueueTransferChannelRequest target_021ff5e0
#define QueueTransferChannelItem target_021ff694
/* NAMES END */
typedef unsigned char u8;
struct Scene;
typedef void (Scene::*Action)();
extern "C" {
extern u8 *target_021a2b90, target_02204fa0[];
extern int target_021a2bc8, target_021a2b84;
int HandleTransferPromptChoiceState(u8 *, int, int, int), Transfer_FindFriendIndex(u8 *, u8 *),
    LookUpSaveRecordSlot(u8 *, u8 *, int, int, int);
u8 *GetTransferContext_020263b8();
void QueueTransferChannelRequest(u8 *, int, u8 *, int),
    QueueTransferChannelItem(u8 *, int, u8 *, int);
}

extern "C" void LookUpTransferRecordSlot(u8 *s) {
    if (!HandleTransferPromptChoiceState(s, 0, 1, 1))
        return;
    u8 *context = GetTransferContext_020263b8();
    int idx = target_021a2b84 + target_021a2bc8 * 5;
    int result = 4;
    if (Transfer_FindFriendIndex(context, target_021a2b90 + 0x80) < 0)
        result = LookUpSaveRecordSlot(context, target_021a2b90 + 0x74, 0, idx, 1);
    *(int *)(target_021a2b90 + 0x74c) = result;
    *(int *)(target_021a2b90 + 0x750) = 0;
    QueueTransferChannelRequest(s, 0, target_021a2b90 + 0x74c, 4);
    QueueTransferChannelItem(s, 0, target_021a2b90 + 0x750, 4);
    *(Action *)(s + 0x2588) = *(Action *)(target_02204fa0 + 0x9b8);
}