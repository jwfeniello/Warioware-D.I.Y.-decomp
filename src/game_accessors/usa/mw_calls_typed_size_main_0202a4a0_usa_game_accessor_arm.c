/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneRecordProgress main_0202a4a0_usa_game_accessor
/* NAMES END */
struct Grid { unsigned char reserved[0xa8b]; unsigned char cells[][3]; };

void SetSceneRecordProgress(struct Grid *state, int row, int column, unsigned char value) {
    state->cells[row][column] = value;
}
