/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetMenuEntryStatus main_0202a48c_usa_game_accessor
/* NAMES END */
struct Grid { unsigned char reserved[0x950]; unsigned char cells[][95]; };

int GetMenuEntryStatus(struct Grid *state, int row, int column) {
    return state->cells[row][column];
}
