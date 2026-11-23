*This project has been created as part of the 42 curriculum by damuniz.*

# Get Next Line — Reading a Line from a File Descriptor

## Description

**Get Next Line** is a foundational project of the 42 Common Core curriculum. Its core objective is to implement a C function (`get_next_line`) that reads and returns a single line at a time from a given file descriptor (`fd`).

Because reading sequentially in C without buffered standard library helpers (`fgets`, `getline`) or forbidden primitives (`lseek()`, global variables, `libft`) requires preserving unread bytes across separate function calls, implementing this routine provides a deep understanding of low-level software mechanics: static storage duration, POSIX `read()` system call behavior, dynamic heap allocation, and strict memory leak prevention.

The repository is structured into two parts:

- **Mandatory Part:** Single-descriptor line reader (`get_next_line.c`, `get_next_line_utils.c`, `get_next_line.h`) returning each line including its terminating delimiter (`SEP`, defaulting to `\n`), or `NULL` on EOF or error.
- **Bonus Part:** Multi-descriptor line reader (`get_next_line_bonus.c`, `get_next_line_utils_bonus.c`, `get_next_line_bonus.h`) capable of interleaving reads across several open file descriptors simultaneously using a single static variable.

---

## Instructions

### System Requirements

Ensure the following tools are installed on your system before building:

- A C compiler (`cc`)
- Valgrind (optional, for memory leak verification)

### Compilation

This project does not require a `Makefile`. Compile the source files directly with your own test `main.c` using the `-Wall -Wextra -Werror` flags. You may pass `-D BUFFER_SIZE=n` to configure the `read()` chunk size, or omit it to use the default value defined in the header:

| Build Target       | Command                                                                                              |
|--------------------|------------------------------------------------------------------------------------------------------|
| **Mandatory**      | `cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl`     |
| **Bonus**          | `cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus` |
| **Default Buffer** | `cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c -o gnl`                       |

### Usage in External Projects

To integrate `get_next_line` into your C program, include `"get_next_line.h"` (or `"get_next_line_bonus.h"`), call `get_next_line(fd)` in a loop, and `free()` each returned line once processed:

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("example.txt", O_RDONLY);
	if (fd < 0)
		return (1);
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

Build and run the example:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
./gnl
```

To read from standard input, pass `0` as the file descriptor (`get_next_line(0)`).

---

## Architecture, Algorithm & Reference

### 1. File Organization

| File                          | Role                                                                                   |
|-------------------------------|----------------------------------------------------------------------------------------|
| `get_next_line.h`             | Function prototype, standard headers (`<unistd.h>`, `<stdlib.h>`), `BUFFER_SIZE`, `SEP` |
| `get_next_line.c`             | Public `get_next_line()` entry point and static helpers (`ft_read_stash`, `ft_get_line`, `ft_new_stash`) |
| `get_next_line_utils.c`       | String and memory helpers (`ft_strlen`, `ft_strchr`, `ft_strjoin`, `ft_substr`, `ft_strlcpy`)         |
| `get_next_line_bonus.h`       | Bonus header definitions                                                               |
| `get_next_line_bonus.c`       | Multi-descriptor `get_next_line()` implementation using a single static variable       |
| `get_next_line_utils_bonus.c` | Auxiliary string utilities for the bonus build                                         |

### 2. Core Functions & Static Helpers

| Function        | Visibility | Behavior                                                                                  |
|-----------------|------------|-------------------------------------------------------------------------------------------|
| `get_next_line` | Public     | Validates `fd` and `BUFFER_SIZE`, manages `static char *stash`, and coordinates the 3-step pipeline |
| `ft_read_stash` | `static`   | Reads `BUFFER_SIZE` chunks via `read()` into a heap buffer until `SEP` is found or EOF is reached |
| `ft_get_line`   | `static`   | Extracts and allocates the next line from `stash` up to and including `SEP` (or `\0` at EOF) |
| `ft_new_stash`  | `static`   | Slices remaining unread bytes after `SEP` into a new `stash` and frees the previous buffer |
| `ft_strlen`     | Public     | Computes string length excluding the terminating `'\0'` byte                              |
| `ft_strchr`     | Public     | Searches `stash` for the delimiter character `SEP`                                        |
| `ft_strjoin`    | Public     | Concatenates the accumulated `stash` with the newly read `buffer` and frees the old `stash` |
| `ft_substr`     | Public     | Allocates a bounded substring used to extract lines and preserve leftover stash bytes     |
| `ft_strlcpy`    | Public     | Copies a string into a buffer with a size limit.                                          |

### 3. Algorithm & Justification

Because `read()` operates on fixed byte counts (`BUFFER_SIZE`) rather than line boundaries, a single `read()` call can return a partial line, an exact line, or multiple lines at once. To satisfy the requirement of reading as little as possible per call without loading the entire file upfront, the algorithm uses a **persistent static stash** processed in three stages:

1. **Chunked Accumulation (`ft_read_stash`):**
   - Allocates a temporary `buffer` of `(size_t)BUFFER_SIZE + 1` bytes on the heap.
   - Loops while `bytes > 0 && !ft_strchr(stash, SEP)`, reading `BUFFER_SIZE` bytes per iteration.
   - If `read()` returns `-1`, frees both `buffer` and `stash` immediately and returns `NULL`.
   - Null-terminates `buffer[bytes] = '\0'`; breaks out of the loop when `bytes == 0` (EOF) so any buffered characters remaining in `stash` are still emitted.
   - Appends `buffer` onto `stash` via `ft_strjoin()`, freeing `buffer` once the loop finishes.
2. **Line Extraction (`ft_get_line`):**
   - Scans `stash` up to `SEP` or `\0`, advancing one extra index when `SEP` is matched so the delimiter is preserved in the output string.
   - Allocates and returns the exact line substring via `ft_substr(stash, 0, i)`.
3. **Stash Advancement (`ft_new_stash`):**
   - Locates `SEP` in `stash`. If no `SEP` exists (final line without newline) or `stash[i + 1] == '\0'`, frees `stash` and returns `NULL`.
   - Otherwise extracts the remaining suffix starting at `i + 1` with `ft_substr()`, frees the consumed `stash`, and returns the updated pointer for subsequent calls.

### Design & Implementation Details

- **42 Norm Adherence:** Internal pipeline functions (`ft_read_stash`, `ft_get_line`, `ft_new_stash`) are declared `static` inside `get_next_line.c`, keeping each function under 25 lines and cleanly separated from `get_next_line_utils.c`.
- **Heap-Allocated Read Buffer:** Allocating `buffer` dynamically with `(size_t)BUFFER_SIZE + 1` prevents stack overflow for large `BUFFER_SIZE` values (e.g., `10000000`) while remaining valid down to `BUFFER_SIZE=1`.
- **Minimal Syscall Overhead:** Checking `!ft_strchr(stash, SEP)` before each `read()` guarantees the loop stops immediately once a complete line is buffered, supporting files, pipes, and interactive `stdin` streams.
- **Single Static Variable & Bonus Scaling:** State persistence relies exclusively on one `static` variable—a `char *` pointer in the mandatory part and an array of pointers indexed by `fd` in the bonus part—allowing concurrent, non-interfering reads across multiple open descriptors (`fd 3`, `fd 4`, `fd 5`, etc.).
- **Known Trade-offs:** Repeatedly joining chunks with `ft_strjoin()` copies the growing `stash` on every `read()` iteration, resulting in $O(n^2 / \text{BUFFER\_SIZE})$ byte copies on extremely long lines; additionally, if `ft_substr()` inside `ft_new_stash()` fails under simulated `malloc` exhaustion after `ft_get_line()` has already allocated `line`, `line` is not freed on that failure path.

---

## Resources

### References & Documentation

- **Linux Man Pages (Section 2 & 3)** — System call and memory allocation specifications (`man 2 read`, `man 3 malloc`, `man 3 free`): <https://man7.org/linux/man-pages/>
- **cppreference C Reference** — C storage duration (`static`) and standard library documentation: <https://en.cppreference.com/w/c>
- **The Linux Programming Interface** — Michael Kerrisk (Chapter 4: File I/O: The Universal I/O Model)
- **GNU C Manual** — Storage-Class Specifiers and static lifetime rules: <https://www.gnu.org/software/gnu-c-manual/>
- **Valgrind Documentation** — Memory leak and invalid read/write verification: <https://valgrind.org/docs/manual/>

### Use of AI

AI was used during the project strictly as a learning aid and verification assistant:

- **Concept Breakdown:** Clarifying static variable persistence across calls, `read()` return semantics (`-1`, `0`, `> 0`), and stack vs. heap limits for extreme `BUFFER_SIZE` values.
- **Local Testing:** Assisting in designing edge-case test scenarios (empty files, files without trailing `\n`, `BUFFER_SIZE=1`, invalid file descriptors, and interleaved multi-`fd` reads) and checking for leaks with Valgrind.
- **Requirement Verification:** Reviewing file names, function prototypes, and Norm constraints against the 42 subject specification.
- **Documentation:** Helping draft and structure this `README.md` file.

All C source code was written and debugged independently by the author.
