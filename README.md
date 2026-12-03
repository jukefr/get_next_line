# get_next_line

42 school `get_next_line` project: C function (`char *get_next_line(int fd)`) that reads and returns one line at a time from a file descriptor, preserving unread bytes between calls.

![42](https://img.shields.io/badge/42-School-000000?style=flat-square&logo=42&logoColor=white)
![C](https://img.shields.io/badge/C-A8B9CC?style=flat-square&logo=c&logoColor=black)
[![License](https://img.shields.io/badge/license-GPL--3.0-blue?style=flat-square)](https://github.com/jukefr/get_next_line/blob/master/LICENSE)
[![Ko-fi](https://img.shields.io/badge/Ko--fi-Support-FF5E5B?style=flat-square&logo=ko-fi&logoColor=white)](https://ko-fi.com/cmoswipe)

## Usage

Include `get_next_line.h` and compile `get_next_line.c` and `get_next_line_utils.c` alongside your program. Override `BUFFER_SIZE` at compile time if needed (defaults to `123` in `get_next_line.h`):

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c -o app
```

See [jukefr/get_next_line_tests](https://github.com/jukefr/get_next_line_tests) for the companion Unity test suite.

## License

GPL-3.0-or-later. See [LICENSE](./LICENSE).
