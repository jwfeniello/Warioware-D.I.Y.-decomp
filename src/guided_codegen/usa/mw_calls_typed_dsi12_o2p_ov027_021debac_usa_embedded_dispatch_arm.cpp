/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRecordDj ov027_021debac_usa_embedded_dispatch
#define PlayRecordDjPad target_021e04c4
#define gKeyInput target_020c975c
#define GetTransferContext_020263a8 target_020263a8
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_GetWord31A4 target_0202645c
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateRecordDjPlayback target_021e0990
#define UpdateRecordDjLevelMeters target_021e1280
/* NAMES END */
#include "wwdiy/record_dj.h"
typedef int s32;
typedef short s16;

extern "C" void *GetTransferContext_020263a8(void);
extern "C" void *GetTransferContext_020263b8(void);
/* The key input: the pressed keys at +4, read while byte +0x78 is set. */
extern "C" u8 gKeyInput[];
extern "C" s32 Transfer_GetWord31A4(void *transfer);
extern "C" void SetSpriteAnimationIndex(void *, s16);
extern "C" void PlayRecordDjPad(RecordDj *, RecordDjSprite *);
extern "C" void UpdateRecordDjPlayback(RecordDj *);
extern "C" void UpdateRecordDjLevelMeters(RecordDj *);

/* The scene's control (SceneBase.control) as a class: slot 3 updates the
 * controls attached to it by the frame time. */
struct MethodTable3 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual int invoke(...);
};

/* The scene update, every frame: a direction or button key plays its
 * sample pad (up or X the top one, down or B the bottom one, right or A
 * the right one, left or Y the left one), then the playback and the level
 * meters run, the transfer count is shown while a transfer runs, and the
 * controls are updated by the frame time. */
extern "C" void UpdateRecordDj(RecordDj *dj) {
    s32 keys;

    if (gKeyInput[0x78] != 0) {
        keys = *(s32 *)(gKeyInput + 4);
    } else {
        keys = 0;
    }
    if ((keys & RECORD_DJ_KEY_UP) || (keys & RECORD_DJ_KEY_X)) {
        PlayRecordDjPad(dj, &dj->pads[RECORD_DJ_PAD_TOP]);
    }
    if ((keys & RECORD_DJ_KEY_DOWN) || (keys & RECORD_DJ_KEY_B)) {
        PlayRecordDjPad(dj, &dj->pads[RECORD_DJ_PAD_BOTTOM]);
    }
    if ((keys & RECORD_DJ_KEY_RIGHT) || (keys & RECORD_DJ_KEY_A)) {
        PlayRecordDjPad(dj, &dj->pads[RECORD_DJ_PAD_RIGHT]);
    }
    if ((keys & RECORD_DJ_KEY_LEFT) || (keys & RECORD_DJ_KEY_Y)) {
        PlayRecordDjPad(dj, &dj->pads[RECORD_DJ_PAD_LEFT]);
    }
    UpdateRecordDjPlayback(dj);
    UpdateRecordDjLevelMeters(dj);
    if (GetTransferContext_020263a8() != 0) {
        void *transfer = GetTransferContext_020263b8();
        SetSpriteAnimationIndex(dj->card[RECORD_DJ_CARD_TRANSFER].image,
                                (s16) (RECORD_DJ_TRANSFER_ANIMATION - Transfer_GetWord31A4(transfer)));
    }
    ((MethodTable3 *)&dj->base.control)->invoke(RECORD_DJ_FRAME_TIME(dj));
}
