#include "greet.h"
#include "opts.h"
#include <ctype.h>
#include <stdio.h>

void greet_user(const struct arguments *arguments) {
  const char *color_code = WHITE;
  const char *style_code = BOLD;

  switch (arguments->color) {
  case Red:
    color_code = RED;
    break;
  case Blue:
    color_code = BLUE;
    break;
  case Green:
    color_code = GREEN;
    break;
  case Yellow:
    color_code = YELLOW;
    break;
  case White:
    color_code = WHITE;
    break;
  }

  switch (arguments->style) {
  case Bold:
    style_code = BOLD;
    break;
  case Italic:
    style_code = ITALIC;
    break;
  case Underline:
    style_code = UNDERLINE;
    break;
  case Strike:
    style_code = STRIKE;
    break;
  }

  // Print the first portion of the string (color_code for setting the color,
  // and style code for setting the style)
  printf("%s%s", color_code, style_code);

  switch (arguments->t_case) {
  case Uppercase:
    printf("HELLO ");
    break;
  case Lowercase:
    printf("hello ");
    break;
  default:
    printf("Hello ");
    break;
  }

  for (const unsigned char *p = (const unsigned char *)arguments->username;
       *p != '\0'; p++) {

    int ch;

    if (arguments->t_case == Uppercase)
      ch = toupper(*p);
    else if (arguments->t_case == Lowercase)
      ch = tolower(*p);
    else
      ch = *p;

    putchar(ch);
  }

  printf("%s\n", RESET);
}
