/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DecodeStoreDate ov005_021eff84_usa_range_fields
/* NAMES END */
#include "wwdiy/center.h"

/* Decodes a 3-byte date of a store list (year from 2000, month, day). Bad
 * values are clamped: year at most 2099, month 1-12, day 1-31. */
void DecodeStoreDate(CenterScene *scene, int *year, int *month, int *day, unsigned char *date)
{
    unsigned int y = (unsigned int)date[0];
    unsigned int m = (unsigned int)date[1];
    unsigned int d = (unsigned int)date[2];
    if (99 < y) {
        y = 99;
    }
    if (12 < m) {
        m = 12;
    }
    if (31 < d) {
        d = 31;
    }
    if (m < 1U) {
        m = 1;
    }
    if (d < 1U) {
        d = 1;
    }
    if (year != 0) {
        *year = y + CENTER_YEAR_BASE;
    }
    if (month != 0) {
        *month = m;
    }
    if (day != 0) {
        *day = d;
    }
    return;
}
