*This project has been created as part of the 42 curriculum by ayennaci.*

# get_next_line

## Description

**get_next_line** is a project from the 42 curriculum that focuses on file handling, memory management, static variables, and linked-list data structures in C.

The objective is to implement a function that reads from a file descriptor and returns one line at a time, including the newline character when present.

The function must preserve unread data between successive calls, allowing the caller to read a file progressively without losing previously buffered characters.

The project also introduces important concepts such as dynamic memory allocation, buffer management, and handling multiple read operations.

## Instructions

### Compilation

The project requires a C compiler and the standard C library.

Compile the source files together with your own test program:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c main.c -o gnl
```

`BUFFER_SIZE` determines the number of bytes requested by each read operation. It can be changed at compilation time.

For example:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 \
get_next_line.c get_next_line_utils.c main.c -o gnl
```

### Execution

Run the compiled program with:

```bash
./gnl
```

The function can be used with different file descriptors, such as:

- A regular file.
- Standard input (`0`).
- A file opened using `open()`.

Example usage:

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int fd;
    char *line;

    fd = open("example.txt", O_RDONLY);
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

The returned line must be freed by the caller to avoid memory leaks.

## Implementation and Technical Choices

### Linked-List-Based Buffer Management

Instead of storing all buffered data in a single static character array, this implementation uses a linked list to manage the data read from the file descriptor.

Each node represents a portion of buffered data and maintains pointers that track the reading progress.

The implementation uses three important pointers:

- `buff`: Points to the allocated buffer containing the data.
- `cur`: Tracks the end of the currently available data.
- `pos`: Tracks the next unread character.

This structure allows the program to manage buffered data without repeatedly shifting characters in memory.

### Static State Management

The implementation uses a static linked-list pointer:

```c
static t_list *head;
```

This pointer preserves the buffering state between calls to `get_next_line()`.

Consequently, unread characters remain available for the next function call instead of being discarded when the function returns.

### Reading Process

The reading process is divided into several stages:

1. **Initialization:** Initialize the linked-list structure when the function is called for the first time.
2. **Buffer inspection:** Check whether unread characters are available in the current buffer.
3. **Newline detection:** Search for a newline character in the buffered data.
4. **Additional reading:** If no newline is available, read more data and append it to the linked list.
5. **Line construction:** Once a complete line is available, calculate its length, allocate the required memory, and copy the characters into the resulting string.
6. **Memory management:** Update the reading positions and clean up consumed buffers while preserving any remaining data.

The process repeats until a complete line is found or the end of the file is reached.

### Line Construction

The `give_me_line()` function is responsible for constructing the resulting string.

It first calculates the number of unread characters available across the relevant linked-list nodes.

It then allocates exactly enough memory for those characters and the terminating null character.

The `help()` function performs the actual copying of characters into the resulting string.

### Memory Management

Dynamic memory allocation is essential to this implementation.

The linked-list nodes and their buffers are allocated dynamically, while returned lines are independently allocated.

The `clean()` function is responsible for managing consumed buffering nodes and releasing memory that is no longer required.

This approach avoids retaining unnecessary buffered data throughout the reading process.

## Algorithm and Justification

The selected approach is a **linked-list-based incremental buffering algorithm**.

Rather than reading the entire file into memory or repeatedly shifting the remaining characters in a static array, the implementation reads data incrementally and stores it in dynamically allocated linked-list nodes.

The algorithm follows these principles:

- Read only when the currently available data is insufficient to produce a complete line.
- Preserve unread characters between function calls.
- Track reading progress using pointers instead of repeatedly modifying the buffer.
- Allocate the returned string according to the amount of data available.
- Release consumed buffers to avoid unnecessary memory usage.

### Why a Linked List?

A linked list was selected because it provides flexibility when handling data of variable length.

Its main advantages are:

- Dynamic growth without requiring a predefined total capacity.
- Efficient insertion of newly read buffers.
- No need to shift existing characters when appending new data.
- Independent tracking of reading positions.
- Convenient management of consumed nodes.

The trade-off is additional memory overhead due to node pointers and the need to manage allocations carefully.

Overall, this approach provides a modular way to manage buffered input and demonstrates how linked lists can be used to solve problems involving incremental data processing.

## Resources

### Documentation and References

- [42 School](https://42.fr/) — Information about the 42 curriculum.
- [Linux read() Manual](https://man7.org/linux/man-pages/man2/read.2.html) — Documentation for reading data from file descriptors.
- [Linux open() Manual](https://man7.org/linux/man-pages/man2/open.2.html) — Documentation for opening files.
- [Linux malloc() Manual](https://man7.org/linux/man-pages/man3/malloc.3.html) — Dynamic memory allocation.
- [Static Variables in C](https://en.cppreference.com/w/c/language/static.html) — Understanding static storage duration.
- [Linked Lists](https://www.geeksforgeeks.org/data-structures/linked-list/) — Linked-list data structures and operations.

### AI Usage

AI tools, including ChatGPT, were used as supplementary learning and development assistants during this project.

Their use included:

- **Conceptual understanding:** Understanding file descriptors, the `read()` system call, static variables, and buffering.
- **Data structures:** Exploring linked lists as an alternative to fixed-size arrays for managing buffered data.
- **Algorithm design:** Discussing the reading process, newline detection, buffer tracking, and memory management.
- **Debugging assistance:** Understanding potential problems involving pointers, memory allocation, and buffer boundaries.
- **Documentation:** Assisting with the structure and writing of this README.

AI was used as a learning and reference tool. It did not replace the student's responsibility for understanding, implementing, and testing the project.


## Bonus Part — Multiple File Descriptors

The bonus extends the mandatory implementation to support reading from multiple file descriptors simultaneously.

The core reading algorithm remains unchanged. The main difference is how the persistent buffering state is managed.

### Independent Buffering States

Instead of maintaining a single static linked-list pointer, the bonus implementation uses an array of linked-list pointers:

```c
static t_list *arry[1024];
```

Each index represents a file descriptor and stores its corresponding linked-list state.

This ensures that reading from one file descriptor does not interfere with the buffered data belonging to another file descriptor.

### Implementation

The reading logic is extracted into a separate function:

```c
char *function(int fd, t_list **head);
```

This function receives a pointer to the linked-list state associated with the requested file descriptor.

The public `get_next_line()` function selects the appropriate state and delegates the reading process:

```c
char *get_next_line(int fd)
{
    static t_list *arry[1024];

    if (fd < 0 || BUFFER_SIZE <= 0)
        return (NULL);
    return (function(fd, &arry[fd]));
}
```

### Advantages

- Each file descriptor maintains its own unread buffered data.
- Reading from multiple files can be interleaved without mixing their contents.
- The mandatory reading algorithm is reused without duplicating its logic.
- Each descriptor's memory is managed independently.

### Example

```c
int fd1 = open("file1.txt", O_RDONLY);
int fd2 = open("file2.txt", O_RDONLY);

char *line1 = get_next_line(fd1);
char *line2 = get_next_line(fd2);
char *line3 = get_next_line(fd1);
```

In this example, the second call does not affect the remaining buffered data of the first file descriptor.

**Implementation note:** The array has a fixed capacity of 1024 entries, so the implementation supports file descriptor indices from 0 to 1023. File descriptors outside this range must also be rejected to prevent out-of-bounds access.