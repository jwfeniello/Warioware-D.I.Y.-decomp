struct Slots { unsigned char reserved[0x2a98]; short rows[][3]; };

void main_02028600_usa_game_accessor(struct Slots *state, int row) {
    int i;
    for (i = 0; i < 3; ++i) {
        state->rows[row][i] = 0;
    }
}
