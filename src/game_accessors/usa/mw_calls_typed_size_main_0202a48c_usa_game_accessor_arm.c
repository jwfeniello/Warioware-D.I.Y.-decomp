struct Grid { unsigned char reserved[0x950]; unsigned char cells[][95]; };

int main_0202a48c_usa_game_accessor(struct Grid *state, int row, int column) {
    return state->cells[row][column];
}
