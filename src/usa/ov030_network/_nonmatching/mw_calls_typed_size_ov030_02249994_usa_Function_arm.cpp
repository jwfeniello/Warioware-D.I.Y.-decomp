/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define str_User_Agent_02252128 target_02252128
#define str_gamecd_02252134 target_02252134
#define str_rhgamecd target_0225213c
#define str_passwd_02252148 target_02252148
#define str_token_02252150 target_02252150
#define str_userid_02252158 target_02252158
#define str_macadr_02252160 target_02252160
#define str_action_02252168 target_02252168
#define str_attr1 target_02252170
#define str_attr2 target_02252178
#define str_attr3 target_02252180
#define str_apinfo_02252188 target_02252188
#define str_optionallogdata target_02252190
#define HttpCreateRequest target_022464ec
#define DWCi_Ndi_encodeBASE64 target_02248fcc
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

extern "C" {
extern u8 target_0225677c[];
extern u8 target_02256788[];
extern s32 target_022566b0;
extern void *(*target_022566a0)(u32 size, u32 align);
extern void (*target_022566b4)(void *p);
extern u32 target_022566ac;
extern void *target_022566a4;
extern char target_02252108[];
extern char str_User_Agent_02252128[];
extern u8 target_0225671c[];
extern char str_gamecd_02252134[];
extern u8 target_022566c8[];
extern char str_rhgamecd[];
extern char str_passwd_02252148[];
extern u8 target_02256700[];
extern void *target_0225669c;
extern char str_token_02252150[];
extern char str_userid_02252158[];
extern char str_macadr_02252160[];
extern u8 target_022566d4[];
extern char str_action_02252168[];
extern void *target_022566bc[3];
extern char str_attr1[];
extern char str_attr2[];
extern char str_attr3[];
extern u32 target_02256698;
extern char str_apinfo_02252188[];
extern u8 target_022566e8[];
extern u8 target_022567a0[];
extern char str_optionallogdata[];
s32 target_02249588(void *a, void *b);
s32 target_0224a620(void);
void *HttpCreateRequest(void *h, s32 one, void *a, void *b, void *fn, void *obj);
void target_0224a668(void);
s32 target_02245d44(void *req, const char *s, s32 v);
s32 target_02245cac(void *req, const char *s, void *v);
s32 target_02245cd0(void *req, const char *s, const void *v);
void target_02249968(void *obj, void *req);
s32 target_0224a708(const char *s);
void target_0224a720(void *dst, s32 c);
void DWCi_Ndi_encodeBASE64(void *dst, const char *src, s32 n);
void target_02249638(void);
}

extern "C" s32 ov030_02249994_usa_Function(void **outObj, void **outReq, void *param, void *a3,
                                           void *a4, const char *extra)
{
    u32 *obj;
    void *req;

    if (target_02249588(target_0225677c, target_02256788) == 0) {
        target_022566b0 = 8;
        return 0;
    }
    obj = (u32 *)target_022566a0(0x24, 4);
    if (obj == 0) {
        target_022566b0 = 1;
        return 0;
    }
    obj[2] = target_022566ac;
    obj[3] = 0;
    if (target_0224a620() == 0) {
        target_022566b4(obj);
        target_022566b0 = 2;
        return 0;
    }
    req = HttpCreateRequest(target_022566a4, 1, a3, a4, (void *)target_02249638, obj);
    if (req == 0) {
        target_0224a668();
        target_022566b4(obj);
        target_022566b0 = 3;
        return 0;
    }
    *outObj = obj;
    *outReq = req;
    if (target_02245d44(req, target_02252108, 1) == 0) goto fail;
    if (target_02245cac(req, str_User_Agent_02252128, target_0225671c) == 0) goto fail;
    if (target_02245cd0(req, str_gamecd_02252134, target_022566c8) == 0) goto fail;
    if (target_02245cd0(req, str_rhgamecd, target_0225677c) == 0) goto fail;
    if (target_02245cd0(req, str_passwd_02252148, target_02256700) == 0) goto fail;
    if (target_02245cd0(req, str_token_02252150, target_0225669c) == 0) goto fail;
    if (target_02245cd0(req, str_userid_02252158, target_02256788) == 0) goto fail;
    if (target_02245cd0(req, str_macadr_02252160, target_022566d4) == 0) goto fail;
    if (target_02245cd0(req, str_action_02252168, param) == 0) goto fail;
    if (target_022566bc[0] != 0) {
        if (target_02245cd0(req, str_attr1, target_022566bc[0]) == 0) goto fail;
    }
    if (target_022566bc[1] != 0) {
        if (target_02245cd0(req, str_attr2, target_022566bc[1]) == 0) goto fail;
    }
    if (target_022566bc[2] != 0) {
        if (target_02245cd0(req, str_attr3, target_022566bc[2]) == 0) goto fail;
    }
    if (target_02256698 != 0) {
        if (target_02245cd0(req, str_apinfo_02252188, target_022566e8) == 0) goto fail;
    }
    if (extra != 0) {
        s32 n = target_0224a708(extra);
        if (n > 0x40) {
            target_022566b0 = 7;
            target_02249968(obj, req);
            return 0;
        }
        target_0224a720(target_022567a0, 0x59);
        DWCi_Ndi_encodeBASE64(target_022567a0, extra, n);
        if (target_02245cd0(req, str_optionallogdata, target_022567a0) == 0) goto fail;
    }
    return 1;
fail:
    target_02249968(obj, req);
    target_022566b0 = 1;
    return 0;
}
