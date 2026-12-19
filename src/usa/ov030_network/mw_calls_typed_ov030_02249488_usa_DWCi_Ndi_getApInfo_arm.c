

struct ApText {
    char value[13];
};

struct ApInfo {
    int type, subtype;
    char name[9];
};
extern const struct ApText target_0224f104;
extern struct ApInfo target_02256740, target_02256740_a1;
extern char target_02256748[];
extern int target_022163b8(struct ApInfo *), target_0224a758(char *, int);
extern void target_0224a734(char *, char *, int), target_02248fcc(char *, char *, int);

int ov030_02249488_usa_DWCi_Ndi_getApInfo(char *apinfo) {
    struct ApText text = target_0224f104;
    if (target_022163b8(&target_02256740)) {
        int type = target_02256740_a1.type;
        if (type >= 0 && type < 10)
            text.value[1] = type + 48;
        else if (type >= 10 && type < 100)
            target_0224a758(text.value, type);
        if (target_02256740_a1.type == 4 || target_02256740_a1.type == 8) {
            int subtype = target_02256740_a1.subtype;
            if (subtype >= 0 && subtype < 10)
                text.value[3] = subtype + 48;
            target_0224a734(text.value + 4, target_02256748, 9);
        }
        target_02248fcc(apinfo, text.value, 13);
        return 1;
    }
    return 0;
}
