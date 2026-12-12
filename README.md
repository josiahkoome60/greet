# Greet

A customizable command-line greeting utility written in C.

## Features

- Customizable text case (uppercase, lowercase, or original).
- Multiple text colors.
- Multiple text styles.
- Command-line argument parsing using GNU argp.
- Built using CMake.

## Requirements

- GCC or another C compiler.
- CMake 3.16 or later.
- GNU argp (available through glibc on typical Linux systems).

## Building `greet`

1. Clone the repository:

```bash
git clone https://github.com/josiahkoome60/greet.git
cd greet
```

1. Configure the project:

```bash

cmake -S . -B build
```

1. Build the project:

``` bash
cmake --build build
```

## Usage

```bash
./bin/greet USERNAME [OPTIONS]
```

### Options

| Option | Description |
| :--- | :--- |
| `-c, --case CASE` | Choose uppercase, lowercase, or original case. |
| `-l, --color COLOR` | Choose greeting color. |
| `-s, --style STYLE` | Choose text style. |
| `-h, --help` | Display help information. |

#### Available Values

1. Case can be `upper` or `lower`

2. Colors can be `red`, `green`, `blue`, or `yellow`

3. Styles can be `bold`, `italic`, `underline`, or `strike`

### Examples

Default greeting:

```bash

./bin/greet foo
```

Uppercase greeting:

```bash

./bin/greet bar -c upper
```

Green greeting:

```bash
./bin/greet baz -l green
```

Combined formatting:

```bash

./bin/greet john -c upper -l green -s bold

```

To add more than one name, e.g "John Doe", write the username argument in quotes, e.g

```bash
./bin/greet "John Doe" -l red
```

## License

See LICENSE for licensing information.
