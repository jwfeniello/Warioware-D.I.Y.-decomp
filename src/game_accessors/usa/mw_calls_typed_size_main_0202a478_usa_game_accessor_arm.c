struct Grid { unsigned char reserved[0x950]; unsigned char cells[][95]; };

void main_0202a478_usa_game_accessor(struct Grid *state, int row, int column, unsigned char value) {
    state->cells[row][column] = value;
}
