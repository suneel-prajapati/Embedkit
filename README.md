# EmbedKit - Ring Buffer Implementation

## Author

Sunil Prajapati

## Project Description

This project implements a fixed-size circular ring buffer (FIFO) for uint8_t data in C.

The ring buffer supports:

* Buffer initialization
* Write operation
* Read operation
* Full buffer detection
* Empty buffer detection
* Current data count query
* Circular wrap-around handling

The implementation prevents buffer overflow and underflow by returning an error when attempting to write to a full buffer or read from an empty buffer.

## Features

* Fixed buffer size: 8 bytes
* FIFO (First In First Out) behavior
* Efficient circular indexing
* GCC compatible (C99)
* Zero compiler warnings with `-Wall`

## Build Instructions

Compile:

```bash
gcc -Wall -std=c99 ringbuf.c -o ringbuf
```

Run:

```bash
./ringbuf
```

## Files

* `ringbuf.c` : Ring buffer implementation and demonstration program.

## Demonstration

The program performs the following operations:

1. Writes 8 bytes into the buffer.
2. Verifies buffer full condition.
3. Attempts an additional write and reports failure.
4. Reads 3 bytes from the buffer.
5. Writes 3 additional bytes using freed locations.
6. Reads all remaining bytes.
7. Verifies buffer empty condition.
8. Attempts an additional read and reports failure.

## Concepts Demonstrated

* Embedded C Programming
* Circular Buffer (Ring Buffer)
* FIFO Data Structure
* Head and Tail Index Management
* Buffer Overflow Protection
* Buffer Underflow Protection
* Memory Efficient Data Handling
