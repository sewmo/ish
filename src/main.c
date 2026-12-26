#include "../include/args.h"
#include "../include/funcs.h"

int main(int argc, char **argv) {
  ish_parse_args(argc, argv);
  ish_loop();
  return 0;
}

