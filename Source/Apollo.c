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
//| FOREWARNING                                                                                                 |
//+=============================================================================================================+
//| * Input must be passed in as a non-NULL pointer.                                                            |
//| * Input must be a NUL terminated string.                                                                    |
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
//| FOREWARNING                                                                                                 |
//+=============================================================================================================+
//| * Input must be passed in as a non-NULL pointer.                                                            |
//| * Input must be a NUL terminated string.                                                                    |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return the index of the Needle byte on success, and will return -1, if no Needle byte    |
//| is present in Input.                                                                                        |
//+=============================================================================================================+
static inline ptrdiff_t__ ApolloGetPosition__(const char *Input, char Needle) {
	for (const char *Ptr = Input; Ptr[0] != '\0'; Ptr += 1) {
		if (Ptr[0] == Needle) {
			return Ptr - Input;
		}
	}

	return -1;
}

//+=============================================================================================================+
//| Compares two strings without taking the locale of either into account.                                      |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * S1 and S2 are the strings to compare.                                                                     |
//+=============================================================================================================+
//| FOREWARNING                                                                                                 |
//+=============================================================================================================+
//| * S1, S2 must be passed in as non-NULL pointers.                                                            |
//| * S1, S2 must be NUL terminated strings.                                                                    |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 if both strings are the same, and will return a positive or negative number     |
//| that is the difference of the first non matching byte if not.                                               |
//+=============================================================================================================+
static int ApolloStrCmp__(const char *S1, const char *S2) {
	while (1) {
		unsigned char C1 = (unsigned char)S1[0];
		unsigned char C2 = (unsigned char)S2[0];
		int Diff = C1 - C2;

		if (C1 == '\0' || Diff != 0) {
			return Diff;
		}

		S1 += 1;
		S2 += 1;
	}
}

//+=============================================================================================================+
//| Calculates the length of the specified string.                                                              |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Input is the string to calculate the length of.                                                           |
//+=============================================================================================================+
//| FOREWARNING                                                                                                 |
//+=============================================================================================================+
//| * Input must be passed in as a non-NULL pointer.                                                            |
//| * Input must be a NUL terminated string.                                                                    |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return the number of bytes in Input, excluding the terminating NUL byte.                 |
//+=============================================================================================================+
static inline size_t__ ApolloStrLen__(const char *Input) {
	size_t__ Length = 0;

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
//| * Apollo is the Apollo structure used to process the command line arguments.                                |
//+=============================================================================================================+
//| FOREWARNING                                                                                                 |
//+=============================================================================================================+
//| * Apollo must be passed in as a non-NULL pointer.                                                           |
//| * Apollo must have already been processed by ApolloShortOption__                                            |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function has no return value.                                                                          |
//+=============================================================================================================+
static void ApolloGetUtf8Char__(struct Apollo *Apollo) {
	const char *Option = &Apollo->Option[Apollo->ShtInd__];

	unsigned char Head = (unsigned char)Option[0];
	unsigned char Next = (unsigned char)Option[1];

	Apollo->Buffer__[0] = '-';
	Apollo->Buffer__[1] = (char)Head;
	Apollo->Buffer__[2] = (char)Next;

	if (Head <= 0x7F) {
		Apollo->Buffer__[2] = '\0';
		return;
	}

	if ((Head & 0xE0) == 0xC0 && Head >= 0xC2 && ApolloIsCont__((char)Next) == 0) {
		Apollo->Buffer__[3] = '\0';
		return;
	}

	if ((Head & 0xF0) == 0xE0) {
		if (ApolloIsCont__((char)Next) < 0 || ApolloIsCont__(Option[2]) < 0) {
			goto SetReplacementChar;
		}

		if ((Head == 0xE0 && Next < 0xA0) || (Head == 0xED && Next > 0x9F)) {
			goto SetReplacementChar;
		}

		Apollo->Buffer__[3] = Option[2];
		Apollo->Buffer__[4] = '\0';
		return;
	}

	if ((Head & 0xF8) == 0xF0) {
		if (ApolloIsCont__((char)Next) < 0 || ApolloIsCont__(Option[2]) < 0 || ApolloIsCont__(Option[3]) < 0) {
			goto SetReplacementChar;
		}

		if (Head > 0xF4 || (Head == 0xF0 && Next < 0x90) || (Head == 0xF4 && Next > 0x8F)) {
			goto SetReplacementChar;
		}

		Apollo->Buffer__[3] = Option[2];
		Apollo->Buffer__[4] = Option[3];
		Apollo->Buffer__[5] = '\0';
		return;
	}

	SetReplacementChar:
		Apollo->Buffer__[1] = (char)0xEF;
		Apollo->Buffer__[2] = (char)0xBF;
		Apollo->Buffer__[3] = (char)0xBD;
		Apollo->Buffer__[4] = '\0';
}

//+=============================================================================================================+
//| Parses long options in the form --option=argument or --/option=argument.                                    |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Apollo is the Apollo structure used to process the command line arguments.                                |
//| * OptList is the array containing registered options.                                                       |
//| * ListLen is the total number of objects stored in OptList.                                                 |
//+=============================================================================================================+
//| FOREWARNING                                                                                                 |
//+=============================================================================================================+
//| * Apollo, OptList must be passed in as non-NULL pointers.                                                   |
//| * ListLen must be the exact number of option entries in OptList.                                            |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and on errors, this function will return a negative number that     |
//| corresponds to the detected state.                                                                          |
//+=============================================================================================================+
static int ApolloLongOptArg__(struct Apollo *Apollo, struct ApolloOpt OptList[], size_t__ ListLen) {
	for (size_t__ Index = 0; Index < ListLen; Index += 1) {
		if (OptList[Index].LngOpt[0] != '-' || OptList[Index].LngOpt[1] != '-') {
			continue;
		}

		if (ApolloStrCmp__(&OptList[Index].LngOpt[2], &Apollo->Option[(Apollo->Option[2] == '/') ? 3 : 2]) != 0) {
			continue;
		}

		Apollo->Ident  = OptList[Index].Ident;
		Apollo->Option = OptList[Index].LngOpt;

		switch (OptList[Index].HasArg) {
			case APOLLO_ARG_NOOPTARG:
				return APOLLO_EXIT_INVOPTARG;

			case APOLLO_ARG_OPTIONAL:
			case APOLLO_ARG_REQUIRED:
				if (Apollo->OptArg[0] == '\0') {
					return APOLLO_EXIT_MISOPTARG;
				}

				Apollo->OptLen += 1;
				return 0;

			default:
				return APOLLO_EXIT_VIOLATION;
		}
	}

	return APOLLO_EXIT_INVLNGOPT;
}

//+=============================================================================================================+
//| Parses long options in the form --option argument, --/option argument, --option, --/option.                 |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Apollo is the Apollo structure used to process the command line arguments.                                |
//| * OptList is the array containing registered options.                                                       |
//| * ListLen is the total number of objects stored in OptList.                                                 |
//+=============================================================================================================+
//| FOREWARNING                                                                                                 |
//+=============================================================================================================+
//| * Apollo, OptList must be passed in as non-NULL pointers.                                                   |
//| * ListLen must be the exact number of option entries in OptList.                                            |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and on errors, this function will return a negative number that     |
//| corresponds to the detected state.                                                                          |
//+=============================================================================================================+
static int ApolloLongOption__(struct Apollo *Apollo, struct ApolloOpt OptList[], size_t__ ListLen) {
	for (size_t__ Index = 0; Index < ListLen; Index += 1) {
		if (OptList[Index].LngOpt[0] != '-' || OptList[Index].LngOpt[1] != '-') {
			continue;
		}

		if (ApolloStrCmp__(&OptList[Index].LngOpt[2], &Apollo->Option[(Apollo->Option[2] == '/') ? 3 : 2]) != 0) {
			continue;
		}

		Apollo->Ident  = OptList[Index].Ident;
		Apollo->Option = OptList[Index].LngOpt;

		switch (OptList[Index].HasArg) {
			case APOLLO_ARG_OPTIONAL:
				if (Apollo->OptArg[0] != '\0' && Apollo->OptArg[0] != '-') {
					Apollo->OptInd__ += 1;
					Apollo->OptLen   += 1;
					return 0;
				}
				// Fallthrough.

			case APOLLO_ARG_NOOPTARG:
				Apollo->OptArg = "";
				Apollo->OptLen += 1;
				return 0;

			case APOLLO_ARG_REQUIRED:
				if (Apollo->OptArg[0] == '\0' || Apollo->OptArg[0] == '-') {
					return APOLLO_EXIT_MISOPTARG;
				}

				Apollo->OptInd__ += 1;
				Apollo->OptLen   += 1;
				return 0;

			default:
				return APOLLO_EXIT_VIOLATION;
		}
	}

	return APOLLO_EXIT_INVLNGOPT;
}

//+=============================================================================================================+
//| Parses short options in the form -o=argument, -/o=argument, -vVo=argument, -/vVo=argument, ...              |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Apollo is the Apollo structure used to process the command line arguments.                                |
//| * OptList is the array containing registered options.                                                       |
//| * ListLen is the total number of objects stored in OptList.                                                 |
//+=============================================================================================================+
//| FOREWARNING                                                                                                 |
//+=============================================================================================================+
//| * Apollo, OptList must be passed in as non-NULL pointers.                                                   |
//| * ListLen must be the exact number of option entries in OptList.                                            |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and on errors, this function will return a negative number that     |
//| corresponds to the detected state.                                                                          |
//+=============================================================================================================+
static int ApolloShortOption__(struct Apollo *Apollo, struct ApolloOpt OptList[], size_t__ ListLen) {
	for (size_t__ Index = 0; Index < ListLen; Index += 1) {
		if (OptList[Index].ShtOpt[0] != '-' || OptList[Index].ShtOpt[1] != Apollo->Option[Apollo->ShtInd__]) {
			continue;
		}

		const char *Option = Apollo->Option;

		Apollo->Ident  = OptList[Index].Ident;
		Apollo->Option = OptList[Index].ShtOpt;

		switch (OptList[Index].HasArg) {
			case APOLLO_ARG_NOOPTARG:
				switch (Option[Apollo->ShtInd__ + 1]) {
					case '=':
						Apollo->OptArg = &Option[Apollo->ShtInd__ + 2];
						return APOLLO_EXIT_INVOPTARG;

					case '\0':
						Apollo->OptInd__ += 1;
						Apollo->ShtLen__  = 0;
						// Fallthrough.

					default:
						Apollo->OptArg   = "";
						Apollo->ShtInd__ += 1;
						Apollo->OptLen   += 1;
						return 0;
				}

			case APOLLO_ARG_OPTIONAL:
				switch (Option[Apollo->ShtInd__ + 1]) {
					case '\0':
						if (Apollo->OptArg[0] == '\0' || Apollo->OptArg[0] == '-') {
							Apollo->OptArg   = "";
							Apollo->OptInd__ += 1;
							Apollo->ShtLen__  = 0;
							Apollo->OptLen   += 1;
							return 0;
						}

						Apollo->OptInd__ += 2;
						Apollo->ShtLen__  = 0;
						Apollo->OptLen   += 1;
						return 0;

					case '=':
						if ((Apollo->OptArg = &Option[Apollo->ShtInd__ + 2])[0] == '\0') {
							return APOLLO_EXIT_MISOPTARG;
						}

						Apollo->OptInd__ += 1;
						Apollo->ShtLen__  = 0;
						Apollo->OptLen   += 1;
						return 0;

					default:
						Apollo->OptArg    = &Option[Apollo->ShtInd__ + 1];
						Apollo->OptInd__ += 1;
						Apollo->ShtLen__  = 0;
						Apollo->OptLen   += 1;
						return 0;
				}

			case APOLLO_ARG_REQUIRED:
				switch (Option[Apollo->ShtInd__ + 1]) {
					case '\0':
						if (Apollo->OptArg[0] == '\0' || Apollo->OptArg[0] == '-') {
							return APOLLO_EXIT_MISOPTARG;
						}

						Apollo->OptInd__ += 2;
						Apollo->ShtLen__  = 0;
						Apollo->OptLen   += 1;
						return 0;

					case '=':
						if ((Apollo->OptArg = &Option[Apollo->ShtInd__ + 2])[0] == '\0') {
							return APOLLO_EXIT_MISOPTARG;
						}

						Apollo->OptInd__ += 1;
						Apollo->ShtLen__  = 0;
						Apollo->OptLen   += 1;
						return 0;

					default:
						Apollo->OptArg    = &Option[Apollo->ShtInd__ + 1];
						Apollo->OptInd__ += 1;
						Apollo->ShtLen__  = 0;
						Apollo->OptLen   += 1;
						return 0;
				}

			default:
				return APOLLO_EXIT_VIOLATION;
		}
	}

	ApolloGetUtf8Char__(Apollo);
	Apollo->Option = Apollo->Buffer__;

	return APOLLO_EXIT_INVSHTOPT;
}

//+=============================================================================================================+
//| Command line argument parser.                                                                               |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Argc is the total number of objects stored in Argv.                                                       |
//| * Argv is the array containing the command line arguments to parse.                                         |
//| * Apollo is the Apollo structure to store the parsed command line arguments into.                           |
//| * OptList is the array containing registered options.                                                       |
//| * ListLen is the total number of objects stored in OptList.                                                 |
//| * Flag                                                                                                      |
//|   APOLLO_PARSE_SUBCOMMAND                                                                                   |
//|   Stop parsing and immediately return if a non-option argument is detected.                                 |
//+=============================================================================================================+
//| FOREWARNING                                                                                                 |
//+=============================================================================================================+
//| * Argv, Apollo, OptList must be passed in as non-NULL pointers.                                             |
//| * Apollo must be zero initialized before calling this function.                                             |
//| * Argv must contain modifiable strings and Argc must be the exact number of strings in Argv.                |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and on errors, or if Argv has been parsed completely, this          |
//| function will return a negative number that corresponds to the detected state.                              |
//+=============================================================================================================+
int ApolloParseOpt(int Argc, char *Argv[], struct Apollo *Apollo, struct ApolloOpt OptList[], size_t__ ListLen, int Flag) {
	if (Apollo->OptInd__ == 0) {
		if (Argc <= 0 || Argv == NULL__) {
			return APOLLO_EXIT_VIOLATION;
		}

		Apollo->OptInd__ = 1;
	}

	char *CurOpt = NULL__;
	char *TmpOpt = NULL__;
	int Error = 0;

	ResumeParsing:
		if (Apollo->OptInd__ == Argc) {
			Apollo->PosArg = Argv;
			return APOLLO_EXIT_NOFAILURE;
		}

		if ((Apollo->Option = CurOpt = Argv[Apollo->OptInd__]) == NULL__) {
			return APOLLO_EXIT_VIOLATION;
		}

		// A previously detected short option is still being parsed. Avoid unnecessary checks.
		if (Apollo->ShtLen__ != 0) {
			goto ResumeShortOptParsing;
		}

		if (CurOpt[0] != '-' || CurOpt[1] == '\0') {
			if ((Flag & APOLLO_PARSE_SUBCOMMAND) == APOLLO_PARSE_SUBCOMMAND) {
				Apollo->PosArg = Argv + Apollo->OptInd__;
				Apollo->PosLen = Argc - Apollo->OptInd__;
				return APOLLO_EXIT_NOFAILURE;
			}

			TmpOpt = Argv[Apollo->OptInd__];
			Argv[Apollo->OptInd__] = Argv[Apollo->PosLen];
			Argv[Apollo->PosLen  ] = TmpOpt;
			Apollo->OptInd__ += 1;
			Apollo->PosLen   += 1;
			goto ResumeParsing;
		}

		if (CurOpt[1] == '-' && CurOpt[2] == '\0') {
			Apollo->OptInd__ += 1;

			if ((Flag & APOLLO_PARSE_SUBCOMMAND) == APOLLO_PARSE_SUBCOMMAND) {
				Apollo->PosArg = &Argv[Apollo->OptInd__];
				Apollo->PosLen = Argc - Apollo->OptInd__;
				return APOLLO_EXIT_NOFAILURE;
			}

			while (Apollo->OptInd__ < Argc) {
				TmpOpt = Argv[Apollo->OptInd__];
				Argv[Apollo->OptInd__] = Argv[Apollo->PosLen];
				Argv[Apollo->PosLen  ] = TmpOpt;
				Apollo->OptInd__ += 1;
				Apollo->PosLen   += 1;
			}

			Apollo->PosArg = Argv;
			return APOLLO_EXIT_NOFAILURE;
		}

		if (ApolloTrimStart__(CurOpt, '-')[0] == '\0') {
			return APOLLO_EXIT_INVLNGOPT;
		}

		if (CurOpt[1] == '-') {
			ptrdiff_t__ EqlInd = ApolloGetPosition__(CurOpt, '=');

			if (EqlInd != -1) {
				CurOpt[(size_t__)EqlInd] = '\0';
				Apollo->OptArg = &CurOpt[(size_t__)EqlInd + 1];
				Error = ApolloLongOptArg__(Apollo, OptList, ListLen);
			}
			else {
				if ((Apollo->OptArg = (Apollo->OptInd__ + 1 < Argc) ? Argv[Apollo->OptInd__ + 1] : "") == NULL__) {
					return APOLLO_EXIT_VIOLATION;
				}

				Error = ApolloLongOption__(Apollo, OptList, ListLen);
			}

			Apollo->OptInd__ += 1;

			if (Error == 0 && CurOpt[2] == '/') {
				Apollo->OptLen -= 1;
				goto ResumeParsing;
			}

			return Error;
		}

		if (Apollo->ShtLen__ == 0) {
			Apollo->ShtLen__ = ApolloStrLen__(CurOpt);
			Apollo->ShtInd__ = (CurOpt[1] == '/' && Apollo->ShtLen__ != 2) ? 2 : 1;
		}

		ResumeShortOptParsing:
			if (Apollo->ShtInd__ == Apollo->ShtLen__) {
				Apollo->ShtLen__  = 0;
				Apollo->OptInd__ += 1;
				goto ResumeParsing;
			}

			if ((Apollo->OptArg = (Apollo->OptInd__ + 1 < Argc) ? Argv[Apollo->OptInd__ + 1] : "") == NULL__) {
				return APOLLO_EXIT_VIOLATION;
			}

			if ((Error = ApolloShortOption__(Apollo, OptList, ListLen)) == 0 && CurOpt[1] == '/') {
				Apollo->OptLen -= 1;
				goto ResumeParsing;
			}

			return Error;
}
