*This project has been created as part of the 42 curriculum by bbaha.*

# get_next_line

<a href="https://projects.intra.42.fr/42cursus-get_next_line/bbaha">
  <img width="100" height="100" alt="get_next_line" src="https://github.com/user-attachments/assets/f63134d4-6d26-4047-bbf1-a93e0e8dc10c" />
</a>

## The project is validated!

<a href="https://projects.intra.42.fr/42cursus-get_next_line/bbaha">
	<img width="125" height="125" alt="Screenshot from 2026-12-14 23-03-52" src="https://github.com/user-attachments/assets/feaee3d3-a94b-4611-a788-dd6f81f992b9" />


## Description

`get_next_line` is a C function that returns one line at a time from a file descriptor, each time it is called. The returned line includes the terminating `\n` (except possibly for the last line of a file). When there is nothing left to read, or when an error occurs, it returns `NULL`.

The goal of the project is to learn about:

- Static variables and how they keep state between function calls.
- File descriptors and the `read` system call.
- Dynamic memory allocation and avoiding memory leaks.
- Working with a buffer of unknown size, set at compile time with `BUFFER_SIZE`.

### How it works

1. A static pointer, `save`, keeps whatever was read after a `\n` in the previous call.
2. On each call, the function first uses the content of `save`. If it already contains a full line, no new read is done.
3. Otherwise, it calls `read` in chunks of `BUFFER_SIZE` bytes and appends each chunk to the line being built, until a `\n` is found or the end of the file is reached.
4. Anything after the `\n` in the last chunk is stored in `save` for the next call.

### Choosing BUFFER_SIZE

`BUFFER_SIZE` is a trade-off. A very small value means many `read` system calls, which is slow. A very large value means fewer system calls, but each call allocates a big buffer, even for a small file. The default value is 42, and it can be changed at compile time.

### Bonus

The bonus version can read from several file descriptors at the same time, without losing the reading position of each one. It uses a single static array of pointers, `save[MAX_FD]`, indexed by the file descriptor, so every fd has its own leftover buffer. You can alternate calls between fds (for example fd 3, then 4, then 3 again) and each one continues from where it stopped. File descriptors outside the range `0` to `MAX_FD - 1` are rejected and the function returns `NULL`.

### Files

| File | Content |
|---|---|
| `get_next_line.c` | `get_next_line` and its static helpers |
| `get_next_line_utils.c` | Helper functions (`ft_len`, `check_nl`, `check_newl`, `cpy`, `ft_strjoin`) |
| `get_next_line.h` | Prototypes, includes and the default `BUFFER_SIZE` |
| `get_next_line_bonus.c` | Bonus version (multiple file descriptors) |
| `get_next_line_utils_bonus.c` | Helper functions for the bonus |
| `get_next_line_bonus.h` | Header for the bonus (also defines `MAX_FD`) |

## Instructions

### Compilation

The buffer size is set at compile time.

Mandatory part:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

Bonus part:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus
```

If `-D BUFFER_SIZE` is not given, the header defines a default value of 42. `main.c` is your own test file and is not part of the submitted project.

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

The caller must `free` every line returned. For the bonus, include `get_next_line_bonus.h` instead.

### Testing

Try several buffer sizes (for example `1`, `6`, `42` and `10000000`) and these kinds of files: an empty file, a file without a trailing `\n`, a file with only `\n` characters, and an invalid file descriptor (`-1`, a closed fd). For the bonus, open two or more files and alternate the calls between them. Check for leaks with:

```bash
valgrind --leak-check=full ./gnl
```

## Resources

- `man 2 read`, `man 2 open`, `man 3 malloc`, `man 3 free`
- The 42 subject for `get_next_line`
- Peer-learning discussions with other 42 students

### Use of AI

AI (Claude) was used as a reviewer and tutor during this project: it helped me understand bugs in my own code, suggested edge cases to test (such as `\n` at the end of a buffer, a very large `BUFFER_SIZE`, `malloc` failures and multiple file descriptors), helped clean up the code to follow the Norm, and helped me review the theory behind `open`, `read`, file descriptors and static variables. I understood and tested the final code myself.
