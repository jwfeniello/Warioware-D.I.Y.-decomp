
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

int ov030_02246fc0_usa_NHTTP_GetBodyAll(void *res, char **value) {
    if (!M2C_FIELD(res, int *, 8) || !M2C_FIELD(res, int *, 4))
        return -1;
    *value = M2C_FIELD(res, char **, 24);
    return M2C_FIELD(res, int *, 4);
}
