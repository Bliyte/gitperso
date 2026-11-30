*This project has been created as part of the 42 curriculum by clrenaul.*

# Get Next Line

## Description

**Get Next Line** is a project from the 42 curriculum that introduces file descriptor reading and static variables in C.

The goal is to develop a function called `get_next_line()` that reads and returns a line from a file descriptor, one line at a time.

Unlike standard reading functions, `get_next_line()` preserves the remaining content between successive calls, allowing the program to continue reading exactly where it left off.

The function must handle different buffer sizes, files of various lengths, and standard input.

## Features

- Read a file descriptor one line at a time.
- Return lines including the newline character (`\n`), when present.
- Preserve unread content between function calls.
- Handle different `BUFFER_SIZE` values.
- Support both regular files and standard input.
- Return `NULL` when there is nothing left to read or an error occurs.

## Instructions

### Compilation

Compile the project using `cc`:

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c -o gnl
```

You can specify a custom buffer size using the `-D BUFFER_SIZE` flag:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

The project also works without specifying a buffer size, using the default value defined in the source code.

### Usage

Include the header in your C program:

```c
#include "get_next_line.h"
```

Example:

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("test.txt", O_RDONLY);
    if (fd < 0)
        return (1);

    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

## Algorithm

The main challenge of this project is to read a file one line at a time without losing the remaining content between successive calls.

To achieve this, the implementation uses a **static variable** to preserve the unread data between function calls.

The algorithm can be divided into several steps:

1. **Read:** The `read()` function reads a chunk of data from the file descriptor, using a buffer whose size is determined by `BUFFER_SIZE`.

2. **Store:** The newly read data is appended to the previously stored content. Reading continues until a newline character (`\n`) is found or the end of the file is reached.

3. **Extract:** Once a complete line is available, the function extracts the first line from the stored content, including the newline character when present.

4. **Preserve:** The remaining content, located after the extracted line, is kept in the static variable for the next function call.

5. **Return:** The extracted line is returned to the caller. If there is no remaining content and no more data can be read, the function returns `NULL`.

### Why use a static variable?

A static variable retains its value between function calls, unlike a regular local variable, which is recreated each time the function is called.

This makes it possible to preserve unread data without using global variables, which are forbidden by the subject.

### Algorithm justification

This approach avoids reading the entire file into memory before processing it.

Instead, it reads only the necessary amount of data to retrieve the next line, while keeping any additional content for subsequent calls.

The use of a static variable is therefore essential to maintaining the reading state between calls while respecting the project's constraints.

## Project Structure

| File | Description |
|---|---|
| `get_next_line.c` | Main function and line extraction logic |
| `get_next_line_utils.c` | Helper functions used by the main implementation |
| `get_next_line.h` | Function prototypes and required definitions |

## Resources

- [42 Get Next Line Subject](https://cdn.intra.42.fr/pdf/pdf/960/get_next_line.en.pdf)
- [Linux Manual - read()](https://man7.org/linux/man-pages/man2/read.2.html)
- [Linux Manual - malloc()](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [Static Variables in C](https://en.cppreference.com/w/c/language/storage_duration.html)

### AI Usage

AI tools were used to help understand the project requirements, clarify programming concepts related to static variables and file descriptors, and structure the project documentation.

All implementation decisions and code should be understood and verified by the student.
