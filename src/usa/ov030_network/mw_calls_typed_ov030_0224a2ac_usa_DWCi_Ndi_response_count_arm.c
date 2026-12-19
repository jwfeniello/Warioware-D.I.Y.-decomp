

struct Req {
    int pad[4];
    int *count;
};

extern int target_02246fc0(void *, char **), target_0224a74c(char *, int);

int ov030_0224a2ac_usa_DWCi_Ndi_response_count(void *res, struct Req *req) {
    char *body;
    int size = target_02246fc0(res, &body);
    if (size >= 0) {
        *req->count = target_0224a74c(body, size);
        return *req->count >= 0;
    }
    return 0;
}
