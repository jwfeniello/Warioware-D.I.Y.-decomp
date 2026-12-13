/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemCopyBytes main_020a8c44_usa_indexed_structs
/* NAMES END */
typedef unsigned int u32;

typedef _Bool bool;

char * MemCopyBytes(char *a0, char *a1, unsigned int a2)
{char *dst=a0;if(a2){do{*dst++=*a1++;}while(--a2);}return a0;}
