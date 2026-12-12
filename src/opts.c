#include "opts.h"
#include <argp.h>
#include <string.h>

const char *argp_program_version = "greet 1.0";
const char *argp_bug_address = "<josiahkoome60@gmail.com>";

static char doc[] =
    "greet #1 -- A program that greets the user whose name is `username`";

static char args_doc[] = "username";

static struct argp_option options[] = {
    {"case", 'c', "CASE", 0, "Display greeting in uppercase or lowercase.", 0},
    {"color", 'l', "COLOR", 0, "Set greeting color (red, green, yellow, blue).",
     0},
    {"style", 's', "STYLE", 0,
     "Set text style (bold, italic, underline, strike).", 0},
    {0}};

static error_t parse_opt(int key, char *arg, struct argp_state *state) {
  struct arguments *arguments = state->input;

  switch (key) {
  case 'l':
    if (strcmp(arg, "red") == 0)
      arguments->color = Red;
    else if (strcmp(arg, "blue") == 0)
      arguments->color = Blue;
    else if (strcmp(arg, "green") == 0)
      arguments->color = Green;
    else if (strcmp(arg, "yellow") == 0)
      arguments->color = Yellow;
    else
      argp_error(state, "Invalid color: %s", arg);
    break;

  case 'c':
    if (strcmp(arg, "upper") == 0)
      arguments->t_case = Uppercase;
    else if (strcmp(arg, "lower") == 0)
      arguments->t_case = Lowercase;
    else
      argp_error(state, "Invalid case: %s", arg);
    break;

  case 's':
    if (strcmp(arg, "bold") == 0)
      arguments->style = Bold;
    else if (strcmp(arg, "italic") == 0)
      arguments->style = Italic;
    else if (strcmp(arg, "underline") == 0)
      arguments->style = Underline;
    else if (strcmp(arg, "strike") == 0)
      arguments->style = Strike;
    else
      argp_error(state, "Invalid style: %s", arg);
    break;

  case ARGP_KEY_ARG:
    if (state->arg_num == 0)
      arguments->username = arg;
    else
      argp_usage(state);
    break;

  case ARGP_KEY_END:
    if (state->arg_num < 1)
      argp_usage(state);
    break;

  default:
    return ARGP_ERR_UNKNOWN;
  }

  return 0;
}

struct argp greet_argp = {.options = options,
                          .parser = parse_opt,
                          .args_doc = args_doc,
                          .doc = doc,
                          .children = NULL,
                          .help_filter = NULL,
                          .argp_domain = NULL};
