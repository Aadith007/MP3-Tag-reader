# MP3-Tag-reader

# MP3 Tag Reader

A command-line based MP3 Tag Reader and Editor developed using **C programming**. This application allows users to view and modify MP3 metadata (ID3 tags) directly through command-line arguments.

The project focuses on understanding file handling, binary file operations, structures, pointers, dynamic memory allocation, and command-line argument processing in C.

## Features

- **View MP3 Metadata:** Extract and display ID3v2.3 metadata.
- **Edit MP3 Metadata:** Modify existing metadata fields.
- **Help Option:** Display available commands and usage instructions.
- **Frame Identification:** Identify metadata using ID3 frame identifiers.
- **File Handling:** Read, write, and update MP3 files using binary file operations.
- **Temporary File Handling:** Preserve the remaining MP3 content while updating metadata.

## Supported Metadata Fields

| Metadata | ID3 Frame ID | Edit Option |
|---|---|---|
| Title | TIT2 | `-t` |
| Artist | TPE1 | `-a` |
| Album | TALB | `-A` |
| Year | TYER | `-y` |
| Genre | TCON | `-c` |
| Composer | TCOM | `-M` |

## Technologies Used

- Programming Language: C
- Compiler: GCC
- Operating System: Linux (WSL Ubuntu)
- Version Control: Git and GitHub

## Project Structure

```text
MP3TAG/
│
├── main.c
├── mp3_reader.c
├── mp3_reader.h
├── mp3_edit.c
├── types.h
└── README.md
```

## Compilation

Clone the repository:

```bash
git clone https://github.com/Aadith007/MP3-Tag-reader.git
```

Navigate to the project directory:

```bash
cd MP3-Tag-reader
```

Compile the source files:

```bash
gcc -Wall -Wextra mp3_edit.c mp3_reader.c main.c -o a.out
```

## Usage

### 1. View MP3 Metadata

Use the `-v` option followed by the MP3 filename.

```bash
./a.out -v song.mp3
```

**Sample Output:**

```text
-------------VIEW MODE--------------
-------------------------------------
ID3 Version: ID3v2.3.0
-------------------------------------
Title    : Sample Song
Artist   : Sample Artist
Album    : Sample Album
Year     : 2026
Genre    : Rock
Composer : Sample Composer
```

### 2. Edit MP3 Metadata

Use the `-e` option followed by the field option, new value, and MP3 filename.

**Edit Title**
```bash
./a.out -e -t "New Title" song.mp3
```

**Edit Artist**
```bash
./a.out -e -a "New Artist" song.mp3
```

**Edit Album**
```bash
./a.out -e -A "New Album" song.mp3
```

**Edit Year**
```bash
./a.out -e -y "2026" song.mp3
```

**Edit Genre**
```bash
./a.out -e -c "Rock" song.mp3
```

**Edit Composer**
```bash
./a.out -e -M "New Composer" song.mp3
```

After a successful edit, the application displays the updated field and its new value.

### 3. Help Menu

Use the `-h` option to display the available commands.

```bash
./a.out -h
```

## ID3v2.3.0 Header and Frame Structure

The project works with the ID3v2.3.0 metadata format.

**ID3 Header (10 bytes):**

| Field | Size |
|---|---:|
| Identifier (`ID3`) | 3 bytes |
| Version | 2 bytes |
| Flags | 1 byte |
| Tag Size | 4 bytes |

**Frame Header:**

| Field | Size |
|---|---:|
| Frame ID | 4 bytes |
| Frame Size | 4 bytes |
| Flags | 2 bytes |

Each text frame contains an encoding byte followed by the metadata value.

## Concepts Implemented

- Command-line argument validation (`argc`, `argv`)
- File handling using `fopen()`, `fread()`, `fwrite()`, and `fseek()`
- Binary file processing
- Structures and enumerations
- Pointers and dynamic memory allocation (`malloc()`, `free()`)
- String handling and comparison
- Big-endian frame size conversion
- Temporary file creation and file replacement using `remove()` and `rename()`

## Current Limitations

- Supports ID3v2.3.0 metadata only.
- Supports text encoding value `0` (ISO-8859-1) for text frame reading and editing.
- UTF-16 encoded text frames are not supported.
- Only the six listed metadata fields are supported for viewing and editing.

## Learning Outcomes

Through this project, I gained practical experience in handling binary files, understanding the ID3 metadata structure, processing command-line arguments, and implementing file modification operations using C.

---

**Developed as part of C Programming / Embedded Systems training.**
