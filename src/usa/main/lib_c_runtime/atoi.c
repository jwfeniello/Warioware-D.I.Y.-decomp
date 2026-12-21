extern int strtol(const char *text, char **end, int base);

int atoi(const char *text) {
    return strtol(text, 0, 10);
}
