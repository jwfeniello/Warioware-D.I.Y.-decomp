/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMenuEntryStatus main_0202a478_usa_game_accessor
/* NAMES END */
struct Grid { unsigned char reserved[0x950]; unsigned char cells[][95]; };

void SetMenuEntryStatus(struct Grid *state, int row, int column, unsigned char value) {
    state->cells[row][column] = value;
}
