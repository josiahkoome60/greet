#include "headers/opts.h"
#include <argp.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

const char *argp_program_version = "greet 1.0";
const char *argp_bug_address = "<josiahkoome60@gmail.com>";

/* Program documentation */
static char doc[] =
    "greet #1 -- A program that greets the user whose name is `username`";

/* The arguments we accept */
static char args_doc[] = "username";

/* Options for our program */
static struct argp_option options[] = {
    {"case", 'c', "CASE", 0,
     "Display the greeting in upper case or lower case, as specified in the "
     "CASE argument."},
    {"color", 'l', "COLOR", 0,
     "Sets the color of the display message (red, green, yellow, or blue) as "
     "specified by the COLOR argument."},
    {"style", 's', "STYLE", 0,
     "Displays text in bold, italic, underline, or strike, as specified by the "
     "STYLE argument."}};

// store our arguments;
struct arguments {
    enum text_case t_case;
    enum color color;
    enum style style;
    char *username;
};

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
            argp_error(
                state,
                "Invalid color `%s`. See greetings --help for more information",
                arg);
        break;
    case 'c':
        if (strcmp(arg, "upper") == 0)
            arguments->t_case = Uppercase;
        else if (strcmp(arg, "lower") == 0)
            arguments->t_case = Lowercase;
        else
            argp_error(
                state,
                "Invalid case `%s`. See greetings --help for more information",
                arg);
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
            argp_error(
                state,
                "Invalid style `%s`. See greetings --help for more information",
                arg);
        break;
    case ARGP_KEY_ARG:
        if (state->arg_num == 0) {
            arguments->username = arg;
        } else {
            argp_usage(state);
        }
        break;
    case ARGP_KEY_END:
        if (state->arg_num < 1)
            argp_usage(state);
        break;
    }
    return 0;
}

static struct argp argp = {options, parse_opt, args_doc, doc};

/* Print the greeting with all requested formatting */
static void greet_user(struct arguments *arguments) {
    const char *color_code;
    const char *style_code;

    /* Select color */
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
    default:
        color_code = "";
        break;
    }

    /* Select style */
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
    default:
        style_code = "";
        break;
    }

    /* Copy username before changing its case */
    char username[strlen(arguments->username) + 1];
    strcpy(username, arguments->username);

    size_t len = strlen(username);

    /* Apply case transformation */
    for (size_t i = 0; i < len; i++)
        if (arguments->t_case == Uppercase)
            username[i] = (char)toupper((unsigned char)username[i]);

    /* Print everything together in upper case or lower case */
    if (arguments->t_case == Uppercase)
        printf("%s%sHELLO %s%s\n", color_code, style_code, username, RESET);
    else if (arguments->t_case == Lowercase)
        printf("%s%shello %s%s\n", color_code, style_code, username, RESET);
    else
        printf("%s%sHello %s%s\n", color_code, style_code, username, RESET);
}

int main(int argc, char *argv[]) {
    struct arguments arguments = {
        .t_case = Original,
        .color = White,
        .style = Bold,
        .username = NULL,
    };
    argp_parse(&argp, argc, argv, 0, 0, &arguments);
    greet_user(&arguments);
    return 0;
}