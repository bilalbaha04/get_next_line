*This project has been created as part of the 42 curriculum by bbaha.*

# get_next_line
<img width="125" height="125" alt="get_next_line" src="https://github.com/user-attachments/assets/f63134d4-6d26-4047-bbf1-a93e0e8dc10c" />

## Description

`get_next_line` is a C function that returns one line at a time from a file descriptor, each time it is called. The returned line includes the terminating `\n` (except possibly for the last line of a file). When there is nothing left to read, or when an error occurs, it returns `NULL`.

The goal of the project is to learn about:

- Static variables and how they keep state between function calls.
- File descriptors and the `read` system call.
- Dynamic memory allocation and avoiding memory leaks.
- Working with a buffer of unknown size, set at compile time with `BUFFER_SIZE`.

### How it works

1. A `static char *save` keeps whatever was read after a `\n` in the previous call.
2. On each call, the function first uses the content of `save`. If it already contains a full line, no new read is done.
3. Otherwise, it calls `read` in chunks of `BUFFER_SIZE` bytes and appends each chunk to the line being built, until a `\n` is found or the end of the file is reached.
4. Anything after the `\n` in the last chunk is stored in `save` for the next call.

### Files

| File | Content |
|---|---|
| `get_next_line.c` | `get_next_line`, `reader`, `check_save`, `next_l` |
| `get_next_line_utils.c` | `ft_len`, `check_nl`, `check_newl`, `cpy`, `ft_strjoin` |
| `get_next_line.h` | Prototypes, includes and the default `BUFFER_SIZE` |

## Instructions

### Compilation

The buffer size is set at compile time:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

If `-D BUFFER_SIZE` is not given, the header defines a default value of 42.

### Usage

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("file.txt", O_RDONLY);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

The caller must `free` every line returned.

### Testing

Try several buffer sizes (for example `1`, `6`, `42` and `10000000`) and these kinds of files: an empty file, a file without a trailing `\n`, a file with only `\n` characters, and an invalid file descriptor. Check for leaks with:

```bash
valgrind --leak-check=full ./gnl
```

## Resources

- `man 2 read`, `man 3 malloc`, `man 3 free`
- The 42 subject for `get_next_line`
- Peer-learning discussions with other 42 students

### Use of AI

AI (Claude) was used as a reviewer during this project: it helped me understand bugs in my own code, suggested edge cases to test (such as `\n` at the end of a buffer, a very large `BUFFER_SIZE`, and `malloc` failures). I understood and tested the final code myself.
