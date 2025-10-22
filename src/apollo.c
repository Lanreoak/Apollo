//+-------------------------------------------------------------------------------------------------------------+
//| Copyright (C) 2025 Kolade Ayomide                                                                           |
//+-------------------------------------------------------------------------------------------------------------+
//| This file is part of libapollo: <https://codeberg.org/lanre/apollo/>.                                       |
//+-------------------------------------------------------------------------------------------------------------+
//| This program is free software: you can redistribute it and / or modify it under the terms of the GNU        |
//| General Public License as published by the Free Software Foundation, either version 3 of the License,       |
//| or (at your option) any later version.                                                                      |
//|                                                                                                             |
//| This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even      |
//| the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public     |
//| License for more details.                                                                                   |
//|                                                                                                             |
//| You should have received a copy of the GNU General Public License along with this program. If not, see      |
//| <https://www.gnu.org/licenses/>.                                                                            |
//+-------------------------------------------------------------------------------------------------------------+

//+-------------------------------------------------------------------------------------------------------------+
//| Only needed for size_t, NULL and ptrdiff_t. Provide your own definitions for -nostdlib environments.        |
//+-------------------------------------------------------------------------------------------------------------+
#include <stddef.h>

#include "apollo.h"

//+-------------------------------------------------------------------------------------------------------------+
//| Strips all matching needle bytes from the start of the specified input string.                              |
//+-------------------------------------------------------------------------------------------------------------+
//| PARAMETERS:                                                                                                 |
//| * input is a pointer to the string to search through.                                                       |
//| * needle is the character to trim from the start of the input string.                                       |
//+-------------------------------------------------------------------------------------------------------------+
//| INVARIANTS:                                                                                                 |
//| * input must be a non-NULL, null terminated string pointer.                                                 |
//+-------------------------------------------------------------------------------------------------------------+
//| RETURN VALUE:                                                                                               |
//| Returns a pointer to a string with all the needle bytes trimmed from the start. If no needle bytes are      |
//| found, the returned string is the same as the input.                                                        |
//+-------------------------------------------------------------------------------------------------------------+
static const char *apollo_trimstart_(const char *input, char needle) {
	size_t index = 0;

	while (input[index] == needle) {
		index += 1;
	}

	return (input + index);
}

//+-------------------------------------------------------------------------------------------------------------+
//| Finds the index of the first occurrence of a particular needle byte in the specified input string.          |
//+-------------------------------------------------------------------------------------------------------------+
//| PARAMETERS:                                                                                                 |
//| * input is a pointer to the string to search through.                                                       |
//| * needle is the character to look for in the input string.                                                  |
//+-------------------------------------------------------------------------------------------------------------+
//| INVARIANTS:                                                                                                 |
//| * input must be a non-NULL, null terminated string pointer.                                                 |
//+-------------------------------------------------------------------------------------------------------------+
//| RETURN VALUE:                                                                                               |
//| Returns a positive integer that is the index of the needle byte or -1 if the string does not contain the    |
//| specified needle byte.                                                                                      |
//+-------------------------------------------------------------------------------------------------------------+
static ptrdiff_t apollo_getposition_(const char *input, char needle) {
	for (const char *current = input; current[0] != '\0'; current += 1) {
		if (current[0] == needle) {
			return current - input;
		}
	}

	return -1;
}

//+-------------------------------------------------------------------------------------------------------------+
//| Calculates the length of the specified input string.                                                        |
//+-------------------------------------------------------------------------------------------------------------+
//| PARAMETERS:                                                                                                 |
//| * input is a pointer to the string to calculate the length of.                                              |
//+-------------------------------------------------------------------------------------------------------------+
//| INVARIANTS:                                                                                                 |
//| * input must be a non-NULL, null terminated string pointer.                                                 |
//+-------------------------------------------------------------------------------------------------------------+
//| RETURN VALUE:                                                                                               |
//| Returns a size_t containing the number of bytes in the input string, excluding the terminating null byte.   |
//+-------------------------------------------------------------------------------------------------------------+
static size_t apollo_strlen_(const char *input) {
	size_t length = 0;

	while (input[length] != '\0') {
		length += 1;
	}

	return length;
}

//+-------------------------------------------------------------------------------------------------------------+
//| Compares only (up to) the first N bytes of two strings without taking the locale of either into account.    |
//+-------------------------------------------------------------------------------------------------------------+
//| PARAMETERS:                                                                                                 |
//| * s1 and s2 are pointers to the strings to compare.                                                         |
//| * size is the number of bytes to compare in the two strings.                                                |
//+-------------------------------------------------------------------------------------------------------------+
//| INVARIANTS:                                                                                                 |
//| * s1, s2 must be non-NULL pointers to null terminated strings.                                              |
//+-------------------------------------------------------------------------------------------------------------+
//| RETURN VALUE:                                                                                               |
//| Returns 1 if the length of s1 is greater than that of s2, -1 if the length of s2 is greater than that of    |
//| s1, 0 if both strings are the same, and -2 if not.                                                          |
//+-------------------------------------------------------------------------------------------------------------+
static int apollo_strncmp_(const char *s1, const char *s2, size_t size) {
	for (size_t index = 0; index < size; index += 1) {
		if (s1[index] != s2[index] || s1[index] == '\0') {
			return (s1[index] == '\0') ? ((s2[index] == '\0') ? 0 : -1) : ((s2[index] == '\0') ? 1 : -2);
		}
	}

	return 0;
}

//+-------------------------------------------------------------------------------------------------------------+
//| Compares two strings without taking the locale of either into account.                                      |
//+-------------------------------------------------------------------------------------------------------------+
//| PARAMETERS:                                                                                                 |
//| * s1 and s2 are pointers to the strings to compare.                                                         |
//+-------------------------------------------------------------------------------------------------------------+
//| INVARIANTS:                                                                                                 |
//| * s1, s2 must be non-NULL pointers to null terminated strings.                                              |
//+-------------------------------------------------------------------------------------------------------------+
//| RETURN VALUE:                                                                                               |
//| This function will return an int, following apollo_strncmp_() semantics for ordering.                       |
//+-------------------------------------------------------------------------------------------------------------+
static int apollo_strcmp_(const char *s1, const char *s2) {
	size_t s1len = apollo_strlen_(s1) + 1;
	size_t s2len = apollo_strlen_(s2) + 1;
	return apollo_strncmp_(s1, s2, (s1len >= s2len) ? s2len : s1len);
}

//+-------------------------------------------------------------------------------------------------------------+
//| Parses detected long options in the form --option=argument.                                                 |
//+-------------------------------------------------------------------------------------------------------------+
//| PARAMETERS:                                                                                                 |
//| * parsed is a pointer to an apollo_parsedopt structure.                                                     |
//| * decopt is a pointer to an apollo_optlist structure containing the declared long and short options.        |
//| * declen is the total amount of declared options in the apollo_optlist structure.                           |
//| * eqlindex is the index of the '=' in the '--option=argument' string.                                       |
//+-------------------------------------------------------------------------------------------------------------+
//| INVARIANTS:                                                                                                 |
//| * parsed, decopt must be non-NULL.                                                                          |
//| * declen must be the exact amount of declared long and short options.                                       |
//+-------------------------------------------------------------------------------------------------------------+
//| RETURN VALUE:                                                                                               |
//| This function will return 0 on success and will return -1 on detected errors.                               |
//+-------------------------------------------------------------------------------------------------------------+
static int apollo_longoptarg_(struct apollo_parsedopt *parsed, const struct apollo_optlist *decopt, size_t declen, size_t eqlindex) {
	for (size_t index = 0; index < declen; index += 1) {
		if (apollo_strncmp_(decopt[index].longopt, parsed->option, eqlindex) != 0) {
			continue;
		}

		parsed->option = decopt[index].longopt;

		if (decopt[index].hasarg == APOLLO_ARG_FALSE || parsed->optarg[0] == '\0') {
			parsed->parse_status = (decopt[index].hasarg == APOLLO_ARG_FALSE) ? APOLLO_UNEXPECTED_ARGUMENT : APOLLO_MISSING_ARGUMENT;
			return -1;
		}

		// APOLLO_ARG_OPTIONAL / APOLLO_ARG_TRUE.
		parsed->optlen += 1;
		return 0;
	}

	((char *)parsed->option)[eqlindex] = '\0';
	parsed->parse_status = APOLLO_UNRECOGNIZED_OPTION;
	return -1;
}

//+-------------------------------------------------------------------------------------------------------------+
//| Parses detected long options in the form --option argument, --option.                                       |
//+-------------------------------------------------------------------------------------------------------------+
//| PARAMETERS:                                                                                                 |
//| * parsed is a pointer to an apollo_parsedopt structure.                                                     |
//| * decopt is a pointer to an apollo_optlist structure containing the declared long and short options.        |
//| * declen is the total amount of declared options in the apollo_optlist structure.                           |
//+-------------------------------------------------------------------------------------------------------------+
//| INVARIANTS:                                                                                                 |
//| * parsed, decopt must be non-NULL.                                                                          |
//| * declen must be the exact amount of declared long and short options.                                       |
//+-------------------------------------------------------------------------------------------------------------+
//| RETURN VALUE:                                                                                               |
//| This function will return 0 on success and will return -1 on detected errors.                               |
//+-------------------------------------------------------------------------------------------------------------+
static int apollo_longoption_(struct apollo_parsedopt *parsed, const struct apollo_optlist *decopt, size_t declen) {
	for (size_t index = 0; index < declen; index += 1) {
		if (apollo_strcmp_(decopt[index].longopt, parsed->option) != 0) {
			continue;
		}

		// Consume the next index in the iterator.
		if (decopt[index].hasarg != APOLLO_ARG_FALSE && parsed->optarg[0] != '-' && parsed->optarg[0] != '\0') {
			parsed->optidx_ += 1;
			parsed->optlen += 1;
			return 0;
		}

		if (decopt[index].hasarg == APOLLO_ARG_TRUE) {
			parsed->parse_status = APOLLO_MISSING_ARGUMENT;
			return -1;
		}

		// APOLLO_ARG_FALSE / APOLLO_ARG_OPTIONAL.
		parsed->optarg = "";
		parsed->optlen += 1;
		return 0;
	}

	parsed->parse_status = APOLLO_UNRECOGNIZED_OPTION;
	return -1;
}

//+-------------------------------------------------------------------------------------------------------------+
//| Checks if the provided character / byte is a valid UTF-8 continuation byte.                                 |
//+-------------------------------------------------------------------------------------------------------------+
//| PARAMETERS:                                                                                                 |
//| * input is the character / byte to check the status of.                                                     |
//+-------------------------------------------------------------------------------------------------------------+
//| RETURN VALUE:                                                                                               |
//| This function will return 0 if the provided byte is a valid UTF-8 continuation byte and -1 if not.          |
//+-------------------------------------------------------------------------------------------------------------+
static int apollo_iscont_(char input) {
	return (((unsigned char)input & 0xC0) == 0x80) ? 0 : -1;
}

//+-------------------------------------------------------------------------------------------------------------+
//| Extracts the UTF-8 represention of the short option currently being parsed.                                 |
//+-------------------------------------------------------------------------------------------------------------+
//| REFERENCE:                                                                                                  |
//+--------------------+--------------+--------------+--------------+--------------+                            |
//|    Code Points     |   1st byte   |   2nd byte   |   3rd byte   |   4th byte   |                            |
//+--------------------+--------------+--------------+--------------+--------------+                            |
//|   U+0000..U+007F   |  0x00..0x7F  |              |              |              |                            |
//|   U+0080..U+07FF   |  0xC2..0xDF  |  0x80..0xBF  |              |              |                            |
//|   U+0800..U+0FFF   |  0xE0        |  0xA0..0xBF  |  0x80..0xBF  |              |                            |
//|   U+1000..U+CFFF   |  0xE1..0xEC  |  0x80..0xBF  |  0x80..0xBF  |              |                            |
//|   U+D000..U+D7FF   |  0xED        |  0x80..0x9F  |  0x80..0xBF  |              |                            |
//|   U+E000..U+FFFF   |  0xEE..0xEF  |  0x80..0xBF  |  0x80..0xBF  |              |                            |
//|  U+10000..U+3FFFF  |  0xF0        |  0x90..0xBF  |  0x80..0xBF  |  0x80..0xBF  |                            |
//|  U+40000..U+FFFFF  |  0xF1..0xF3  |  0x80..0xBF  |  0x80..0xBF  |  0x80..0xBF  |                            |
//| U+100000..U+10FFFF |  0xF4        |  0x80..0x8F  |  0x80..0xBF  |  0x80..0xBF  |                            |
//+--------------------+--------------+--------------+--------------+--------------+----------------------------+
//| PARAMETERS:                                                                                                 |
//| * parsed is a pointer to an apollo_parsedopt structure.                                                     |
//+-------------------------------------------------------------------------------------------------------------+
//| INVARIANTS:                                                                                                 |
//| * parsed must be non-NULL.                                                                                  |
//+-------------------------------------------------------------------------------------------------------------+
//| RETURN VALUE:                                                                                               |
//| This function has no return value. The UTF-8 replacement character u+FFFD is stored in parsed->option       |
//| if the short option being parsed is not valid UTF-8.                                                        |
//+-------------------------------------------------------------------------------------------------------------+
static void apollo_getutf8char_(struct apollo_parsedopt *parsed) {
	unsigned char head = (unsigned char)parsed->option[parsed->shortidx_];

	parsed->error_string_[0] = '-';
	parsed->error_string_[1] = (char)0xEF;
	parsed->error_string_[2] = (char)0xBF;
	parsed->error_string_[3] = (char)0xBD;
	parsed->error_string_[4] = '\0';
	parsed->error_string_[5] = '\0';

	if (head <= 0x7F) {
		parsed->error_string_[1] = parsed->option[parsed->shortidx_];
		parsed->error_string_[2] = '\0';
	}

	if ((head & 0xE0) == 0xC0 && head >= 0xC2 && apollo_iscont_(parsed->option[parsed->shortidx_ + 1]) == 0) {
		parsed->error_string_[1] = parsed->option[parsed->shortidx_];
		parsed->error_string_[2] = parsed->option[parsed->shortidx_ + 1];
		parsed->error_string_[3] = '\0';
	}

	if ((head & 0xF0) == 0xE0
		&& apollo_iscont_(parsed->option[parsed->shortidx_ + 1]) == 0
		&& apollo_iscont_(parsed->option[parsed->shortidx_ + 2]) == 0
		&& (head == 0xE0 && (unsigned char)parsed->option[parsed->shortidx_ + 1] < 0xA0) == 0
		&& (head == 0xED && (unsigned char)parsed->option[parsed->shortidx_ + 1] > 0x9F) == 0)
	{
		parsed->error_string_[1] = parsed->option[parsed->shortidx_];
		parsed->error_string_[2] = parsed->option[parsed->shortidx_ + 1];
		parsed->error_string_[3] = parsed->option[parsed->shortidx_ + 2];
	}

	if ((head & 0xF8) == 0xF0
		&& apollo_iscont_(parsed->option[parsed->shortidx_ + 1]) == 0
		&& apollo_iscont_(parsed->option[parsed->shortidx_ + 2]) == 0
		&& apollo_iscont_(parsed->option[parsed->shortidx_ + 3]) == 0
		&& (head == 0xF0 && (unsigned char)parsed->option[parsed->shortidx_ + 1] < 0x90) == 0
		&& (head > 0xF4 || (head == 0xF4 && (unsigned char)parsed->option[parsed->shortidx_ + 1] > 0x8F)) == 0)
	{
		parsed->error_string_[1] = parsed->option[parsed->shortidx_];
		parsed->error_string_[2] = parsed->option[parsed->shortidx_ + 1];
		parsed->error_string_[3] = parsed->option[parsed->shortidx_ + 2];
		parsed->error_string_[4] = parsed->option[parsed->shortidx_ + 3];
	}

	parsed->option = parsed->error_string_;
}
//+-------------------------------------------------------------------------------------------------------------+
//| Parses detected short options in the form `-o=argument, -vVo=argument, -o argument, -oargument -v...'.      |
//+-------------------------------------------------------------------------------------------------------------+
//| PARAMETERS:                                                                                                 |
//| * parsed is a pointer to an apollo_parsedopt structure.                                                     |
//| * decopt is a pointer to an apollo_optlist structure containing the declared long and short options.        |
//| * declen is the total amount of declared options in the apollo_optlist structure.                           |
//+-------------------------------------------------------------------------------------------------------------+
//| INVARIANTS:                                                                                                 |
//| * parsed, decopt must be non-NULL.                                                                          |
//| * declen must be the exact amount of declared long and short options.                                       |
//+-------------------------------------------------------------------------------------------------------------+
//| RETURN VALUE:                                                                                               |
//| This function will return 0 on success and will return -1 on detected errors.                               |
//+-------------------------------------------------------------------------------------------------------------+
static int apollo_shortoption_(struct apollo_parsedopt *parsed, const struct apollo_optlist *decopt, size_t declen) {
	for (size_t index = 0; index < declen; index += 1) {
		if (decopt[index].shortopt[1] != parsed->option[parsed->shortidx_]) {
			continue;
		}

		// The parsed option is in the form -o=argument.
		if (parsed->option[parsed->shortidx_ + 1] == '=') {
			parsed->optarg = (parsed->option + parsed->shortidx_ + 2);
			parsed->option = decopt[index].shortopt;

			if (decopt[index].hasarg == APOLLO_ARG_FALSE || parsed->optarg[0] == '\0') {
				parsed->parse_status = (decopt[index].hasarg == APOLLO_ARG_FALSE) ? APOLLO_UNEXPECTED_ARGUMENT : APOLLO_MISSING_ARGUMENT;
				return -1;
			}

			// APOLLO_ARG_OPTIONAL / APOLLO_ARG_TRUE.
			parsed->optidx_ += 1;
			parsed->optlen += 1;
			parsed->shortlen_ = 0;
			return 0;
		}

		// The parsed option is in the form -o / -o argument.
		if (parsed->option[parsed->shortidx_ + 1] == '\0' || decopt[index].hasarg == APOLLO_ARG_FALSE) {
			parsed->option = decopt[index].shortopt;

			// Consume the current and next index in the iterator.
			if (decopt[index].hasarg != APOLLO_ARG_FALSE && parsed->optarg[0] != '-' && parsed->optarg[0] != '\0') {
				parsed->optidx_ += 2;
				parsed->optlen += 1;
				parsed->shortlen_ = 0;
				return 0;
			}

			if (decopt[index].hasarg == APOLLO_ARG_TRUE) {
				parsed->parse_status = APOLLO_MISSING_ARGUMENT;
				return -1;
			}

			// APOLLO_ARG_FALSE / APOLLO_ARG_OPTIONAL.
			parsed->optarg = "";
			parsed->optlen += 1;
			parsed->shortidx_ += 1;
			return 0;
		}

		// The parsed option is in the form -oargument.
		parsed->optarg = (parsed->option + parsed->shortidx_ + 1);
		parsed->option = decopt[index].shortopt;

		// APOLLO_ARG_OPTIONAL / APOLLO_ARG_TRUE.
		parsed->optidx_ += 1;
		parsed->optlen += 1;
		parsed->shortlen_ = 0;
		return 0;
	}

	apollo_getutf8char_(parsed);
	parsed->parse_status = APOLLO_INVALID_OPTION;
	return -1;
}

//+-------------------------------------------------------------------------------------------------------------+
//| Checks if an encountered long / short option matches a declared one.                                        |
//+-------------------------------------------------------------------------------------------------------------+
//| PARAMETERS:                                                                                                 |
//| * option is the string pointer containing the parsed long option, i.e., parsed.option.                      |
//| * longopt is the declared / desired long option to match against.                                           |
//| * shortopt is the declared / desired short option to match against.                                         |
//+-------------------------------------------------------------------------------------------------------------+
//| INVARIANTS:                                                                                                 |
//| * option, longopt, shortopt must be non-NULL, null terminated string pointers, Additionally, option must    |
//|   be non-empty.                                                                                             |
//+-------------------------------------------------------------------------------------------------------------+
//| RETURN VALUE:                                                                                               |
//| This function will return 0 if the option matches the provided longopt / shortopt and -1 if it does not.    |
//+-------------------------------------------------------------------------------------------------------------+
int apollo_optcheck(const char *option, const char *longopt, const char *shortopt) {
	return (((longopt[0] != '\0' && apollo_strcmp_(option, longopt) == 0) || (shortopt[0] != '\0' && apollo_strcmp_(option, shortopt) == 0)) == 1) ? 0 : -1;
}

//+-------------------------------------------------------------------------------------------------------------+
//| Returns a pointer to a string containing the error detected while parsing the command line.                 |
//+-------------------------------------------------------------------------------------------------------------+
//| PARAMETERS:                                                                                                 |
//| * parsed is a pointer to an apollo_parsedopt structure.                                                     |
//+-------------------------------------------------------------------------------------------------------------+
//| INVARIANTS:                                                                                                 |
//| * parsed must be a non-NULL pointer to an apollo_parsedopt structure already process by apollo().           |
//+-------------------------------------------------------------------------------------------------------------+
//| RETURN VALUE:                                                                                               |
//| This function will return a string pointer containing the description of the detected error.                |
//+-------------------------------------------------------------------------------------------------------------+
const char *apollo_strerror(const struct apollo_parsedopt *parsed) {
	if (parsed->parse_status == APOLLO_UNRECOGNIZED_OPTION || parsed->parse_status == APOLLO_INVALID_OPTION) {
		return "Unrecognized option";
	}

	if (parsed->parse_status == APOLLO_MISSING_ARGUMENT) {
		return "Missing argument";
	}

	if (parsed->parse_status == APOLLO_UNEXPECTED_ARGUMENT) {
		return "Unexpected argument";
	}

	// argv == NULL || argc == 0 || parsed.parse_status == APOLLO_PARSE_COMPLETE.
	return "Invalid API usage";
}

//+-------------------------------------------------------------------------------------------------------------+
//| A fast and simple, zero dependency, zero dynamic allocation command line argument parser.                   |
//|                                                                                                             |
//| This function supports parsing command line options without arguments (APOLLO_ARG_FALSE), command line      |
//| options which require mandatory arguments (APOLLO_ARG_TRUE), command line options which accept an           |
//| optional argument (APOLLO_ARG_OPTIONAL), and `--' to mark the end of command line options.                  |
//+-------------------------------------------------------------------------------------------------------------+
//| PARAMETERS:                                                                                                 |
//| * argc is the total number of elements stored in argv.                                                      |
//| * argv is a pointer array containing the arguments passed in from the command line.                         |
//| * parsed is a pointer to an allocated apollo_parsedopt structure.                                           |
//| * decopt is a pointer to an apollo_optlist structure containing the declared long and short options.        |
//| * declen is the total amount of declared options in the apollo_optlist structure.                           |
//| * flag is the specifier for enabling extra features:                                                        |
//|   APOLLO_PRESERVE_ARGV:                                                                                     |
//|   Parse argv without modifying its content. Note that after parser completion, parsed->posarg will be       |
//|   NULL and parsed->poslen will either be 0 or will contain the index of the first detected freestanding     |
//|   argument. This flag should be used with caution.                                                          |
//+-------------------------------------------------------------------------------------------------------------+
//| INVARIANTS:                                                                                                 |
//| * parsed, decopt must be non-NULL.                                                                          |
//| * parsed must be zero initialized before passing it into this function.                                     |
//| * The long options and short options in decopt must not contain NULL pointers.                              |
//| * The short options in decopt must not contain more than 2 characters and a terminating null byte.          |
//| * If argv is non-NULL, it must point to writable strings.                                                   |
//| * declen must be the exact amount of declared long and short options and must be > 0.                       |
//+-------------------------------------------------------------------------------------------------------------+
//| RETURN VALUE:                                                                                               |
//| This function will return 0 on success and will return -1 on detected errors or completion of command       |
//| line parsing.                                                                                               |
//+-------------------------------------------------------------------------------------------------------------+
int apollo(int argc, char **argv, struct apollo_parsedopt *parsed, const struct apollo_optlist *decopt, size_t declen, int flag) {
	if (parsed->optidx_ == 0 && (argc == 0 || argv == NULL)) {
		parsed->parse_status = APOLLO_MISSING_COMMANDLINE;
		return -1;
	}

	// Skip argv[0] and the leading `-' in a short option on parser initialization.
	if (parsed->optidx_ == 0) {
		parsed->optidx_ = 1;
		parsed->shortlen_ = 0;
	}

apollo_restart:
	if (parsed->optidx_ == (unsigned int)argc) {
		parsed->posarg = (flag == APOLLO_PRESERVE_ARGV) ? NULL : (const char **)argv;
		parsed->parse_status = APOLLO_PARSE_COMPLETE;
		return -1;
	}

	if (parsed->parse_status == APOLLO_OPTION_END && flag == APOLLO_PRESERVE_ARGV) {
		parsed->poslen = (parsed->poslen == 0) ? parsed->optidx_ : parsed->poslen;
		parsed->posarg = NULL;
		parsed->parse_status = APOLLO_PARSE_COMPLETE;
		return -1;
	}

	char *userinput = argv[parsed->optidx_];

	if (userinput[0] != '-' && flag == APOLLO_PRESERVE_ARGV) {
		parsed->poslen = (parsed->poslen == 0) ? parsed->optidx_ : parsed->poslen;
		parsed->optidx_ += 1;
		goto apollo_restart;
	}

	if (parsed->parse_status == APOLLO_OPTION_END || userinput[0] != '-') {
		argv[parsed->optidx_] = argv[parsed->poslen];
		argv[parsed->poslen ] = userinput;
		parsed->poslen += 1;
		parsed->optidx_ += 1;
		goto apollo_restart;
	}

	if (userinput[1] == '-' && userinput[2] == '\0') {
		parsed->parse_status = APOLLO_OPTION_END;
		parsed->optidx_ += 1;
		goto apollo_restart;
	}

	if (apollo_trimstart_(userinput, '-')[0] == '\0') {
		parsed->parse_status = APOLLO_UNRECOGNIZED_OPTION;
		parsed->option = userinput;
		return -1;
	}

	// The detected long option is in the form '--option=argument'.
	ptrdiff_t eqlindex = -1;

	if (userinput[1] == '-' && (eqlindex = apollo_getposition_(userinput, '=')) != -1) {
		parsed->option = userinput;
		parsed->optarg = (userinput + (size_t)eqlindex + 1);
		parsed->optidx_ += 1;
		return apollo_longoptarg_(parsed, decopt, declen, (size_t)eqlindex);
	}

	// The detected long option is in the form '--option argument' or '--option'.
	if (userinput[1] == '-') {
		parsed->option = userinput;
		parsed->optarg = ((parsed->optidx_ + 1) < (unsigned int)argc) ? argv[(parsed->optidx_ + 1)] : "";
		parsed->optidx_ += 1;
		return apollo_longoption_(parsed, decopt, declen);
	}

	// The detected short option is in the form '-o argument' or '-oargument' or '-o=argument'.
	if (parsed->shortlen_ == 0) {
		parsed->shortidx_ = 1;
		parsed->shortlen_ = apollo_strlen_(userinput);
	}

	if (parsed->shortidx_ == parsed->shortlen_) {
		parsed->optidx_ += 1;
		parsed->shortlen_ = 0;
		goto apollo_restart;
	}

	parsed->option = argv[parsed->optidx_];
	parsed->optarg = ((parsed->optidx_ + 1) < (unsigned int)argc) ? argv[(parsed->optidx_ + 1)] : "";
	return apollo_shortoption_(parsed, decopt, declen);
}
