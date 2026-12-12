/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetMicrogameMusicCell_0203154c main_0203154c_usa_game_accessor
/* NAMES END */
struct Grid { unsigned char reserved[0xb9e1]; signed char cells[][32]; };

int GetMicrogameMusicCell_0203154c(struct Grid *state, int row, int column) {
    return state->cells[row][column];
}
