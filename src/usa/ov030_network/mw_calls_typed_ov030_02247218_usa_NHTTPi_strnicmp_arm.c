

int ov030_02247218_usa_NHTTPi_strnicmp(const signed char *left, const signed char *right,
                                       int count) {
    int b, a;
    while (count > 0) {
        a = *left++;
        b = *right++;
        if (!a || !b) {
            if (!a && !b)
                count = 0;
            break;
        }
        if (b >= 'A' && b <= 'Z')
            b += 'a' - 'A';
        if (a >= 'A' && a <= 'Z')
            a += 'a' - 'A';
        if (a != b)
            break;
        --count;
    }
    return count;
}
