/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SndPlayerSetTrackPan main_0208c3d0_usa_NNS_SndPlayerSetTrackPan
#define SetTrackParam09 target_02095f90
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
extern void SetTrackParam09(int, u32, int);

void SndPlayerSetTrackPan(volatile struct Handle *handle, u16 trackMask,
                                                int value) {
    if (handle->player) {
        SetTrackParam09(handle->player->playerNo, trackMask, value);
    }
}
