*This project has been created as part of the 42 curriculum by damuniz.*

# get_next_line

## Description

**get_next_line** is a C function that reads a text file descriptor **one line at a time**. Each call to `get_next_line(fd)` returns the next line, including the terminating `\n` (except for the last line when the file does not end with a newline). When there is nothing left to read, or when an error occurs, it returns `NULL`.

The goal of the project is to learn about:

- **Static variables** and how they keep state between function calls.
- **File descriptors** and the `read()` system call.
- **Dynamic memory management** (`malloc` / `free`) without leaks.
- Reading from regular files, standard input, and any other kind of file descriptor.

Prototype:

```c
char *get_next_line(int fd);
```

Allowed external functions: `read`, `malloc`, `free`.

### Project structure

| File | Purpose |
|------|---------|
| `get_next_line.c` | Main function and its static helpers (mandatory part) |
| `get_next_line_utils.c` | Utility functions (`ft_strlen`, `ft_strchr`, `ft_strjoin`, `ft_substr`, `ft_strlcpy`) |
| `get_next_line.h` | Header: prototypes, includes, default `BUFFER_SIZE` |
| `get_next_line_bonus.c` | Bonus: handles multiple file descriptors at once |
| `get_next_line_utils_bonus.c` | Bonus: utility functions |
| `get_next_line_bonus.h` | Bonus: header |

### Features

- Works with any `BUFFER_SIZE` (1, 42, 9999, 10000000...).
- Reads as little as possible: it stops reading as soon as a newline is found in the stash.
- Works with regular files and standard input.
- No global variables, no `lseek()`, no `libft`.
- **Bonus:** uses a single static variable and manages multiple file descriptors simultaneously, alternating between them without losing each one's reading state.

## Instructions

### Compilation

The project must compile with the usual flags, with or without `-D BUFFER_SIZE`. If it is not defined, the default value is **42** (defined in the header).

**Mandatory part:**

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

**Bonus part:**

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus
```

Without the flag (uses the default `BUFFER_SIZE`):

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c -o gnl
```

> `main.c` is your own test file; it is not part of the submission.

### Usage example

```c
#include "get_next_line.h"

int	main(int argc, char **argv)
{
	int		fd;
	char	*line;

	if (argc != 2)
		return (0);
	fd = open(argv[1], O_RDONLY);
	if (fd == -1)
		return (0);
	line = get_next_line(fd);
	while (line != NULL)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

Run it:

```bash
./gnl file.txt
```

Reading from standard input:

```bash
echo "hello" | ./gnl /dev/stdin
```

### Memory check

```bash
valgrind --leak-check=full ./gnl file.txt
```

## Algorithm

The implementation uses a **static stash** (a `char *` that persists between calls) to store the data that was read from the file descriptor but not yet returned to the caller. Each call to `get_next_line` follows three steps, each handled by a dedicated function:

1. **`ft_read_stash`**: allocates a buffer of `BUFFER_SIZE + 1` bytes and calls `read()` in a loop, appending what was read to the stash with `ft_strjoin`. The loop stops as soon as the stash contains a newline (`ft_strchr`), when `read()` returns `0` (end of file), or when it returns `-1` (error: everything is freed and `NULL` is returned).
2. **`ft_get_line`**: scans the stash up to the first `\n` (or the end of the string) and extracts that segment with `ft_substr`. The newline is included in the returned line.
3. **`ft_new_stash`**: builds a new stash containing only what comes **after** the returned line, and frees the old one. If nothing remains, the stash becomes `NULL`.

### Why this approach?

- **A static stash** is the simplest way to keep state between calls without global variables, which are forbidden.
- **Reading in chunks of `BUFFER_SIZE` and stopping at the first newline** respects the subject's requirement of reading as little as possible and never reading the whole file at once.
- **Separating the logic into three small functions** (read, extract, trim) keeps each function short and easy to test, and complies with the Norm.
- **Because the stash grows only as needed**, the function behaves correctly for any `BUFFER_SIZE`: with a very small value it just calls `read()` more times, and with a very large value a single `read()` may fill the stash with many lines, which are then returned one by one over the following calls.
- **Cleanup on every failure path** (failed `malloc`, failed `read`) ensures there are no memory leaks.

### Bonus: multiple file descriptors

The bonus version replaces the single static pointer with a **static array of pointers indexed by file descriptor** (`static char *stash[1024]`). This is still **one static variable**, and each descriptor keeps its own independent stash. This allows calls like `fd 3 → fd 4 → fd 5 → fd 3 ...` without mixing up the reading state or returning lines from the wrong file.

## Resources

### References

- `man 2 read`, `man 3 malloc`, `man 3 free`
- [GNU C Library: File Descriptors](https://www.gnu.org/software/libc/manual/html_node/Low_002dLevel-I_002fO.html)
- [Static variables in C: GeeksforGeeks](https://www.geeksforgeeks.org/static-variables-in-c/)
- [Valgrind documentation](https://valgrind.org/docs/manual/manual.html)
- 42 Norm and the project subject (version 14.3)

### Use of AI

AI was used only as a support tool for **documentation**: it helped write and structure this `README.md` from the project subject and the existing source files. The code was written by me, and the logic of the algorithm was developed and understood by me through reasoning and peer learning.
