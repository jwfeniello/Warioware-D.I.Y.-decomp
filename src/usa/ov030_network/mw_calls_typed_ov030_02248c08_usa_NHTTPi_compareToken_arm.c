

#define lower(c) ((((c) >= 'A' && (c) <= 'Z')) ? ((c) + 32) : (c))

int ov030_02248c08_usa_NHTTPi_compareToken(const signed char *left, const signed char *right) {
    while (lower(*left) == lower(*right)) {
        if (!*left || *left == ' ')
            return 0;
        ++left;
        ++right;
    }
    return -1;
}
