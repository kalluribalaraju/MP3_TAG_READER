# MP3 Tag Reader

## Overview

The MP3 Tag Reader is a C-based application that reads, displays, and edits metadata stored in MP3 files using the **ID3v1** tag format. The project demonstrates file handling, binary file operations, structures, command-line arguments, and string manipulation in C.

---

## Features

* View MP3 metadata
* Edit Title
* Edit Artist
* Edit Album
* Edit Year
* Edit Comment
* Verify ID3v1 tag
* Preserve MP3 audio data while modifying metadata
* User-friendly command-line interface

---

## ID3v1 Tag Structure

The ID3v1 tag occupies the last **128 bytes** of an MP3 file.

| Field   |     Size |
| ------- | -------: |
| TAG     |  3 Bytes |
| Title   | 30 Bytes |
| Artist  | 30 Bytes |
| Album   | 30 Bytes |
| Year    |  4 Bytes |
| Comment | 30 Bytes |
| Genre   |   1 Byte |

---

## Project Structure

```text
MP3-Tag-Reader/
│
├── main.c
├── view.c
├── edit.c
├── read_validate.c
├── common.c
├── mp3_tag.h
├── Makefile
├── sample.mp3
└── README.md
```

---

## Technologies Used

* C Programming
* File Handling
* Binary File Processing
* Structures
* Command-Line Arguments
* Standard C Library

---

## How It Works

1. Opens the MP3 file in binary mode.
2. Moves the file pointer to the last 128 bytes.
3. Reads the ID3v1 metadata.
4. Displays or edits the selected field.
5. Writes the updated tag back to the MP3 file without affecting the audio content.

---

## Compilation

```bash
gcc *.c -o mp3_tag_reader
```

Or using Makefile:

```bash
make
```

---

## Usage

### View Metadata

```bash
./mp3_tag_reader -v sample.mp3
```

### Edit Title

```bash
./mp3_tag_reader -e -t "New Song Title" sample.mp3
```

### Edit Artist

```bash
./mp3_tag_reader -e -a "Artist Name" sample.mp3
```

### Edit Album

```bash
./mp3_tag_reader -e -A "Album Name" sample.mp3
```

### Edit Year

```bash
./mp3_tag_reader -e -y "2026" sample.mp3
```

### Edit Comment

```bash
./mp3_tag_reader -e -c "Updated Comment" sample.mp3
```

---

## Sample Output

```text
-----------------------------
MP3 TAG INFORMATION
-----------------------------
Title   : Perfect
Artist  : Ed Sheeran
Album   : Divide
Year    : 2017
Comment : Pop Music
Genre   : 13
```

---

## Learning Outcomes

* Binary file handling in C
* Reading and writing structured data
* Working with file pointers (`fseek`, `ftell`)
* Command-line argument parsing
* String manipulation
* Data validation
* Modular programming

---

## Future Enhancements

* Support for ID3v2 tags
* Genre name mapping
* Album artwork support
* Interactive menu-based interface
* Batch editing multiple MP3 files
* Cross-platform compatibility

---

## Author

**Kalluri Balaraju**

Engineering Graduate | Embedded Systems & C Programming Enthusiast

---

## License

This project is intended for educational and learning purposes. Feel free to use, modify, and enhance it.
