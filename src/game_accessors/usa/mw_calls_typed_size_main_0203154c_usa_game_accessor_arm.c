struct Grid { unsigned char reserved[0xb9e1]; signed char cells[][32]; };

int main_0203154c_usa_game_accessor(struct Grid *state, int row, int column) {
    return state->cells[row][column];
}
