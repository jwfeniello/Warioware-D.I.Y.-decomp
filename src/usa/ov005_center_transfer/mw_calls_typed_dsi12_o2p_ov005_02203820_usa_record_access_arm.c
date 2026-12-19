/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetStringLength ov005_02203820_usa_record_access
/* NAMES END */
/* A std::string of the C++ library: bit 0 of the first byte says whether the
 * text is in a block of its own (length in the second word) or inside the
 * object (length in the other seven bits). */
typedef struct CenterString {
    int header;
    unsigned int length;
} CenterString;

/* Its length. */
unsigned int GetStringLength(CenterString *string) {
    if (((unsigned int) (string->header << 0x1F) >> 0x1F) == 0) {
        return (unsigned int) (*(unsigned char *) string << 0x18) >> 0x19;
    }
    return string->length;
}
