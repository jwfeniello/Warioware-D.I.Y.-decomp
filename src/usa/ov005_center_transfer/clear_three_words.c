/* An empty std::string: three zero words. */
void ClearThreeWords(int *string) {
    unsigned int i;

    i = 0;
    do {
        string[i] = 0;
        i += 1;
    } while (i < 3U);
}
