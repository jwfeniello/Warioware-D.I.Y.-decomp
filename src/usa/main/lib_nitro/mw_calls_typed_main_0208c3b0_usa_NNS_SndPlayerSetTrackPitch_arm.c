/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NNS_SndPlayerSetTrackPitch main_0208c3b0_usa_NNS_SndPlayerSetTrackPitch
#define SetTrackParam0C target_02095f74
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

struct Player {
    u8 data[60];
    u8 playerNo;
};
struct Handle {
    struct Player *player;
};
extern void SetTrackParam0C(int, u32, int);

void NNS_SndPlayerSetTrackPitch(volatile struct Handle *handle, u16 trackMask,
                                                  int value) {
    if (handle->player) {
        SetTrackParam0C(handle->player->playerNo, trackMask, value);
    }
}
