#ifndef OPTS_H
#define OPTS_H
/* MACROS for printing colored text */
#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define WHITE "\033[37m"
#define BOLD "\033[1m"
#define ITALIC "\033[3m"
#define UNDERLINE "\033[4m"
#define STRIKE "\033[9m"

/* enums for selecting the various user options */
enum text_case { Uppercase, Lowercase, Original };
enum color { Red, Blue, Yellow, Green, White };
enum style { Bold, Italic, Underline, Strike };

struct arguments {
  enum text_case t_case;
  enum color color;
  enum style style;
  char *username;
};

// greet_argp is to be accessed by main.c, but is defined in opts.c
extern struct argp greet_argp;

#endif