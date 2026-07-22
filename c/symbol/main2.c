int global = 9;

static int stat_global;
static int init_stat_global = 10;

extern int ext_global;

void foo(void) {
  return;
}

int main(void) {
  return global;
}
