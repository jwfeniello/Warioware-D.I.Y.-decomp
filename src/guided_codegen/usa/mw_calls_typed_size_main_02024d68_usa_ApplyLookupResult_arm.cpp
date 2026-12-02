struct Key {
  int a, b;
};
struct Result {
  int a, b, c;
};
extern "C" {
int target_02024a88(void *, Result *, Key *);
int target_02024db4(void *, Result *, int);
}

extern "C" int main_02024d68_usa_ApplyLookupResult(void *s, Key key, int mode) {
  Result result;
  if (!target_02024a88(s, &result, &key))
    return 2;
  return target_02024db4(s, &result, mode);
}
