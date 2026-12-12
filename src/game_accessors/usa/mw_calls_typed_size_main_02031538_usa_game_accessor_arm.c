/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetMicrogameMusicCell_02031538 main_02031538_usa_game_accessor
/* NAMES END */
struct Grid { unsigned char reserved[0xb961]; signed char cells[][32]; };

int GetMicrogameMusicCell_02031538(struct Grid *state, int row, int column) {
    return state->cells[row][column];
}
