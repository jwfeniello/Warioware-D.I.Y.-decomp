/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitRecordPlayerBanks ov007_021deea0_usa_m2c_callsite_sweep_sp2p4_byte
#define CallInitializeScenePromptControls target_0203566c_a4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/record_player.h"

void  CallInitializeScenePromptControls(s32, s32, s32, s32);
void target_021defec(void *);

/* Sets up the record banks: banks 0-4 are pages 0-4 of source 0, banks 5-9
 * pages 0-4 of source 1 (their positions are left as they are). Then sets up
 * the prompt controls and calls the scene's setup (func_ov007_021defec).
 * The second argument of CallInitializeScenePromptControls is the address
 * 0xF000 bytes into the scene; what it points at is not known. */
void InitRecordPlayerBanks(RecordPlayer *player) {
    player->recordBanks[0].source = RECORD_SOURCE_SAVED;
    player->recordBanks[0].page = 0;
    player->recordBanks[1].source = RECORD_SOURCE_SAVED;
    player->recordBanks[1].page = 1;
    player->recordBanks[2].source = RECORD_SOURCE_SAVED;
    player->recordBanks[2].page = 2;
    player->recordBanks[3].source = RECORD_SOURCE_SAVED;
    player->recordBanks[3].page = 3;
    player->recordBanks[4].source = RECORD_SOURCE_SAVED;
    player->recordBanks[4].page = 4;
    player->recordBanks[5].source = RECORD_SOURCE_BUILTIN;
    player->recordBanks[5].page = 0;
    player->recordBanks[6].source = RECORD_SOURCE_BUILTIN;
    player->recordBanks[6].page = 1;
    player->recordBanks[7].source = RECORD_SOURCE_BUILTIN;
    player->recordBanks[7].page = 2;
    player->recordBanks[8].source = RECORD_SOURCE_BUILTIN;
    player->recordBanks[8].page = 3;
    player->recordBanks[9].source = RECORD_SOURCE_BUILTIN;
    player->recordBanks[9].page = 4;
    CallInitializeScenePromptControls((s32) player, (s32) ((u8 *)player + 0xF000), 4, 3);
    target_021defec(player);
}
