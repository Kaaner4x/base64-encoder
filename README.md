# Base64 Encoder

A lightweight, dependency-free C command-line application that encodes text into standard **Base64** format (RFC 4648).

## Features

- Pure C11 implementation with no external libraries
- Handles padding (`=`, `==`) and empty input strings according to RFC 4648
- Guards against `NULL` pointers, `size_t` integer overflows, and memory allocation failures
- Compiles cleanly with strict compiler flags (`-Wall -Wextra -Wpedantic -Werror`)

## How Base64 Encoding Works

**Base64** converts arbitrary bytes into an ASCII representation using a 64-character alphabet (`A-Z`, `a-z`, `0-9`, `+`, `/`):

1. Splits the input into 3-byte (24-bit) blocks.
2. Divides each 24-bit block into four 6-bit indices (`0–63`).
3. Maps each 6-bit value to its corresponding Base64 character.
4. Pads the output with `=` (for 2 remaining bytes) or `==` (for 1 remaining byte) when the input length is not a multiple of 3.

## Project Structure

```text
base64-encoder/
├── src/
│   └── encoder.c    # CLI entry point and Base64 encoding implementation
├── LICENSE
└── README.md
```

## Getting Started

### Prerequisites

- A C11-compatible compiler such as [GCC](https://gcc.gnu.org/), Clang, or MinGW.

### Build

1. Clone the repository:
   ```bash
   git clone https://github.com/Kaaner4x/base64-encoder.git
   cd base64-encoder
   ```
2. Compile the source file:
   ```bash
   gcc -std=c11 -Wall -Wextra -Wpedantic src/encoder.c -o encoder
   ```

### Usage

Pass the string you want to encode as a single command-line argument:

- **Windows:**
  ```powershell
  .\encoder.exe "Hello, World!"
  ```
- **Linux / macOS:**
  ```bash
  ./encoder "Hello, World!"
  ```

### Example Output

```text
Original text: Hello, World!
Encoded text : SGVsbG8sIFdvcmxkIQ==
```

## License

This project is licensed under the [MIT License](LICENSE).
