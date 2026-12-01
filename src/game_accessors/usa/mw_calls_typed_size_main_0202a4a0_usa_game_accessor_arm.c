struct Grid { unsigned char reserved[0xa8b]; unsigned char cells[][3]; };

void main_0202a4a0_usa_game_accessor(struct Grid *state, int row, int column, unsigned char value) {
    state->cells[row][column] = value;
}
