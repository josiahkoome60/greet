#include "greet.h"
#include "opts.h"
#include <argp.h>

extern struct argp greet_argp;

int main(int argc, char *argv[]) {
  struct arguments arguments = {
      .t_case = Original, .color = White, .style = Bold, .username = NULL};

  argp_parse(&greet_argp, argc, argv, 0, 0, &arguments);

  greet_user(&arguments);

  return 0;
}
