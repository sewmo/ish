#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <getopt.h>

void ish_print_usage(void) {
  printf("Usage:\n");
  printf("  ish [OPTION]...\n");
  printf("Synopsis:\n");
  printf("  Minimalist shell with piping and redirection.\n");
  printf("Description:\n");
  printf("  i(on)sh(ell) is a command-line interpreter that handles the execution of binaries.\n");
  printf("  The input and output streams of a binary can be chained, this is known as piping.\n");
  printf("  Similarly, the output of a binary can be redirected to a file, this is known as redirection.\n");
  printf("  Piping is done with the (|) symbol, while redirection is done with the (>) symbol.\n");
  printf("  Details surrounding possible options can be found in the section below:\n");
  printf("Options:\n");
  printf("  -h, --help    Prints this message.\n");
  printf("Addendum:\n");
  printf("  N/A\n");
}

void ish_parse_args(int argc, char **argv) {
  int opt; bool parsing = true;

  struct option long_options[] = {
    {"help",  no_argument,  0,  'h'}
  };

  while (parsing) {
    opt = getopt_long(argc, argv, "h", long_options, NULL);
    switch (opt) {
      case 'h':
        ish_print_usage();
        exit(0); break;
      case '?':
        fprintf(stderr, "ish: invalid option passed\n");
        ish_print_usage();
        exit(1); break;
      case ':':
        fprintf(stderr, "ish: invalid argument '%s' passed\n", optarg);
        ish_print_usage();
        exit(1); break;
      case -1:
        parsing = false;
        break;
    }
  }
}
