![FileSystem project cover](assets/project-cover.svg)

# FileSystem (CLI File Management Tool)

An experimental learning project written in C to practice basic file handling with the C standard library and POSIX system calls (`unistd.h`, `fcntl.h`).

> **Note:** This is an early learning exercise. The interactive CLI menu and prompts are in Turkish, and some menu items are incomplete.

## Purpose

The goal of this project is to explore fundamental file operations in C—combining standard I/O (`fopen`, `remove`, `rename`) with low-level POSIX file descriptor operations (`open`, `read`, `write`, `close`)—through a simple terminal menu.

## Current Features

- **Create a file** (`fopen`)
- **Delete a file** (`remove`)
- **Copy a file** (`fopen`, `fgetc`, `fputc`)
- **Move a file** (`rename`)
- **Rename a file** (`rename`)
- **View file contents** (`open`, `read`, `close`)
- **Write text to a file** (`open`, `write`, `close`; stops when `"bitti"` is entered)

### Incomplete / Known Limitations

- **Directory listing (Menu option 6):** Listed in the menu as *"Dosya ve Dizin İçeriğini Listele"*, but it currently calls the same file-content viewer as option 7 (`dosya_icerikListele()`); directory listing is not implemented.

## Technologies Used

- **Language:** C
- **Libraries:** C Standard Library (`stdio.h`, `stdlib.h`, `string.h`) and POSIX headers (`unistd.h`, `fcntl.h`)

## Build & Run

Compile with `gcc` on a POSIX-compatible environment (Linux, macOS, or Windows via WSL/MinGW):

```bash
gcc main.c -o filesystem
./filesystem
```
