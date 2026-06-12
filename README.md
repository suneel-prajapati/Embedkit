# EmbedKit - Ring Buffer Implementation

## Author

Sunil Prajapati

## Project Description

This project implements a fixed-size circular ring buffer (FIFO) for `uint8_t` data in C. The implementation supports buffer initialization, write and read operations, full and empty buffer detection, count tracking, and circular wrap-around handling.

The buffer prevents overflow and underflow by returning an error when attempting to write to a full buffer or read from an empty buffer.

## Features

* Fixed buffer size: 8 bytes
* FIFO (First In First Out) operation
* Circular indexing using head and tail pointers
* Full and empty buffer detection
* Count tracking
* Overflow and underflow protection
* GCC compatible (C99)

## Build Instructions

Compile:

```bash
gcc -Wall -std=c99 ringbuf.c -o ringbuf
```

Run (Linux/macOS):

```bash
./ringbuf
```

Run (Windows):

```bash
ringbuf.exe
```

## Module Description

### ringbuf.c

Implements an 8-byte circular ring buffer for `uint8_t` data and contains a standalone `main()` function demonstrating all required assignment test cases.

## Demonstration

The program demonstrates:

1. Writing 8 bytes into the buffer.
2. Detecting the full buffer condition.
3. Rejecting an overflow write operation.
4. Reading 3 bytes from the buffer.
5. Reusing freed buffer locations through wrap-around.
6. Reading all remaining bytes.
7. Detecting the empty buffer condition.
8. Rejecting an underflow read operation.

## Notes

* Uses fixed-width integer types from `<stdint.h>`
* Uses bitwise AND (`&`) for efficient wrap-around indexing
* Compiles cleanly with `gcc -Wall -std=c99`
* Produces zero warnings and zero errors
