# Checksum output formats

RHash can write checksum lines in several formats. The examples below use a
small directory named `project`:

```text
project/
├── hello.txt          # contains "hello\n"
└── nested/
    └── data.txt       # contains "data\n"
```

## Default digest output

For MD5 and other message digests, the default output contains the hexadecimal
digest, two spaces, and the file name:

```console
$ rhash --md5 project/hello.txt
b1946ac92492d2347c6235b4d2611184  project/hello.txt
```

CRC32 uses SFV-style output by default:

```text
project/hello.txt 363A3020
```

SFV output may be preceded by comment lines beginning with `;`, including
generation time and file metadata. These comments are ignored when the checksum
file is verified. Use `--simple` for digest-first output without the SFV header:

```console
$ rhash --crc32 --simple project/hello.txt
363a3020  project/hello.txt
```

## BSD-like output

Use `--bsd` for the familiar `ALGORITHM (file) = digest` form:

```console
$ rhash --md5 --bsd project/hello.txt
MD5 (project/hello.txt) = b1946ac92492d2347c6235b4d2611184
```

When several algorithms are requested, RHash may pad the algorithm name so the
equals signs align.

## Recursive directories

With `--recursive` (or `-r`), RHash emits one checksum per file. Directory
arguments are not flattened: the supplied path prefix and the hierarchy below
it are retained. For example:

```console
$ rhash --md5 -r project
b1946ac92492d2347c6235b4d2611184  project/hello.txt
6137cde4893c59f76f005a8123d8e8e6  project/nested/data.txt
```

Save this output as a checksum file and pass it to `--check` (or `-c`). Run the
command from the same working directory used to generate the relative paths:

```console
$ rhash --md5 -r project > project.md5
$ rhash -c project.md5
```

RHash detects the supported SFV, simple, and BSD-like checksum lines while
checking.

## Custom formats

For other layouts, use `--printf`. In the format string, `%p` is the file path
and `%m` is the calculated message digest. For example:

```console
$ rhash --md5 --printf='%p  %m\n' project/hello.txt
project/hello.txt  b1946ac92492d2347c6235b4d2611184
```

See the RHash manual for the complete list of format specifiers and escaping
rules.
