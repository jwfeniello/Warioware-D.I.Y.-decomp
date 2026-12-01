struct Grid { unsigned char reserved[0xb961]; signed char cells[][32]; };

int main_02031538_usa_game_accessor(struct Grid *state, int row, int column) {
    return state->cells[row][column];
}
