

struct Request {
    int pad, cancel;
};

struct Q {
    int pad[3];
    struct Request *req;
    int socket;
};
extern struct Q *target_0225585c;
extern void target_02245f6c(), target_02245f0c(), target_02245f80(), target_022471f0();

void ov030_02246c4c_usa_NHTTPi_cancelAllRequests(void) {
    struct Q *p;
    target_02245f6c();
    p = (*(struct Q *volatile *)&target_0225585c);
    if (p && (*(struct Request *volatile *)&p->req)->cancel == 0) {
        (*(struct Request *volatile *)&p->req)->cancel = 1;
        p = (*(struct Q *volatile *)&target_0225585c);
        target_022471f0(p->req, p->socket);
    }
    target_02245f0c();
    target_02245f80();
}
