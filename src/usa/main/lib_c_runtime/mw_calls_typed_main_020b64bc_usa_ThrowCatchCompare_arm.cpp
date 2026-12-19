/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ThrowCatchCompare main_020b64bc_usa_ThrowCatchCompare
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* Whether `catch (wanted)` takes an exception of type `thrown`; both are type
 * names. NULL stands for catch (...). Letters: 'P' pointer, 'R' reference,
 * 'K' const, 'V' volatile, 'v' void. The name of a class lists itself and its
 * base classes, each as !name!distance! ('*' at the start: a pointer to it);
 * `offset` gets the distance of the one that fits. */
extern "C" int ThrowCatchCompare(const u8 *thrown, const u8 *wanted, int *offset) {
    const u8 *position = wanted;

    *offset = 0;
    if (!wanted) {
        return TRUE;
    }
    if (*position == 'P') {
        /* void * takes every pointer */
        ++position;
        if (*position == 'V') {
            ++position;
        }
        if (*position == 'K') {
            ++position;
        }
        if (*position == 'v' && (*thrown == 'P' || *thrown == '*')) {
            return TRUE;
        }
        position = wanted;
    }
    if (*thrown == '!' || *thrown == '*') {
        if (*thrown++ != *position++) {
            return FALSE;
        }
        for (;;) {
            for (;;) {
                if (*thrown != *position++) {
                    break;
                }
                if (*thrown++ == '!') {
                    int distance = 0;
                    while (*thrown != '!') {
                        distance = distance * 10 + *thrown++ - '0';
                    }
                    *offset = distance;
                    return TRUE;
                }
            }
            /* not this class: skip the rest of its name and the distance */
            while (*thrown++ != '!') {
            }
            while (*thrown++ != '!') {
            }
            if (!*thrown) {
                return FALSE;
            }
            position = wanted + 1;
        }
    }
    /* Pointers and references: the catch may add const and volatile. */
    while ((*thrown == 'P' || *thrown == 'R') && *thrown == *position) {
        ++thrown;
        ++position;
        if (*position == 'K') {
            if (*thrown == 'K') {
                ++thrown;
            }
            ++position;
        }
        if (*thrown == 'K') {
            return FALSE;
        }
        if (*position == 'V') {
            if (*thrown == 'V') {
                ++thrown;
            }
            ++position;
        }
        if (*(const volatile u8 *)thrown == 'V') { /* the code reads it again */
            return FALSE;
        }
    }
    while (*thrown == *position) {
        if (!*thrown) {
            return TRUE;
        }
        ++thrown;
        ++position;
    }
    return FALSE;
}
