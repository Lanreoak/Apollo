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
//| Needed for size_t, NULL and ptrdiff_t. Provide your own definitions for -nostdlib environments.             |
//+-------------------------------------------------------------------------------------------------------------+
#include <stddef.h>

#include "apollo.h"

//+-------------------------------------------------------------------------------------------------------------+
//| Strips all matching Needle characters from the start of the specified string.                               |
//+--------------+----------------------------------------------------------------------------------------------+
//|  PARAMETERS  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > Input is the string to search through for the Needle character.                                           |
//| > Needle is the character to trim from the start of Input.                                                  |
//+--------------+----------------------------------------------------------------------------------------------+
//|  INVARIANTS  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > Input must be a non-NULL, NUL terminated string.                                                          |
//+--------------+----------------------------------------------------------------------------------------------+
//| RETURN VALUE |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| Returns the string with all the Needle characters trimmed from the start. If no Needle characters are       |
//| found, the Input string is returned as-is instead.                                                          |
//+-------------------------------------------------------------------------------------------------------------+
static const char *ApolloTrimStart__(const char *Input, char Needle) {
	size_t Index = 0;

	while (Input[Index] == Needle) {
		Index += 1;
	}

	return Input + Index;
}

//+-------------------------------------------------------------------------------------------------------------+
//| Finds the index of the first occurrence of a particular character in the specified string.                  |
//+--------------+----------------------------------------------------------------------------------------------+
//|  PARAMETERS  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > Input is the string to search through for the Needle character.                                           |
//| > Needle is the character to search for in the Input string.                                                |
//+--------------+----------------------------------------------------------------------------------------------+
//|  INVARIANTS  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > Input must be a non-NULL, NUL terminated string.                                                          |
//+--------------+----------------------------------------------------------------------------------------------+
//| RETURN VALUE |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| Will either return a positive integer that is the index of the needle character or -1 if the string         |
//| does not contain the specified needle character.                                                            |
//+-------------------------------------------------------------------------------------------------------------+
static ptrdiff_t ApolloGetPosition__(const char *Input, char Needle) {
	for (const char *Current = Input; Current[0] != '\0'; Current += 1) {
		if (Current[0] == Needle) {
			return Current - Input;
		}
	}

	return -1;
}

//+-------------------------------------------------------------------------------------------------------------+
//| Calculates the length of the specified string.                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//|  PARAMETERS  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > Input is the string to calculate the length of.                                                           |
//+--------------+----------------------------------------------------------------------------------------------+
//|  INVARIANTS  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > Input must be a non-NULL, NUL terminated string.                                                          |
//+--------------+----------------------------------------------------------------------------------------------+
//| RETURN VALUE |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| Returns a size_t containing the number of characters in the Input, excluding the trailing NUL byte.         |
//+-------------------------------------------------------------------------------------------------------------+
static size_t ApolloStrLen__(const char *Input) {
	size_t Length = 0;

	while (Input[Length] != '\0') {
		Length += 1;
	}

	return Length;
}

//+-------------------------------------------------------------------------------------------------------------+
//| Compares two strings without taking the locale of either into account.                                      |
//+--------------+----------------------------------------------------------------------------------------------+
//|  PARAMETERS  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > S1 and S2 are the strings to compare.                                                                     |
//+--------------+----------------------------------------------------------------------------------------------+
//|  INVARIANTS  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > S1, S2 must be non-NULL, NUL terminated strings.                                                          |
//+--------------+----------------------------------------------------------------------------------------------+
//| RETURN VALUE |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| Will either return 1 if the length of S1 is greater than that of S2, -1 if the length of S2 is greater      |
//| than that of S1, 0 if both strings are the same, and -2 if not.                                             |
//+-------------------------------------------------------------------------------------------------------------+
static int ApolloStrCmp__(const char *S1, const char *S2) {
	if (S1[0] == '\0' && S2[0] == '\0') {
		return 0;
	}

	size_t S1Len = ApolloStrLen__(S1);
	size_t S2Len = ApolloStrLen__(S2);

	if (S1Len != S2Len) {
		return (S1Len > S2Len) ? 1 : -1;
	}

	for (size_t Index = 0; Index < S1Len; Index += 1) {
		if (S1[Index] != S2[Index]) {
			return -2;
		}
	}

	return 0;
}

//+-------------------------------------------------------------------------------------------------------------+
//| Checks if the provided character / byte is a valid UTF-8 continuation byte.                                 |
//+--------------+----------------------------------------------------------------------------------------------+
//|  PARAMETERS  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > Input is the character to check the status of.                                                            |
//+--------------+----------------------------------------------------------------------------------------------+
//| RETURN VALUE |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| This function will return 0 if the provided byte is a valid UTF-8 continuation byte and -1 if not.          |
//+-------------------------------------------------------------------------------------------------------------+
static int ApolloIsCont__(char Input) {
	return (((unsigned char)Input & 0xC0) == 0x80) ? 0 : -1;
}

//+-------------------------------------------------------------------------------------------------------------+
//| Extracts the UTF-8 represention of the short option currently being parsed.                                 |
//+--------------+----------------------------------------------------------------------------------------------+
//|  REFERENCE   |                                                                                              |
//+--------------+-----------+--------------------+--------------------+--------------------+-------------------+
//|       Code Points        |      1st byte      |      2nd byte      |      3rd byte      |     4th byte      |
//+--------------------------+--------------------+--------------------+--------------------+-------------------+
//|      U+0000..U+007F      |     0x00..0x7F     |                    |                    |                   |
//|      U+0080..U+07FF      |     0xC2..0xDF     |     0x80..0xBF     |                    |                   |
//|      U+0800..U+0FFF      |     0xE0           |     0xA0..0xBF     |     0x80..0xBF     |                   |
//|      U+1000..U+CFFF      |     0xE1..0xEC     |     0x80..0xBF     |     0x80..0xBF     |                   |
//|      U+D000..U+D7FF      |     0xED           |     0x80..0x9F     |     0x80..0xBF     |                   |
//|      U+E000..U+FFFF      |     0xEE..0xEF     |     0x80..0xBF     |     0x80..0xBF     |                   |
//|     U+10000..U+3FFFF     |     0xF0           |     0x90..0xBF     |     0x80..0xBF     |    0x80..0xBF     |
//|     U+40000..U+FFFFF     |     0xF1..0xF3     |     0x80..0xBF     |     0x80..0xBF     |    0x80..0xBF     |
//|    U+100000..U+10FFFF    |     0xF4           |     0x80..0x8F     |     0x80..0xBF     |    0x80..0xBF     |
//+--------------+-----------+--------------------+--------------------+--------------------+-------------------+
//|  PARAMETERS  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > Parsed is a pointer to an ApolloParsedOpt structure.                                                      |
//+--------------+----------------------------------------------------------------------------------------------+
//|  INVARIANTS  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > Parsed must be non-NULL.                                                                                  |
//+--------------+----------------------------------------------------------------------------------------------+
//| RETURN VALUE |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| This function has no return value. The UTF-8 replacement character U+FFFD (�) is stored in the Option       |
//| field of the ApolloParsedOpt structure, if the short option being parsed is not valid UTF-8.                |
//+-------------------------------------------------------------------------------------------------------------+
static void ApolloGetUtf8Char__(struct ApolloParsedOpt *Parsed) {
	unsigned char Head = (unsigned char)Parsed->Option[Parsed->ShortIdx__ + 0];
	unsigned char Next = (unsigned char)Parsed->Option[Parsed->ShortIdx__ + 1];

	Parsed->OptionBuffer__[0] = '-';

	if (Head <= 0x7F) {
		Parsed->OptionBuffer__[1] = Parsed->Option[Parsed->ShortIdx__];
		Parsed->OptionBuffer__[2] = '\0';
		Parsed->Option = Parsed->OptionBuffer__;
		return;
	}

	if ((Head & 0xE0) == 0xC0 && Head >= 0xC2 && ApolloIsCont__(Parsed->Option[Parsed->ShortIdx__ + 1]) == 0) {
		Parsed->OptionBuffer__[1] = Parsed->Option[Parsed->ShortIdx__ + 0];
		Parsed->OptionBuffer__[2] = Parsed->Option[Parsed->ShortIdx__ + 1];
		Parsed->OptionBuffer__[3] = '\0';
		Parsed->Option = Parsed->OptionBuffer__;
		return;
	}

	if ((Head & 0xF0) == 0xE0) {
		if (ApolloIsCont__(Parsed->Option[Parsed->ShortIdx__ + 1]) == -1 || ApolloIsCont__(Parsed->Option[Parsed->ShortIdx__ + 2]) == -1) {
			goto ApolloReplacement;
		}

		if ((Head == 0xE0 && Next < 0xA0) || (Head == 0xED && Next > 0x9F)) {
			goto ApolloReplacement;
		}

		for (size_t Index = 1; Index <= 3; Index += 1) {
			Parsed->OptionBuffer__[Index] = Parsed->Option[Parsed->ShortIdx__ + (Index - 1)];
		}

		Parsed->OptionBuffer__[4] = '\0';
		Parsed->Option = Parsed->OptionBuffer__;
		return;
	}

	if ((Head & 0xF8) == 0xF0) {
		for (size_t Index = 1; Index <= 3; Index += 1) {
			if (ApolloIsCont__(Parsed->Option[Parsed->ShortIdx__ + Index]) == -1) {
				goto ApolloReplacement;
			}
		}

		if (Head > 0xF4 || (Head == 0xF0 && Next < 0x90) || (Head == 0xF4 && Next > 0x8F)) {
			goto ApolloReplacement;
		}

		for (size_t Index = 1; Index <= 4; Index += 1) {
			Parsed->OptionBuffer__[Index] = Parsed->Option[Parsed->ShortIdx__ + (Index - 1)];
		}

		Parsed->OptionBuffer__[5] = '\0';
		Parsed->Option = Parsed->OptionBuffer__;
		return;
	}

ApolloReplacement:
	Parsed->OptionBuffer__[1] = (char)0xEF;
	Parsed->OptionBuffer__[2] = (char)0xBF;
	Parsed->OptionBuffer__[3] = (char)0xBD;
	Parsed->OptionBuffer__[4] = '\0';
	Parsed->Option = Parsed->OptionBuffer__;
}

//+-------------------------------------------------------------------------------------------------------------+
//| Parses detected long options in the form --option=argument.                                                 |
//+--------------+----------------------------------------------------------------------------------------------+
//|  PARAMETERS  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > Parsed is a pointer to an ApolloParsedOpt structure.                                                      |
//| > DecOpt is a pointer to an array of ApolloOptList structures containing the user declared long and         |
//|   short options.                                                                                            |
//| > DecOptLen is the total number of declared options in DecOpt.                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//|  INVARIANTS  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > Parsed, DecOpt must be non-NULL pointers.                                                                 |
//+--------------+----------------------------------------------------------------------------------------------+
//| RETURN VALUE |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| This function will return 0 on success and on detected errors will return -1 and set the ParserStatus       |
//| field of the ApolloParsedOpt structure to either APOLLO_UNEXPECTED_ARGUMENT, APOLLO_MISSING_ARGUMENT,       |
//| APOLLO_UNRECOGNIZED_OPTION or APOLLO_INVALID_API_USAGE depending on the type of error detected.             |
//+-------------------------------------------------------------------------------------------------------------+
static int ApolloLongOptArg__(struct ApolloParsedOpt *Parsed, const struct ApolloOptList *DecOpt, size_t DecOptLen) {
	for (size_t Index = 0; Index < DecOptLen; Index += 1) {
		if (ApolloStrCmp__(DecOpt[Index].LongOpt, Parsed->Option) != 0) {
			continue;
		}

		if (DecOpt[Index].HasArg == APOLLO_ARG_FALSE || Parsed->OptArg[0] == '\0') {
			Parsed->ParserStatus = (DecOpt[Index].HasArg == APOLLO_ARG_FALSE) ? APOLLO_UNEXPECTED_ARGUMENT : APOLLO_MISSING_ARGUMENT;
			return -1;
		}

		if (DecOpt[Index].HasArg == APOLLO_ARG_TRUE || DecOpt[Index].HasArg == APOLLO_ARG_OPTIONAL) {
			Parsed->OptLen += 1;
			return 0;
		}

		Parsed->ParserStatus = APOLLO_INVALID_API_USAGE;
		return -1;
	}

	Parsed->ParserStatus = APOLLO_UNRECOGNIZED_OPTION;
	return -1;
}

//+-------------------------------------------------------------------------------------------------------------+
//| Parses detected long options in the form --option argument, --option.                                       |
//+--------------+----------------------------------------------------------------------------------------------+
//|  PARAMETERS  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > Parsed is a pointer to an ApolloParsedOpt structure.                                                      |
//| > DecOpt is a pointer to an array of ApolloOptList structures containing the user declared long and         |
//|   short options.                                                                                            |
//| > DecOptLen is the total number of declared options in DecOpt.                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//|  INVARIANTS  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > Parsed, DecOpt must be non-NULL pointers.                                                                 |
//+--------------+----------------------------------------------------------------------------------------------+
//| RETURN VALUE |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| This function will return 0 on success and on detected errors will return -1 and set the ParserStatus       |
//| field of the ApolloParsedOpt structure to either APOLLO_UNEXPECTED_ARGUMENT, APOLLO_MISSING_ARGUMENT,       |
//| APOLLO_UNRECOGNIZED_OPTION or APOLLO_INVALID_API_USAGE depending on the type of error detected.             |
//+-------------------------------------------------------------------------------------------------------------+
static int ApolloLongOption__(struct ApolloParsedOpt *Parsed, const struct ApolloOptList *DecOpt, size_t DecOptLen) {
	for (size_t Index = 0; Index < DecOptLen; Index += 1) {
		if (ApolloStrCmp__(DecOpt[Index].LongOpt, Parsed->Option) != 0) {
			continue;
		}

		// Consume the next index in the iterator.
		if (DecOpt[Index].HasArg != APOLLO_ARG_FALSE && Parsed->OptArg[0] != '\0' && Parsed->OptArg[0] != '-') {
			Parsed->OptIdx__ += 1;
			Parsed->OptLen += 1;
			return 0;
		}

		if (DecOpt[Index].HasArg == APOLLO_ARG_TRUE) {
			Parsed->ParserStatus = APOLLO_MISSING_ARGUMENT;
			return -1;
		}

		if (DecOpt[Index].HasArg == APOLLO_ARG_FALSE || DecOpt[Index].HasArg == APOLLO_ARG_OPTIONAL) {
			Parsed->OptArg = Parsed->OptionBuffer__;
			Parsed->OptLen += 1;
			return 0;
		}

		Parsed->ParserStatus = APOLLO_INVALID_API_USAGE;
		return -1;
	}

	Parsed->ParserStatus = APOLLO_UNRECOGNIZED_OPTION;
	return -1;
}

//+-------------------------------------------------------------------------------------------------------------+
//| Parses detected short options in the form `-o=argument, -vVo=argument, -o argument, -oargument -v...'.      |
//+--------------+----------------------------------------------------------------------------------------------+
//|  PARAMETERS  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > Parsed is a pointer to an ApolloParsedOpt structure.                                                      |
//| > DecOpt is a pointer to an array of ApolloOptList structures containing the user declared long and         |
//|   short options.                                                                                            |
//| > DecOptLen is the total number of declared options in DecOpt.                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//|  INVARIANTS  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > Parsed, DecOpt must be non-NULL pointers.                                                                 |
//+--------------+----------------------------------------------------------------------------------------------+
//| RETURN VALUE |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| This function will return 0 on success and on detected errors will return -1 and set the ParserStatus       |
//| field of the ApolloParsedOpt structure to either APOLLO_UNEXPECTED_ARGUMENT, APOLLO_MISSING_ARGUMENT,       |
//| APOLLO_INVALID_OPTION or APOLLO_INVALID_API_USAGE depending on the type of error detected.                  |
//+-------------------------------------------------------------------------------------------------------------+
static int ApolloShortOption__(struct ApolloParsedOpt *Parsed, const struct ApolloOptList *DecOpt, size_t DecOptLen) {
	for (size_t Index = 0; Index < DecOptLen; Index += 1) {
		if (DecOpt[Index].ShortOpt[1] != Parsed->Option[Parsed->ShortIdx__]) {
			continue;
		}

		Parsed->OptionBuffer__[0] = '-';
		Parsed->OptionBuffer__[1] = Parsed->Option[Parsed->ShortIdx__];
		Parsed->OptionBuffer__[2] = '\0';

		// The parsed option is in the form -o=argument.
		if (Parsed->Option[Parsed->ShortIdx__ + 1] == '=') {
			Parsed->OptArg = (Parsed->Option + Parsed->ShortIdx__ + 2);
			Parsed->Option = Parsed->OptionBuffer__;

			if (DecOpt[Index].HasArg == APOLLO_ARG_FALSE || Parsed->OptArg[0] == '\0') {
				Parsed->ParserStatus = (DecOpt[Index].HasArg == APOLLO_ARG_FALSE) ? APOLLO_UNEXPECTED_ARGUMENT : APOLLO_MISSING_ARGUMENT;
				return -1;
			}

			if (DecOpt[Index].HasArg == APOLLO_ARG_TRUE || DecOpt[Index].HasArg == APOLLO_ARG_OPTIONAL) {
				Parsed->OptIdx__ += 1;
				Parsed->OptLen += 1;
				Parsed->ShortLen__ = 0;
				return 0;
			}

			Parsed->ParserStatus = APOLLO_INVALID_API_USAGE;
			return -1;
		}

		// The parsed option is in the form -o / -o argument.
		if (Parsed->Option[Parsed->ShortIdx__ + 1] == '\0' || DecOpt[Index].HasArg == APOLLO_ARG_FALSE) {
			Parsed->Option = Parsed->OptionBuffer__;

			// Consume the current and next index in the iterator.
			if (DecOpt[Index].HasArg != APOLLO_ARG_FALSE && Parsed->OptArg[0] != '\0' && Parsed->OptArg[0] != '-') {
				Parsed->OptIdx__ += 2;
				Parsed->OptLen += 1;
				Parsed->ShortLen__ = 0;
				return 0;
			}

			if (DecOpt[Index].HasArg == APOLLO_ARG_TRUE) {
				Parsed->ParserStatus = APOLLO_MISSING_ARGUMENT;
				return -1;
			}

			if (DecOpt[Index].HasArg == APOLLO_ARG_FALSE || DecOpt[Index].HasArg == APOLLO_ARG_OPTIONAL) {
				Parsed->OptArg = Parsed->OptionBuffer__ + 2;
				Parsed->OptLen += 1;
				Parsed->ShortIdx__ += 1;
				return 0;
			}

			Parsed->ParserStatus = APOLLO_INVALID_API_USAGE;
			return -1;
		}

		// The parsed option is in the form -oargument.
		{
			Parsed->OptArg = (Parsed->Option + Parsed->ShortIdx__ + 1);
			Parsed->Option = Parsed->OptionBuffer__;

			if (DecOpt[Index].HasArg == APOLLO_ARG_TRUE || DecOpt[Index].HasArg == APOLLO_ARG_OPTIONAL) {
				Parsed->OptIdx__ += 1;
				Parsed->OptLen += 1;
				Parsed->ShortLen__ = 0;
				return 0;
			}

			Parsed->ParserStatus = APOLLO_INVALID_API_USAGE;
			return -1;
		}
	}

	ApolloGetUtf8Char__(Parsed);
	Parsed->ParserStatus = APOLLO_INVALID_OPTION;
	return -1;
}

//+-------------------------------------------------------------------------------------------------------------+
//| Checks if a parsed long / short option matches a declared one.                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//|  PARAMETERS  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > Parsed is a pointer to an ApolloParsedOpt structure.                                                      |
//| > LongOpt is the user declared long option to match against.                                                |
//| > ShortOpt is the user declared short option to match against.                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//|  INVARIANTS  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > Parsed must be a non-NULL pointer to an ApolloParsedOpt structure being processed by Apollo().            |
//| > LongOpt, ShortOpt must be non-NULL, NUL terminated strings.                                               |
//+--------------+----------------------------------------------------------------------------------------------+
//| RETURN VALUE |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| This function will return 0 if the parsed option matches LongOpt or ShortOpt and will return -1 if not.     |
//+-------------------------------------------------------------------------------------------------------------+
int ApolloOptCheck(const struct ApolloParsedOpt *Parsed, const char *LongOpt, const char *ShortOpt) {
	if (LongOpt[0] != '\0' && ApolloStrCmp__(Parsed->Option, LongOpt) == 0) {
		return 0;
	}

	if (ShortOpt[0] != '\0' && ApolloStrCmp__(Parsed->Option, ShortOpt) == 0) {
		return 0;
	}

	return -1;
}

//+-------------------------------------------------------------------------------------------------------------+
//| Returns a string containing the error detected while parsing the command line.                              |
//+--------------+----------------------------------------------------------------------------------------------+
//|  PARAMETERS  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > Parsed is a pointer to an ApolloParsedOpt structure.                                                      |
//+--------------+----------------------------------------------------------------------------------------------+
//|  INVARIANTS  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > Parsed must be a non-NULL pointer to an ApolloParsedOpt structure already process by Apollo().            |
//| > This function should only be called if Apollo() returned -1 and the ParserStatus field of the             |
//|   ApolloParsedOpt structure != APOLLO_PARSE_COMPLETE.                                                       |
//+--------------+----------------------------------------------------------------------------------------------+
//|  GUARANTEES  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > When the ParserStatus field of the ApolloParsedOpt structure is either of APOLLO_UNRECOGNIZED_OPTION,     |
//|   APOLLO_INVALID_OPTION or APOLLO_MISSING_ARGUMENT, The Option field will contain the option Apollo         |
//|   failed to parse. Additionally, when the ParserStatus is APOLLO_UNEXPECTED_ARGUMENT, the OptArg field      |
//|   will contain the unexpected argument.                                                                     |
//+--------------+----------------------------------------------------------------------------------------------+
//| RETURN VALUE |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| This function will return a non empty, NUL terminated, readonly string containing the description of        |
//| the detected error.                                                                                         |
//+-------------------------------------------------------------------------------------------------------------+
const char *ApolloStrError(const struct ApolloParsedOpt *Parsed) {
	if (Parsed->ParserStatus == APOLLO_UNRECOGNIZED_OPTION || Parsed->ParserStatus == APOLLO_INVALID_OPTION) {
		return "Unrecognized option";
	}

	if (Parsed->ParserStatus == APOLLO_MISSING_ARGUMENT) {
		return "Missing argument";
	}

	if (Parsed->ParserStatus == APOLLO_UNEXPECTED_ARGUMENT) {
		return "Unexpected argument";
	}

	// Parsed->ParserStatus == APOLLO_MISSING_COMMANDLINE || Parsed->ParserStatus == APOLLO_INVALID_OPTION.
	return "Invalid API usage";
}

//+-------------------------------------------------------------------------------------------------------------+
//| A fast and simple, zero dependency, zero dynamic allocation command line argument parser.                   |
//|                                                                                                             |
//| This function supports parsing command line options without arguments (APOLLO_ARG_FALSE), command line      |
//| options which require mandatory arguments (APOLLO_ARG_TRUE), command line options which accept an           |
//| optional argument (APOLLO_ARG_OPTIONAL), and '--' to mark the end of command line options.                  |
//+--------------+----------------------------------------------------------------------------------------------+
//|  PARAMETERS  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > Argc is the total number of elements stored in the command line pointer array, Argv.                      |
//| > Argv is a pointer array containing the arguments passed in from the command line.                         |
//| > Parsed is a pointer to an ApolloParsedOpt structure. It is used by Apollo to return the results of the    |
//|   passes made by the Parser.                                                                                |
//| > DecOpt is a pointer to an array of ApolloOptList structures containing the user declared long and         |
//|   short options.                                                                                            |
//| > DecOptLen is the total number of declared options in DecOpt.                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//|    FLAGS     |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > APOLLO_SUBCOMMAND_MODE                                                                                    |
//|   In this mode, Apollo functions exactly like it would when this option is not specified, until a           |
//|   freestanding argument is detected, in which case, Apollo will immediately abort and return -1, the        |
//|   ParserStatus field of the ApolloParsedOpt structure will be APOLLO_PARSE_COMPLETE, the PosArg field       |
//|   will be NULL, and the PosLen field will contain the index of the detected argument.                       |
//|                                                                                                             |
//|   For example, where Argv = [ "ProgramName", "--threads", "2323", "SubCommand", "--help" ]. SubCommand      |
//|   is the first freestanding / non-option argument and is where apollo will cease parsing. Subcommands       |
//|   can then subsequently be parsed by shifting the command line pointer forward by the PosLen value.         |
//|   i.e., (Argc - (int)Parsed->PosLen, Argv + Parsed->PosLen).                                                |
//|                                                                                                             |
//|   Refer to the examples in the example/src/subcommand directory for more information.                       |
//+--------------+----------------------------------------------------------------------------------------------+
//|  INVARIANTS  |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| > Parsed, DecOpt must be non-NULL pointers. Additionally, Parsed must be zero initialized before passing    |
//|   it into this function.                                                                                    |
//| > The declared long and short options in DecOpt must not contain NULL pointers and must be NUL terminated   |
//|   strings. Additionally, the declared short options must not contain more than 3 characters, trailing NUL   |
//|   byte inclusive.                                                                                           |
//| > Declared long options must start with a double hypen, likewise declared short options can only start      |
//|   with a single hypen. i.e., "--help" or "-h".                                                              |
//| > If Argv is non-NULL, it must point to writable / modifiable strings.                                      |
//+--------------+----------------------------------------------------------------------------------------------+
//| RETURN VALUE |                                                                                              |
//+--------------+----------------------------------------------------------------------------------------------+
//| This function will either return 0 if no errors are detected or will return -1 on detected errors or on     |
//| successful completion of command line parsing. i.e., when the ParserStatus field in the ApolloParsedOpt     |
//| structure == APOLLO_PARSE_COMPLETE.                                                                         |
//|                                                                                                             |
//| Because of the "streaming" nature of Apollo. The actual error condition to check for when -1 is returned,   |
//| is if Parsed->ParserStatus == APOLLO_PARSE_COMPLETE or not.                                                 |
//+-------------------------------------------------------------------------------------------------------------+
int Apollo(int Argc, char **Argv, struct ApolloParsedOpt *Parsed, const struct ApolloOptList *DecOpt, size_t DecOptLen, int Flag) {
	if (Parsed->OptIdx__ == 0 && (Argc == 0 || Argv == NULL)) {
		Parsed->ParserStatus = APOLLO_MISSING_COMMANDLINE;
		return -1;
	}

	// Skip the program name and the leading hypen in a short option on parser initialization.
	if (Parsed->OptIdx__ == 0) {
		Parsed->OptIdx__ = 1;
		Parsed->ShortLen__ = 0;
	}

ApolloRestart:
	if (Parsed->OptIdx__ == (unsigned int)Argc) {
		Parsed->PosArg = (Flag == APOLLO_SUBCOMMAND_MODE) ? NULL : (const char **)Argv;
		Parsed->ParserStatus = APOLLO_PARSE_COMPLETE;
		return -1;
	}

	// The option currently being parsed.
	char *UserInput = Argv[Parsed->OptIdx__];

	if ((UserInput[0] != '-' || Parsed->ParserStatus == APOLLO_OPTION_END) && Flag == APOLLO_SUBCOMMAND_MODE) {
		Parsed->PosLen = Parsed->OptIdx__;
		Parsed->PosArg = NULL;
		Parsed->ParserStatus = APOLLO_PARSE_COMPLETE;
		return -1;
	}

	if (UserInput[0] != '-' || Parsed->ParserStatus == APOLLO_OPTION_END) {
		Argv[Parsed->OptIdx__] = Argv[Parsed->PosLen];
		Parsed->OptIdx__ += 1;

		Argv[Parsed->PosLen] = UserInput;
		Parsed->PosLen += 1;

		goto ApolloRestart;
	}

	if (UserInput[1] == '-' && UserInput[2] == '\0') {
		Parsed->ParserStatus = APOLLO_OPTION_END;
		Parsed->OptIdx__ += 1;
		goto ApolloRestart;
	}

	if (ApolloTrimStart__(UserInput, '-')[0] == '\0') {
		Parsed->ParserStatus = APOLLO_UNRECOGNIZED_OPTION;
		Parsed->Option = UserInput;
		return -1;
	}

	// The detected option is in the form '--option=argument'.
	{
		ptrdiff_t EqlIndex = -1;

		if (UserInput[1] == '-' && (EqlIndex = ApolloGetPosition__(UserInput, '=')) != -1) {
			UserInput[(size_t)EqlIndex] = '\0';

			Parsed->Option = UserInput;
			Parsed->OptArg = (UserInput + (size_t)EqlIndex + 1);

			Parsed->OptIdx__ += 1;
			return ApolloLongOptArg__(Parsed, DecOpt, DecOptLen);
		}
	}

	// The detected option is in the form '--option argument' or '--option'.
	if (UserInput[1] == '-') {
		Parsed->OptionBuffer__[0] = '\0';

		Parsed->Option = UserInput;
		Parsed->OptArg = ((Parsed->OptIdx__ + 1) < (unsigned int)Argc) ? Argv[(Parsed->OptIdx__ + 1)] : Parsed->OptionBuffer__;

		Parsed->OptIdx__ += 1;
		return ApolloLongOption__(Parsed, DecOpt, DecOptLen);
	}

	// The detected option is in the form '-o argument' or '-oargument' or '-o=argument'.
	{
		if (Parsed->ShortLen__ == 0) {
			Parsed->ShortIdx__ = 1;
			Parsed->ShortLen__ = ApolloStrLen__(UserInput);
		}

		if (Parsed->ShortIdx__ == Parsed->ShortLen__) {
			Parsed->ShortLen__ = 0;
			Parsed->OptIdx__ += 1;
			goto ApolloRestart;
		}

		Parsed->OptionBuffer__[0] = '\0';

		Parsed->Option = UserInput;
		Parsed->OptArg = ((Parsed->OptIdx__ + 1) < (unsigned int)Argc) ? Argv[(Parsed->OptIdx__ + 1)] : Parsed->OptionBuffer__;

		return ApolloShortOption__(Parsed, DecOpt, DecOptLen);
	}
}
