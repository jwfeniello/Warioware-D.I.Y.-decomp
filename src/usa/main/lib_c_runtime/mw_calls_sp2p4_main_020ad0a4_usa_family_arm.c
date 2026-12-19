/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define atoi main_020ad0a4_usa_family
#define strtol target_020acfdc_a1000
/* NAMES END */
extern int strtol(const char *text, char **end, int base);

int atoi(const char *text) {
    return strtol(text, 0, 10);
}
