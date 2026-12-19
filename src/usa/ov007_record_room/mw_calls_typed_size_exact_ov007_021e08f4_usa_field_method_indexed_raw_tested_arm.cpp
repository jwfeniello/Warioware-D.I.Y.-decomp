/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragRecordBankDisc ov007_021e08f4_usa_field_method_indexed_raw
#define GetDisplayObjectX target_0200eed4
#define GetTouchPosition target_020059b4
#define gTouchInput target_020c97d8
#define PlaySoundEffect target_02005ba4
#define GetDisplayObjectY target_0200eeec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/record_player.h"

/* A widget with MoveDisplayObjectTo (0x0200f084) as a member
 * function, called that way as the retail code does; the build links the
 * method's name to 0x0200f084. */
struct Object_0200f084 {
    RecordSprite sprite;
    void method_0200f084(s32, s32, s32, s32);
};
#define BANK_WIDGET(player, i) ((Object_0200f084 *)&(player)->banks[i])

extern "C" s16 GetDisplayObjectX(RecordSprite *);
extern "C" s16 GetDisplayObjectY(RecordSprite *);
extern "C" u16 *GetTouchPosition(void *);
extern "C" u8 gTouchInput[];
extern "C" void PlaySoundEffect(void *, s32);
extern "C" s16 *gRecordBankX[];

/* Called every frame while a bank disc is dragged: moves the disc with the
 * stylus (up to 4 pixels up or down), the cursor with it, and when it
 * passes the place of another disc moves the discs in between one place
 * over and takes that place; then numbers the discs by position (the
 * dragged one gets priority 0). */
extern "C" void DragRecordBankDisc(RecordPlayer *player, RecordSprite *disc)
{
    int self = disc->id - RECORD_BANK_DISC;
    u16 tx = *GetTouchPosition(gTouchInput);
    u16 ty = GetTouchPosition(gTouchInput)[1];
    int dx = tx - player->touchX;
    int dy = ty - player->touchY;
    if (dy < -4)
        dy = -4;
    if (dy > 4)
        dy = 4;
    int bx = player->bankX;
    int by = player->bankY;
    disc->x = bx + dx;
    disc->y = by + dy;
    BANK_WIDGET(player, RECORD_BANK_CURSOR)->method_0200f084(GetDisplayObjectX(disc), GetDisplayObjectY(disc), 0, 4);
    int limit = player->recordBanks[self].position;
    int j;
    int i, v;
    for (j = 0; j < limit; j++) {
        if (GetDisplayObjectX(disc) < gRecordBankX[player->shownBanks - 1][j]) {
            for (i = 0; i < RECORD_BANKS; i++) {
                v = player->recordBanks[i].position;
                if (v != -1 && v < limit && v >= j) {
                    player->recordBanks[i].position = v + 1;
                    BANK_WIDGET(player, i + RECORD_BANK_DISC)->method_0200f084(
                        gRecordBankX[player->shownBanks - 1][player->recordBanks[i].position],
                        RECORD_BANK_Y, 8, 4);
                }
            }
            player->recordBanks[self].position = j;
            PlaySoundEffect(player->sound, RECORD_SOUND_BANK_MOVE);
            break;
        }
    }
    for (j = player->shownBanks - 1; j > limit; j--) {
        if (GetDisplayObjectX(disc) > gRecordBankX[player->shownBanks - 1][j]) {
            for (i = 0; i < RECORD_BANKS; i++) {
                v = player->recordBanks[i].position;
                if (v != -1 && v > limit && v <= j) {
                    player->recordBanks[i].position = v - 1;
                    BANK_WIDGET(player, i + RECORD_BANK_DISC)->method_0200f084(
                        gRecordBankX[player->shownBanks - 1][player->recordBanks[i].position],
                        RECORD_BANK_Y, 8, 4);
                }
            }
            player->recordBanks[self].position = j;
            PlaySoundEffect(player->sound, RECORD_SOUND_BANK_MOVE);
            break;
        }
    }
    for (i = 0; i < RECORD_BANKS; i++) {
        v = player->recordBanks[i].position;
        if (v >= 0) {
            j = i + RECORD_BANK_DISC;
            player->banks[j].priority = v + 1;
        }
    }
    player->banks[self + RECORD_BANK_DISC].priority = 0;
}
