*This project has been created as part of the 42 curriculum by rhadani.*

# Get Next Line

## Description

**Get Next Line (GNL)** is a project from the 42 curriculum. The goal is to create a function that reads and returns a line from a file descriptor, one line at a time.

The function must work with different file descriptors, including regular files and standard input (`stdin`).

The project introduces important C programming concepts, such as:

- File descriptors and the `read()` system call.
- Static variables.
- Dynamic memory allocation using `malloc()` and `free()`.
- Buffer management.
- String manipulation and memory management.
- Handling multiple file descriptors simultaneously.

### Function Prototype

```c
char *get_next_line(int fd);
```

The function returns:
- A line read from the file descriptor, including the newline character (`\n`) when present.
- `NULL` when there is nothing left to read or when an error occurs.

## Features

### Mandatory Part

- Reads a file descriptor one line at a time.
- Works with different `BUFFER_SIZE` values.
- Returns the newline character as part of the line when present.
- Handles the final line even if it does not end with a newline.
- Uses a static variable to preserve data between function calls.
- Manages memory dynamically and avoids unnecessary memory usage.

### Bonus Part

- Handles multiple file descriptors.
- Preserves the reading state of each file descriptor independently.
- Uses only one static variable, as required by the subject.
- Allows switching between file descriptors without losing previously read data.

## Algorithm and Technical Approach

The main challenge of this project is that `read()` does not read complete lines. It reads a specified number of bytes, which may contain part of a line, one complete line, or several lines.

To solve this problem, the implementation uses a buffer and persistent storage.

### 1. Reading Data

The `read()` function reads up to `BUFFER_SIZE` bytes from the given file descriptor and stores them in a temporary buffer.

The function continues reading until:
- A newline character is found.
- The end of the file is reached.
- An error occurs.

### 2. Storing Data

A static variable preserves the data between calls to `get_next_line()`.

Each new chunk read from the file descriptor is appended to the previously stored data.

This ensures that incomplete lines are not lost when a function call ends.

### 3. Extracting a Line

Once a newline is found, the implementation extracts the first complete line from the stored data.

The returned line includes `\n` when one exists.

If the end of the file is reached and some data remains without a final newline, that remaining data is returned as the last line.

### 4. Updating the Stored Data

After extracting a line, the implementation keeps the remaining characters for the next function call.

The memory used by the previous stored string is released when it is no longer needed.

This prevents already returned data from being read again.

### 5. Multiple File Descriptors (Bonus)

For the bonus part, the implementation must preserve separate reading states for different file descriptors.

This allows calls to alternate between file descriptors without mixing their data.

For example:

```c
get_next_line(fd1);
get_next_line(fd2);
get_next_line(fd3);
get_next_line(fd1);
```

Each file descriptor continues from its own previously stored data.

### Why This Algorithm?

This approach was selected because it:
- Reads only the amount of data needed to find the next line.
- Avoids reading the entire file into memory.
- Preserves incomplete lines between function calls.
- Handles different buffer sizes.
- Supports simultaneous reading from multiple file descriptors in the bonus part.

## Instructions

### Compilation

The project can be compiled using the following command:

**Mandatory part:**

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c
```

**Bonus part:**

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line_bonus.c get_next_line_utils_bonus.c
```

You can change `BUFFER_SIZE` to test different buffer sizes.

The project must also compile without explicitly defining `BUFFER_SIZE`, using the default value defined in the header.

### Usage Example

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("test.txt", O_RDONLY);
    if (fd < 0)
        return (1);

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

Compile the example together with the mandatory source files and run the executable.

**Important:** The caller is responsible for freeing each returned line.

## Resources

The following resources were useful for understanding the concepts involved in this project:

- [Linux `read()` manual](https://man7.org/linux/man-pages/man2/read.2.html) — Understanding how data is read from file descriptors.
- [Linux `open()` manual](https://man7.org/linux/man-pages/man2/open.2.html) — Understanding file descriptors and opening files.
- [Linux `close()` manual](https://man7.org/linux/man-pages/man2/close.2.html) — Understanding how to close file descriptors.
- [Linux `malloc()` manual](https://man7.org/linux/man-pages/man3/malloc.3.html) — Understanding dynamic memory allocation.
- [Static variables in C](https://en.cppreference.com/w/c/language/storage_duration.html) — Understanding static storage duration.
- The official 42 Get Next Line subject.

### AI Usage

AI tools were used as learning and support resources during this project.

They were used to:
- Explain concepts such as file descriptors, `read()`, static variables, buffers, and dynamic memory allocation.
- Clarify pointer manipulation and double pointers.
- Help understand the logic behind the algorithm.

The implementation was studied, tested, and reviewed as part of the learning process.

## Project Structure

```text
get_next_line/
│
├── get_next_line.c
├── get_next_line_utils.c
├── get_next_line.h
│
├── get_next_line_bonus.c
├── get_next_line_utils_bonus.c
├── get_next_line_bonus.h
│
└── README.md
```

---

**42 — Get Next Line**