*This project has been created as part of the 42 curriculum by youdih.*

# Description
> this section will present the project, including it's goal and a brief overview.

This project aims to make a static library called libft which contains a set of functions from the libc. This version has the same prototypes and behaviors as the original functions from the C standard library.
It includes functions for string manipulation, memory management, character checks, and conversions.
It also implements linked list operations to create, modify, and manage lists of elements.
```c
typedef struct s_list
{
    void *content;
    struct s_list *next;
}
```
The members of the t_list struct are:
    - content: The data contained in the node. Using void * allows you to store any type of data.
    - next: The address of the next node, or NULL if the current node is the last one.
The library is compiled into a static archive (libft.a) that can be reused across different C projects.
This project helps build a better understanding of C, pointers, memory allocation, and how libraries work.

# Instructions
> this section will contain relevant information about compilation.

## compilation
To compile this library make sure you have the c compiler intalled in your machine by running `cc --version`.
once that's confirmed you can go ahead and run 'make' which will compile the project to a file called 'libft.a'.

## Usage
To use this library you would need 2 files in your project, the archive `.a` file and the header `.h` file.
include the header `#include "libft.h"` which provides the interfaces, and compile your project with the archive file which provides the implmentations.

# Resources
> this section lists classic references related to the topic (documentation, articles, tutorials, etc.), as well as a description of how AI was used — specifying for which tasks and which parts of the project.

## Documentation
Mainly the man page.

## AI usage
AI was used to assess me in 2 tasks:
-   explaining the man page in detail.
-   provide edge cases at the end on the implmentations i was hesitant at.

AI did not see my code nor provided me with the code.
