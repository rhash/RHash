#!/usr/bin/env python3
"""
Regenerate the source-dependency rules in the LibRHash Makefile.

Runs `gcc -MM -DUSE_OPENSSL *.c` in the librhash source directory and
rewrites the block between the BEGIN/END markers in the Makefile with
per-source .o (static) and .lo (shared) rules.

Usage: gen_makefile_deps.py [source_dir]
"""

import os
import re
import subprocess
import sys

BEGIN_MARK = "BEGIN_GENERATED_SOURCES_DEPENDENCIES"
END_MARK = "END_GENERATED_SOURCES_DEPENDENCIES"

GCC_MM_LIBRHASH_FLAGS=("-DUSE_OPENSSL",)
GCC_MM_MAIN_FLAGS=("-D_WIN32","-Ilibrhash")
GCC_MM_TIMEOUT = 120
NOT_SHARED_SOURCES = frozenset({"test_lib.c"})
EXTRA_CFLAGS = {
    "parse_cmdline.c": "$(CONFCFLAGS)",
    "rhash_main.c": "$(LOCALECFLAGS)",
    "rhash.c": "$(VERSION_CFLAGS)",
    "sha_ni.c": "$(SHA_CFLAGS)",
}


def get_sources(src_dir):
    """Return a list of C source files in src_dir."""
    with os.scandir(src_dir) as it:
        return sorted(e.name for e in it if e.name.endswith(".c") and e.is_file())

def get_gcc_mm_flags(is_lib: bool):
    """Return flags to pass to gcc -MM."""
    return GCC_MM_LIBRHASH_FLAGS if is_lib else GCC_MM_MAIN_FLAGS

def run_gcc_mm(src_dir, sources, extra_args):
    """Run gcc -MM and return its stdout."""
    if not sources:
        raise ValueError(f"no .c files found in {src_dir}")

    cmd = ["gcc", "-MM", *extra_args, *sources]
    try:
        proc = subprocess.run(
            cmd,
            cwd=src_dir,
            check=True,
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace",
            timeout = GCC_MM_TIMEOUT,
        )
    except FileNotFoundError as e:
        raise ValueError(f"cannot run gcc: {e}") from e
    except subprocess.CalledProcessError as e:
        raise ValueError(f"gcc -MM failed (exit {e.returncode}):\n{e.stderr}") from e
    except subprocess.TimeoutExpired as e:
        raise ValueError(f"gcc -MM timed out after {e.timeout}s") from e
    return proc.stdout


def parse_deps(gcc_mm_output):
    """
    Parse 'gcc -MM' output into a list of (target, prerequisites).

    gcc -MM emits, per source:
        crc32.o: crc32.c byte_order.h ustd.h crc32.h
    possibly wrapped over multiple lines with trailing backslashes.
    """
    text = gcc_mm_output.replace("\r\n", "\n").replace("\\\n", " ")
    entries = []
    for line in text.splitlines():
        line = line.strip()
        if not line or ":" not in line:
            continue
        target, _, prereqs = line.partition(":")
        entries.append((target.strip(), prereqs.split()))
    return entries


def extra_cflags_for(source):
    """Return extra CFLAGS for source file."""
    return EXTRA_CFLAGS.get(source, "")


def format_rule(source, prereqs, obj_ext, cflags):
    """Build the .o (or .lo) rule. cflags=None => dependencies-only rule."""
    target = os.path.splitext(source)[0] + obj_ext
    rule = f"{target}: " + " ".join(prereqs)
    
    if cflags is None:
        return rule
    return f"{rule}\n\t$(CC) -c {cflags} {source} -o $@"


def generate_deps_block(entries, is_lib):
    """Return the block of generated rules."""
    # Group by source so that .o and .lo rules are adjacent
    by_source = {}
    for target, prereqs in entries:
        if not prereqs:
            raise ValueError(f"no prerequisites for target {target!r}")
        by_source.setdefault(prereqs[0], prereqs)

    rules_with_flags = []
    rules_no_recipe = []
    for src, prereqs in by_source.items():
        if extra_cflags := extra_cflags_for(src):
            dst = rules_with_flags
            cflags = "$(CFLAGS) " + extra_cflags
            shared_cflags = "$(SHARED_CFLAGS) " + extra_cflags
        else:
            dst = rules_no_recipe
            cflags = shared_cflags = None
        dst.append(format_rule(src, prereqs, ".o", cflags))
        if is_lib and src not in NOT_SHARED_SOURCES:
            dst.append(format_rule(src, prereqs, ".lo", shared_cflags))
    return (
        "\n\n".join(rules_with_flags) +
        "\n\n# Rules below provide only dependencies and have no recipe:\n" +
        "# they rely on the suffix rules defined above.\n" +
        "\n".join(rules_no_recipe)
    )


def find_marked_line(mark, text):
    """Find a commented line containing given mark"""
    mark_regex = rf"^[ \t]*#[ \t]*{re.escape(mark)}[ \t]*$"
    if match := re.search(mark_regex, text, re.MULTILINE):
        return match
    raise ValueError(f"no marker {mark} in Makefile")


def replace_deps_block(makefile_text, new_deps_block):
    """Replace the lines between BEGIN_MARK and END_MARK, keeping markers."""
    m_begin_mark = find_marked_line(BEGIN_MARK, makefile_text)
    m_end_mark = find_marked_line(END_MARK, makefile_text)
    if m_end_mark.start() < m_begin_mark.start():
        raise ValueError("END marker appears before BEGIN marker")

    begin_block = makefile_text[: m_begin_mark.end()]
    end_block = makefile_text[m_end_mark.start():]
    return begin_block + "\n" + new_deps_block + "\n" + end_block


def main():
    src_dir = sys.argv[1] if len(sys.argv) > 1 else "."
    src_dir = os.path.abspath(src_dir)

    if not os.path.isdir(src_dir):
        raise ValueError(f"not a directory: {src_dir}")

    makefile_path = os.path.join(src_dir, "Makefile")
    if not os.path.isfile(makefile_path):
        raise ValueError(f"Makefile not found: {makefile_path}")

    try:
        sources = get_sources(src_dir)
        is_lib = "rhash.c" in sources
        gcc_mm_flags = get_gcc_mm_flags(is_lib)
        gcc_mm_output = run_gcc_mm(src_dir, sources, gcc_mm_flags)
        entries = parse_deps(gcc_mm_output)
        if not entries:
            raise ValueError("no dependencies parsed from gcc -MM output")

        new_block = generate_deps_block(entries, is_lib)

        with open(makefile_path, "r", encoding="utf-8") as f:
            makefile_text = f.read()

        new_text = replace_deps_block(makefile_text, new_block)

        with open(makefile_path, "w", encoding="utf-8", newline="\n") as f:
            f.write(new_text)

        print(f"Updated {makefile_path} ({len(entries)} source files)")
    except ValueError as e:
        sys.exit(f"error: {e}")


if __name__ == "__main__":
    main()
