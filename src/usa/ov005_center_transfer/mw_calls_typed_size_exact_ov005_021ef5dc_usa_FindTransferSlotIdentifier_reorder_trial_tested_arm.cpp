/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessTransferRecordPair ov005_021ef5dc_usa_FindTransferSlotIdentifier_v5
#define strcmp target_020ab570
#define GetTransferRecordInPair target_021ed528
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ShowTransferMenuPrompt target_021fcb2c
#define ShowPromptPlain target_020386ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define IsCreationHeaderValid target_0202da58
#define IsCreationHeaderChecksumValid target_0202d95c
#define MemCopyAsm target_020956d8
/* NAMES END */
#include "generated/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_02205fa0[], target_02205e38;
void ConfigureTransferPrompt(u8 *, int, int, MemberCallbackRecord),
    StartTransferPromptAction(u8 *, MemberCallbackRecord),
    ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *),
    ShowPromptPlain(u8 *, u8 *, MemberCallbackRecord), PlaySoundEffect(u8 *, int),
    RequestTransferChannelItem(u8 *, u8), QueueTransferChannelRequest(u8 *, int, u8 *, int);
u8 *SelectTransferDialogSprites(u8 *, int);
}

struct Field {
    u8 *name;
    int type;

    union {
        int number;
        u8 *data;
    };

    int size;
};

extern "C" {
extern u8 *target_021a2b90;
extern u8 target_02203b20[], target_02203b28[], target_02203b38[], target_02203b44[],
    target_02203b68[], target_02203b50[], target_02203b8c[], target_02203be0[], target_02203b9c[];
int strcmp(u8 *, u8 *), IsCreationHeaderValid(u8 *), IsCreationHeaderChecksumValid(u8 *, u8 *);
void MemCopyAsm(u8 *, u8 *, int);
}
extern "C" {
extern int target_021a2b80, target_021a2bd0;
u8 *GetTransferRecordInPair(u8 *, int, int);
}

extern "C" void ProcessTransferRecordPair(int count, Field **rows, u8 *s) {
    int i;
    Field *row;
    int a, b, id, seen;
    u8 *entry;
    if (count < 0 || count > 6)
        return;
    entry = GetTransferRecordInPair(s, target_021a2b80, target_021a2bd0);
    *entry = 0;
    int bank = target_021a2b80, slot = target_021a2bd0;
    for (i = 0; i < count; i++) {
        row = rows[i];
        a = -1;
        b = -1;
        id = 0;
        seen = 0;
        for (int j = 0; j < 3; j++) {
            u8 *name = row[j].name;
            if (!strcmp(name, target_02203b20))
                a = row[j].number;
            if (!strcmp(name, target_02203b28))
                b = row[j].number;
            if (!strcmp(name, target_02203b38)) {
                id = row[j].number;
                seen = 1;
            }
        }
        if (!seen || a < 0 || b < 0 || a >= 3 || b >= 2)
            continue;
        if (a == bank && b == slot) {
            *(int *)(entry + 4) = id;
            entry[0] = 1;
            break;
        }
    }
}
