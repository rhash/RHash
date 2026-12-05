/* parse_cmdline.h */
#ifndef PARSE_CMDLINE_H
#define PARSE_CMDLINE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The official name of the program */
#define PROGRAM_NAME "RHash"
#define CMD_FILENAME "rhash"

#ifdef _WIN32
typedef wchar_t opt_tchar;
#else
typedef char opt_tchar;
#endif

/** Bit flags for program modes. */
enum ProgramModes {
	MODE_DEFAULT   = 0x1,
	MODE_CHECK     = 0x2,
	MODE_CHECK_EMBEDDED = 0x4,
	MODE_UPDATE    = 0x8,
	MODE_MISSING   = 0x10,
	MODE_UNVERIFIED = 0x20,
	MODE_BENCHMARK = 0x40,
	MODE_TORRENT   = 0x80,
};

/** Bit flags for program misc options. */
enum ProgramOptions {
	OPT_BRIEF      = 0x02,
	OPT_EMBED_CRC  = 0x20,
	OPT_RECURSIVE  = 0x40,
	OPT_FOLLOW     = 0x80,
	OPT_SKIP_OK    = 0x100,
	OPT_IGNORE_MISSING = 0x200,
	OPT_IGNORE_CASE = 0x400,
	OPT_PERCENTS   = 0x800,
	OPT_BT_PRIVATE = 0x1000,
	OPT_BT_TRANSMISSION = 0x2000,
	OPT_UPPERCASE  = 0x4000,
	OPT_LOWERCASE  = 0x8000,
	OPT_SPEED      = 0x10000,
	OPT_BENCH_RAW  = 0x20000,
	OPT_NO_DETECT_BY_EXT = 0x40000,
	OPT_NO_PATH_ESCAPING = 0x80000,
	OPT_GOST_REVERSE = 0x100000,
	OPT_HEX        = 0x200000,
	OPT_BASE32     = 0x400000,
	OPT_BASE64     = 0x800000,
	OPT_FMT_MODIFIERS = OPT_HEX | OPT_BASE32 | OPT_BASE64,

#ifdef _WIN32
	OPT_UTF8 = 0x10000000,
	OPT_ENC_WIN = 0x20000000,
	OPT_ENC_DOS = 0x40000000,
	OPT_ENCODING = OPT_UTF8 | OPT_ENC_WIN | OPT_ENC_DOS,
#endif
};

/** Bit flags for formatting options. */
enum FormattingOptions {
	FMT_BSD    = 0x01,
	FMT_SFV    = 0x02,
	FMT_SIMPLE = 0x04,
	FMT_ONE_HASH  = 0x08,
	FMT_ED2K_LINK = 0x10,
	FMT_MAGNET = 0x20,
	FMT_PRINTF = 0x40,
	FMT_FILE_TEMPLATE = 0x80,
	FMT_PRINTF_MASK = FMT_PRINTF | FMT_FILE_TEMPLATE,
};

#define OPENSSL_MASK_VALID_BIT 0x8000000000000000

struct vector_t;

/**
 * Parsed program options.
 */
struct options_t
{
	unsigned flags;            /* flags specifying generic program options */
	unsigned fmt;              /* flags specifying the output format */
	unsigned mode;             /* flags specifying the program mode */
	unsigned verbose;          /* verbosity level */
	uint64_t hash_mask;        /* bit mask specifying which hashes to calculate */
	uint64_t openssl_mask;     /* bit mask for enabled OpenSSL hash functions */
	char* printf_str;          /* printf-like format */
	opt_tchar* template_file;  /* printf-like template file path */
	opt_tchar* output;         /* file to output calculation or checking results to */
	opt_tchar* log;            /* file to log progress, errors and warnings to */
	opt_tchar* update_file;    /* hash file to update */
	char* embed_crc_delimiter; /* delimiter for embedded CRC */
	char  path_separator;      /* directory separator character */
	int   find_max_depth;      /* max recursion depth for file search */
	struct vector_t* files_accept;  /* wildcards of files to process */
	struct vector_t* files_exclude; /* wildcards of files to exclude from processing */
	struct vector_t* crc_accept;    /* wildcards of hash files to verify or update */
	struct vector_t* bt_announce;   /* BitTorrent announce URLs */
	size_t bt_piece_length;         /* BitTorrent piece length (bytes) */
	opt_tchar* bt_batch_file;       /* path to save a batch torrent to */

	char** argv;                    /* program arguments */
	int has_files;                  /* flag: command line contains files */
	struct file_search_data* search_data; /* files obtained from the command line */
	struct vector_t* mem;           /* allocated blocks to free on exit */
};
extern struct options_t opt;

#define IS_MODE(mode_bits) (opt.mode & (mode_bits))
#define HAS_OPTION(option_bits) (opt.flags & (option_bits))

void read_options(int argc, char* argv[]);
void options_destroy(struct options_t*);

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */

#endif /* PARSE_CMDLINE_H */
