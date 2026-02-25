//+=============================================================================================================+
//| Copyright (C) 2025-2026 Kolade Ayomide                                                                      |
//+=============================================================================================================+
//| This file is part of Apollo: <https://codeberg.org/Lanre/Apollo/>.                                          |
//+=============================================================================================================+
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
//+=============================================================================================================+

#include <Apollo.h>

//+=============================================================================================================+
//| Removes all matching Needle bytes from the start of the specified string.                                   |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Input is the string to search through.                                                                    |
//| * Needle is the character to trim from the start of Input.                                                  |
//+=============================================================================================================+
//| PRECONDITIONS                                                                                               |
//+=============================================================================================================+
//| * Input must be a non-NULL, NUL terminated string.                                                          |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return Input with all the Needle bytes trimmed from the start, and If no Needle bytes    |
//| were found, Input is returned as-is.                                                                        |
//+=============================================================================================================+
static inline const char *ApolloTrimStart__(const char *Input, char Needle) {
	while (Input[0] == Needle) {
		Input += 1;
	}

	return Input;
}

//+=============================================================================================================+
//| Finds and returns the index of the Needle byte in the specified string.                                     |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Input is the string to search through.                                                                    |
//| * Needle is the character to search for in Input.                                                           |
//+=============================================================================================================+
//| PRECONDITIONS                                                                                               |
//+=============================================================================================================+
//| * Input must be a non-NULL, NUL terminated string.                                                          |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return the index of the Needle byte on success, and will return -1, if no Needle byte    |
//| is present in Input.                                                                                        |
//+=============================================================================================================+
static inline ptrdiff_t ApolloGetPosition__(const char *Input, char Needle) {
	for (const char *Ptr = Input; Ptr[0] != '\0'; Ptr += 1) {
		if (Ptr[0] == Needle) {
			return Ptr - Input;
		}
	}

	return -1;
}

//+=============================================================================================================+
//| Swaps the string at Argv[Apollo->PosLen] with the one at Argv[Apollo->OptInd__] and increases the value     |
//| of both indexes by 1.                                                                                       |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Apollo is the pointer to the structure used to process the command line arguments.                        |
//| * Argv is the array containing the arguments passed in from the command line.                               |
//+=============================================================================================================+
//| PRECONDITIONS                                                                                               |
//+=============================================================================================================+
//| * Apollo and Argv must be non-NULL pointers.                                                                |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function has no return value.                                                                          |
//+=============================================================================================================+
static inline void ApolloSwapIndex__(struct Apollo *Apollo, char *Argv[]) {
	char *Ptr = Argv[Apollo->OptInd__];

	Argv[Apollo->OptInd__] = Argv[Apollo->PosLen];
	Argv[Apollo->PosLen  ] = Ptr;

	Apollo->OptInd__ += 1;
	Apollo->PosLen   += 1;
}

//+=============================================================================================================+
//| Compares two strings without taking the locale of either into account.                                      |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * S1 and S2 are the strings to compare.                                                                     |
//+=============================================================================================================+
//| PRECONDITIONS                                                                                               |
//+=============================================================================================================+
//| * S1, S2 must be non-NULL, NUL terminated strings.                                                          |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 if both strings are the same, and will return a positive or negative number     |
//| that is the difference of the first non matching byte if not.                                               |
//+=============================================================================================================+
static int ApolloStrCmp__(const char *S1, const char *S2) {
	unsigned char C1;
	unsigned char C2;
	int Diff;

	while (1) {
		C1 = (unsigned char)S1[0];
		C2 = (unsigned char)S2[0];
		Diff = C1 - C2;

		if (C1 == '\0' || Diff != 0) {
			return Diff;
		}

		S1 += 1;
		S2 += 1;
	}
}

//+=============================================================================================================+
//| Parses long options in the form --option=argument or --/option=argument.                                    |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Apollo is the pointer to the structure used to process the command line arguments.                        |
//| * OptList is the array of structures containing the registered long and short options.                      |
//| * ListLen is the total number of registered options in OptList.                                             |
//+=============================================================================================================+
//| PRECONDITIONS                                                                                               |
//+=============================================================================================================+
//| * Apollo, OptList must be non-NULL pointers.                                                                |
//| * ListLen must be the exact number of option entries in OptList.                                            |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and if an error is detected, this function will return a negative   |
//| number that corresponds to the detected state.                                                              |
//+=============================================================================================================+
static int ApolloLongOptArg__(struct Apollo *Apollo, struct ApolloOptList OptList[], size_t ListLen) {
	// The alternate option syntax was specified.
	int AltOpt = (Apollo->Option[2] == '/') ? 0 : -1;

	for (size_t Index = 0; Index < ListLen; Index += 1) {
		if (ApolloStrCmp__(&OptList[Index].LongOpt[(AltOpt == 0) ? 2 : 0], &Apollo->Option[(AltOpt == 0) ? 3 : 0]) != 0) {
			continue;
		}

		Apollo->Option = OptList[Index].LongOpt;

		if (OptList[Index].HasArg == APOLLO_ARG_NULLARGS) {
			return (Apollo->ParserStatus = APOLLO_EXIT_INVALID_OPTARG);
		}

		if (OptList[Index].HasArg != APOLLO_ARG_REQUIRED && OptList[Index].HasArg != APOLLO_ARG_OPTIONAL) {
			return (Apollo->ParserStatus = APOLLO_EXIT_API_MISUSE);
		}

		if (Apollo->OptArg[0] == '\0') {
			return (Apollo->ParserStatus = APOLLO_EXIT_MISSING_OPTARG);
		}

		Apollo->OptLen += 1;
		return 0;
	}

	return (Apollo->ParserStatus = APOLLO_EXIT_INVALID_LNGOPT);
}

//+=============================================================================================================+
//| Parses long options in the form --option argument, --/option argument, --option, --/option.                 |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Apollo is the pointer to the structure used to process the command line arguments.                        |
//| * OptList is the array of structures containing the registered long and short options.                      |
//| * ListLen is the total number of registered options in OptList.                                             |
//+=============================================================================================================+
//| PRECONDITIONS                                                                                               |
//+=============================================================================================================+
//| * Apollo, OptList must be non-NULL pointers.                                                                |
//| * ListLen must be the exact number of option entries in OptList.                                            |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and if an error is detected, this function will return a negative   |
//| number that corresponds to the detected state.                                                              |
//+=============================================================================================================+
static int ApolloLongOption__(struct Apollo *Apollo, struct ApolloOptList OptList[], size_t ListLen) {
	// The alternate option syntax was specified.
	int AltOpt = (Apollo->Option[2] == '/') ? 0 : -1;

	for (size_t Index = 0; Index < ListLen; Index += 1) {
		if (ApolloStrCmp__(&OptList[Index].LongOpt[(AltOpt == 0) ? 2 : 0], &Apollo->Option[(AltOpt == 0) ? 3 : 0]) != 0) {
			continue;
		}

		Apollo->Option = OptList[Index].LongOpt;

		if (OptList[Index].HasArg == APOLLO_ARG_REQUIRED || OptList[Index].HasArg == APOLLO_ARG_OPTIONAL) {
			if (Apollo->OptArg[0] != '\0' && Apollo->OptArg[0] != '-') {
				Apollo->OptInd__ += 1;
				Apollo->OptLen   += 1;
				return 0;
			}
		}

		if (OptList[Index].HasArg == APOLLO_ARG_REQUIRED) {
			return (Apollo->ParserStatus = APOLLO_EXIT_MISSING_OPTARG);
		}

		if (OptList[Index].HasArg == APOLLO_ARG_NULLARGS || OptList[Index].HasArg == APOLLO_ARG_OPTIONAL) {
			Apollo->OptArg = "";
			Apollo->OptLen += 1;
			return 0;
		}

		return (Apollo->ParserStatus = APOLLO_EXIT_API_MISUSE);
	}

	return (Apollo->ParserStatus = APOLLO_EXIT_INVALID_LNGOPT);
}

//+=============================================================================================================+
//| Calculates the length of the specified string.                                                              |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Input is the string to calculate the length of.                                                           |
//+=============================================================================================================+
//| PRECONDITIONS                                                                                               |
//+=============================================================================================================+
//| * Input must be a non-NULL, NUL terminated string.                                                          |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return a size_t containing the number of bytes in Input, excluding the terminating       |
//| NUL byte.                                                                                                   |
//+=============================================================================================================+
static inline size_t ApolloStrLen__(const char *Input) {
	size_t Length = 0;

	while (Input[Length] != '\0') {
		Length += 1;
	}

	return Length;
}

//+=============================================================================================================+
//| Checks if the specified byte is a valid UTF-8 continuation byte.                                            |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Input is the character to check the status of.                                                            |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 if the provided byte is a valid UTF-8 continuation byte and -1 if not.          |
//+=============================================================================================================+
static int ApolloIsCont__(char Input) {
	return (((unsigned char)Input & 0xC0) == 0x80) ? 0 : -1;
}

//+=============================================================================================================+
//| Extracts the UTF-8 represention of the short option currently being parsed.                                 |
//+=============================================================================================================+
//|  REFERENCE                                                                                                  |
//+==========================+====================+====================+====================+===================+
//|       Code Points        |      1st byte      |      2nd byte      |      3rd byte      |     4th byte      |
//+==========================+====================+====================+====================+===================+
//|      U+0000..U+007F      |     0x00..0x7F     |                    |                    |                   |
//|      U+0080..U+07FF      |     0xC2..0xDF     |     0x80..0xBF     |                    |                   |
//|      U+0800..U+0FFF      |     0xE0           |     0xA0..0xBF     |     0x80..0xBF     |                   |
//|      U+1000..U+CFFF      |     0xE1..0xEC     |     0x80..0xBF     |     0x80..0xBF     |                   |
//|      U+D000..U+D7FF      |     0xED           |     0x80..0x9F     |     0x80..0xBF     |                   |
//|      U+E000..U+FFFF      |     0xEE..0xEF     |     0x80..0xBF     |     0x80..0xBF     |                   |
//|     U+10000..U+3FFFF     |     0xF0           |     0x90..0xBF     |     0x80..0xBF     |    0x80..0xBF     |
//|     U+40000..U+FFFFF     |     0xF1..0xF3     |     0x80..0xBF     |     0x80..0xBF     |    0x80..0xBF     |
//|    U+100000..U+10FFFF    |     0xF4           |     0x80..0x8F     |     0x80..0xBF     |    0x80..0xBF     |
//+==========================+====================+====================+====================+===================+
//|  PARAMETERS                                                                                                 |
//+=============================================================================================================+
//| * Apollo is the pointer to the structure used to process the command line arguments.                        |
//+=============================================================================================================+
//| PRECONDITIONS                                                                                               |
//+=============================================================================================================+
//| * Apollo must be a non-NULL pointer already processed by ApolloShortOption__                                |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function has no return value. The Utf8Buffer__ field of the Apollo structure is used to store the      |
//| UTF-8 representation of the short option. If the short option being parsed is invalid, the UTF-8            |
//| replacement character U+FFFD (�) would be stored instead.                                                   |
//+=============================================================================================================+
static void ApolloGetUtf8Char__(struct Apollo *Apollo) {
	const char *Option = &Apollo->Option[Apollo->ShtInd__];

	unsigned char Head = (unsigned char)Option[0];
	unsigned char Next = (unsigned char)Option[1];

	Apollo->Utf8Buffer__[0] = '-';
	Apollo->Utf8Buffer__[1] = (char)Head;
	Apollo->Utf8Buffer__[2] = (char)Next;

	if (Head <= 0x7F) {
		Apollo->Utf8Buffer__[2] = '\0';
		return;
	}

	if ((Head & 0xE0) == 0xC0 && Head >= 0xC2 && ApolloIsCont__((char)Next) == 0) {
		Apollo->Utf8Buffer__[3] = '\0';
		return;
	}

	if ((Head & 0xF0) == 0xE0) {
		if (ApolloIsCont__((char)Next) == -1 || ApolloIsCont__(Option[2]) == -1) {
			goto SetReplacementChar;
		}

		if ((Head == 0xE0 && Next < 0xA0) || (Head == 0xED && Next > 0x9F)) {
			goto SetReplacementChar;
		}

		Apollo->Utf8Buffer__[3] = Option[2];
		Apollo->Utf8Buffer__[4] = '\0';
		return;
	}

	if ((Head & 0xF8) == 0xF0) {
		if (ApolloIsCont__((char)Next) == -1 || ApolloIsCont__(Option[2]) == -1 || ApolloIsCont__(Option[3]) == -1) {
			goto SetReplacementChar;
		}

		if (Head > 0xF4 || (Head == 0xF0 && Next < 0x90) || (Head == 0xF4 && Next > 0x8F)) {
			goto SetReplacementChar;
		}

		Apollo->Utf8Buffer__[3] = Option[2];
		Apollo->Utf8Buffer__[4] = Option[3];
		Apollo->Utf8Buffer__[5] = '\0';
		return;
	}

	SetReplacementChar:
		Apollo->Utf8Buffer__[1] = (char)0xEF;
		Apollo->Utf8Buffer__[2] = (char)0xBF;
		Apollo->Utf8Buffer__[3] = (char)0xBD;
		Apollo->Utf8Buffer__[4] = '\0';
}

//+=============================================================================================================+
//| Parses short options in the form -o=argument, -/o=argument, -vVo=argument, -/vVo=argument, ...              |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Apollo is the pointer to the structure used to process the command line arguments.                        |
//| * OptList is the array of structures containing the registered long and short options.                      |
//| * ListLen is the total number of registered options in OptList.                                             |
//+=============================================================================================================+
//| PRECONDITIONS                                                                                               |
//+=============================================================================================================+
//| * Apollo, OptList must be non-NULL pointers.                                                                |
//| * ListLen must be the exact number of option entries in OptList.                                            |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and if an error is detected, this function will return a negative   |
//| number that corresponds to the detected state.                                                              |
//+=============================================================================================================+
static int ApolloShortOption__(struct Apollo *Apollo, struct ApolloOptList OptList[], size_t ListLen) {
	for (size_t Index = 0; Index < ListLen; Index += 1) {
		if (OptList[Index].ShortOpt[1] != Apollo->Option[Apollo->ShtInd__]) {
			continue;
		}

		// The short option is in the form '-o=argument' or '-/o=argument'.
		if (Apollo->Option[Apollo->ShtInd__ + 1] == '=') {
			Apollo->OptArg = &Apollo->Option[Apollo->ShtInd__ + 2];
			Apollo->Option = OptList[Index].ShortOpt;

			if (OptList[Index].HasArg == APOLLO_ARG_NULLARGS) {
				return (Apollo->ParserStatus = APOLLO_EXIT_INVALID_OPTARG);
			}

			if (OptList[Index].HasArg != APOLLO_ARG_REQUIRED && OptList[Index].HasArg != APOLLO_ARG_OPTIONAL) {
				return (Apollo->ParserStatus = APOLLO_EXIT_API_MISUSE);
			}

			if (Apollo->OptArg[0] == '\0') {
				return (Apollo->ParserStatus = APOLLO_EXIT_MISSING_OPTARG);
			}

			Apollo->OptInd__ += 1;
			Apollo->ShtLen__  = 0;
			Apollo->OptLen   += 1;
			return 0;
		}

		// The short option is in the form '-oo', '-/oo', '-o', '-/o', '-o argument' or '-/oargument'.
		if (Apollo->Option[Apollo->ShtInd__ + 1] == '\0' || OptList[Index].HasArg == APOLLO_ARG_NULLARGS) {
			Apollo->Option = OptList[Index].ShortOpt;

			if (OptList[Index].HasArg == APOLLO_ARG_REQUIRED || OptList[Index].HasArg == APOLLO_ARG_OPTIONAL) {
				if (Apollo->OptArg[0] != '\0' && Apollo->OptArg[0] != '-') {
					Apollo->OptInd__ += 2;
					Apollo->ShtLen__  = 0;
					Apollo->OptLen   += 1;
					return 0;
				}
			}

			if (OptList[Index].HasArg == APOLLO_ARG_REQUIRED) {
				return (Apollo->ParserStatus = APOLLO_EXIT_MISSING_OPTARG);
			}

			if (OptList[Index].HasArg == APOLLO_ARG_NULLARGS || OptList[Index].HasArg == APOLLO_ARG_OPTIONAL) {
				Apollo->OptArg   = "";
				Apollo->ShtInd__ += 1;
				Apollo->OptLen   += 1;
				return 0;
			}

			return (Apollo->ParserStatus = APOLLO_EXIT_API_MISUSE);
		}

		Apollo->OptArg = &Apollo->Option[Apollo->ShtInd__ + 1];
		Apollo->Option = OptList[Index].ShortOpt;

		// The short option is in the form '-oargument' or '-/oargument'.
		if (OptList[Index].HasArg == APOLLO_ARG_REQUIRED || OptList[Index].HasArg == APOLLO_ARG_OPTIONAL) {
			Apollo->OptInd__ += 1;
			Apollo->ShtLen__  = 0;
			Apollo->OptLen   += 1;
			return 0;
		}

		return (Apollo->ParserStatus = APOLLO_EXIT_API_MISUSE);
	}

	ApolloGetUtf8Char__(Apollo);
	Apollo->Option = Apollo->Utf8Buffer__;

	return (Apollo->ParserStatus = APOLLO_EXIT_INVALID_SHTOPT);
}

//+=============================================================================================================+
//| Checks if a parsed long / short option matches a registered one.                                            |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Apollo is the pointer to the structure used to process the command line arguments.                        |
//| * LongOpt is the registered long option to match against.                                                   |
//| * ShortOpt is the registered short option to match against.                                                 |
//+=============================================================================================================+
//| PRECONDITIONS                                                                                               |
//+=============================================================================================================+
//| * Apollo, LongOpt, ShortOpt must be non-NULL pointers. Additionally LongOpt and ShortOpt must be NUL        |
//|   terminated strings.                                                                                       |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 if the parsed option matches LongOpt or ShortOpt and will return -1 if not.     |
//+=============================================================================================================+
int ApolloOptCheck(struct Apollo *Apollo, const char *LongOpt, const char *ShortOpt) {
	if (LongOpt[0] != '\0' && ApolloStrCmp__(Apollo->Option, LongOpt) == 0) {
		return 0;
	}

	if (ShortOpt[0] != '\0' && ApolloStrCmp__(Apollo->Option, ShortOpt) == 0) {
		return 0;
	}

	return -1;
}

//+=============================================================================================================+
//| A fast and simple, zero dependency, zero dynamic allocation command line argument parser.                   |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Argc is the total number of elements stored in the command line array, Argv.                              |
//| * Argv is the array containing the arguments passed in from the command line.                               |
//| * Apollo is the pointer to the structure used to process the command line arguments.                        |
//| * OptList is the array of structures containing the registered long and short options.                      |
//| * ListLen is the total number of registered options in OptList.                                             |
//| * Flag                                                                                                      |
//|   APOLLO_MODE_SUBCOMMAND                                                                                    |
//|   In this mode, ApolloParseOpt functions exactly like it would when this flag is not specified, until a     |
//|   non-option argument is detected, in which case, ApolloParseOpt will immediately cease parsing and         |
//|   return APOLLO_EXIT_NO_FAILURE, the PosArg field in the Apollo structure will be NULL, and the PosLen      |
//|   field will contain the index of the detected argument.                                                    |
//+=============================================================================================================+
//| PRECONDITIONS                                                                                               |
//+=============================================================================================================+
//| * Apollo and OptList must be non-NULL pointers. Additionally, Apollo must be zero initialized before        |
//|   calling this function.                                                                                    |
//| * The preconditions of OptList must not be violated.                                                        |
//| * Argv must be a non-NULL pointer to an array of writable / modifiable strings.                             |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and if an error is detected or Argv has been parsed completely,     |
//| this function will return a negative number that corresponds to the detected state.                         |
//+=============================================================================================================+
int ApolloParseOpt(int Argc, char *Argv[], struct Apollo *Apollo, struct ApolloOptList OptList[], size_t ListLen, int Flag) {
	if (Apollo->OptInd__ == 0) {
		if (Argc <= 0 || Argv == NULL) {
			return (Apollo->ParserStatus = APOLLO_EXIT_API_MISUSE);
		}

		// On initialization, skip Argv[0].
		Apollo->OptInd__ = 1;
	}

	ResumeParsing:
		// Argv[Argc] has been reached. Command line parsing is complete.
		if (Apollo->OptInd__ == Argc) {
			Apollo->PosArg = ((Flag & APOLLO_MODE_SUBCOMMAND) == APOLLO_MODE_SUBCOMMAND) ? NULL : Argv;
			return (Apollo->ParserStatus = APOLLO_EXIT_NO_FAILURE);
		}

		char *CurOpt = Argv[Apollo->OptInd__];

		// A previously detected short option is still being parsed. Avoid unnecessary checks.
		if (Apollo->ShtLen__ != 0) {
			goto ResumeShortOptParsing;
		}

		// A non-option argument or '-' has been detected. '-' as an argument usually means
		// "read arguments from the standard input".
		if (CurOpt[0] != '-' || CurOpt[1] == '\0') {
			if ((Flag & APOLLO_MODE_SUBCOMMAND) == APOLLO_MODE_SUBCOMMAND) {
				Apollo->PosLen = (size_t)Apollo->OptInd__;
				return (Apollo->ParserStatus = APOLLO_EXIT_NO_FAILURE);
			}

			ApolloSwapIndex__(Apollo, Argv);
			goto ResumeParsing;
		}

		// '--' has been detected in the command line, stop parsing options.
		if (CurOpt[1] == '-' && CurOpt[2] == '\0') {
			Apollo->OptInd__ += 1;

			if ((Flag & APOLLO_MODE_SUBCOMMAND) == APOLLO_MODE_SUBCOMMAND) {
				Apollo->PosLen = (Apollo->OptInd__ < Argc) ? (size_t)Apollo->OptInd__ : 0;
				return (Apollo->ParserStatus = APOLLO_EXIT_NO_FAILURE);
			}

			while (Apollo->OptInd__ < Argc) {
				ApolloSwapIndex__(Apollo, Argv);
			}

			Apollo->PosArg = Argv;
			return (Apollo->ParserStatus = APOLLO_EXIT_NO_FAILURE);
		}

		// The current option is either '---', '----', ...
		if (ApolloTrimStart__(CurOpt, '-')[0] == '\0') {
			Apollo->Option = CurOpt;
			return (Apollo->ParserStatus = (CurOpt[1] == '\0') ? APOLLO_EXIT_INVALID_SHTOPT : APOLLO_EXIT_INVALID_LNGOPT);
		}

		if (CurOpt[1] == '-') {
			ptrdiff_t EqlInd = ApolloGetPosition__(CurOpt, '=');

			// The detected option is a long option in the form '--option=argument' or '--/option=argument'.
			if (EqlInd != -1) {
				CurOpt[(size_t)EqlInd] = '\0';

				Apollo->Option = CurOpt;
				Apollo->OptArg = &CurOpt[(size_t)EqlInd + 1];
			}
			// The detected option is a long option in the form '--option argument', '--/option argument', '--option' or '--/option'.
			else {
				Apollo->Option = CurOpt;
				Apollo->OptArg = (Apollo->OptInd__ + 1 < Argc) ? Argv[Apollo->OptInd__ + 1] : "";
			}

			int RetVal = (EqlInd != -1) ? ApolloLongOptArg__(Apollo, OptList, ListLen) : ApolloLongOption__(Apollo, OptList, ListLen);
			Apollo->OptInd__ += 1;

			if (CurOpt[2] == '/' && RetVal == 0) {
				Apollo->OptLen -= 1;
				goto ResumeParsing;
			}

			return RetVal;
		}

		// The detected option is a short option in the form '-o argument', '-/o argument', '-oargument', '-/oargument'...
		if (Apollo->ShtLen__ == 0) {
			Apollo->ShtInd__ = (CurOpt[1] == '/') ? 2 : 1;
			Apollo->ShtLen__ = ApolloStrLen__(CurOpt);
		}

		ResumeShortOptParsing:
			if (Apollo->ShtInd__ == Apollo->ShtLen__) {
				Apollo->ShtLen__  = 0;
				Apollo->OptInd__ += 1;
				goto ResumeParsing;
			}

			Apollo->Option = CurOpt;
			Apollo->OptArg = (Apollo->OptInd__ + 1 < Argc) ? Argv[Apollo->OptInd__ + 1] : "";

			int RetVal = ApolloShortOption__(Apollo, OptList, ListLen);

			if (CurOpt[1] == '/' && RetVal == 0) {
				Apollo->OptLen -= 1;
				goto ResumeParsing;
			}

			return RetVal;
}
