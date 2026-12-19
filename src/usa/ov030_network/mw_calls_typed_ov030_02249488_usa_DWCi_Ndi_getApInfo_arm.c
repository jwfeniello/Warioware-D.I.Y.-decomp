/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define str_00_0000000_00 target_0224f104
#define DWC_GetApInfo target_022163b8
#define DWCi_Ndi_encodeBASE64 target_02248fcc
/* NAMES END */


struct ApText {
    char value[13];
};

struct ApInfo {
    int type, subtype;
    char name[9];
};
extern const struct ApText str_00_0000000_00;
extern struct ApInfo target_02256740, target_02256740_a1;
extern char target_02256748[];
extern int DWC_GetApInfo(struct ApInfo *), target_0224a758(char *, int);
extern void target_0224a734(char *, char *, int), DWCi_Ndi_encodeBASE64(char *, char *, int);

int ov030_02249488_usa_DWCi_Ndi_getApInfo(char *apinfo) {
    struct ApText text = str_00_0000000_00;
    if (DWC_GetApInfo(&target_02256740)) {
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
        DWCi_Ndi_encodeBASE64(apinfo, text.value, 13);
        return 1;
    }
    return 0;
}
