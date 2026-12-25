/* The C library's string functions, for sources whose retail code has them
 * expanded in place. mwccarm does that (strcpy of a constant text, memset of a
 * known size) only for declarations that come from a header named string.h. */
#ifndef WWDIY_MSL_STRING_H
#define WWDIY_MSL_STRING_H

char *strcpy(char *to, const char *from);

#endif
