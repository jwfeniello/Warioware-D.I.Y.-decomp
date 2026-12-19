/* The sign bit of a double, 0 for positive numbers. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __signbitd main_020b1630_usa_angr
/* NAMES END */
unsigned int __signbitd(double value) {
    return ((unsigned int *)&value)[1] & 0x80000000;
}
