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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//+=============================================================================================================+
//| (Optionally) include this to guard against version mismatches.                                              |
//+=============================================================================================================+
#if defined(APOLLO_VERSION)
	#if (APOLLO_VERSION_MAJOR != 3 || APOLLO_VERSION_MINOR != 1 || APOLLO_VERSION_PATCH != 0)
		#error "Only libApollo version 3.1.0 is currently supported"
	#endif
#endif

//+=============================================================================================================+
//| Handles the 'Commit' subcommand.                                                                            |
//+=============================================================================================================+
//| For multi-call binaries, the logic is the same, just add a check to call this function if Argv[0] is        |
//| Commit.                                                                                                     |
//+=============================================================================================================+
static int CommitMain(int Argc, char *Argv[]) {
	//+=====================================================================================================+
	//| (Optionally) declare the name of this subcommand.                                                   |
	//+=====================================================================================================+
	const char *Program = "Commit";

	//+=====================================================================================================+
	//| Register supported program options -- LongOpt, ShortOpt, HasArg.                                    |
	//|                                                                                                     |
	//| Either LongOpt or ShortOpt can be empty for options that do not have corresponding long option      |
	//| or short option respectively, but both cannot be empty and neither can be NULL.                     |
	//|                                                                                                     |
	//| HasArg can only be either of APOLLO_ARG_NULLARGS, APOLLO_ARG_REQUIRED or APOLLO_ARG_OPTIONAL.       |
	//+=====================================================================================================+
	//| EXAMPLE                                                                                             |
	//+=====================================================================================================+
	//| { "",       "-h", APOLLO_ARG_NULLARGS }, -- Valid.                                                  |
	//| { "--help", "",   APOLLO_ARG_NULLARGS }, -- Valid.                                                  |
	//| { "--help", "-h", APOLLO_ARG_NULLARGS }, -- Valid.                                                  |
	//| { "",       "",   APOLLO_ARG_NULLARGS }, -- Invalid.                                                |
	//| { "--help", NULL, APOLLO_ARG_NULLARGS }, -- Invalid.                                                |
	//+=====================================================================================================+
	struct ApolloOptList OptList[] = {
		{
			.LongOpt = "--help",
			.ShortOpt = "-h",
			.HasArg = APOLLO_ARG_NULLARGS
		},
		{
			.LongOpt = "--testing",
			.ShortOpt = "-t",
			.HasArg = APOLLO_ARG_NULLARGS
		},
		{
			.LongOpt = "--version",
			.ShortOpt = "-V",
			.HasArg = APOLLO_ARG_NULLARGS
		},
	};

	//+=====================================================================================================+
	//| Apollo must be zero initialized before calling ApolloParseOpt().                                    |
	//+=====================================================================================================+
	struct Apollo Apollo = { 0 };

	//+=====================================================================================================+
	//| To ensure efficiency, Apollo.(Option, OptArg, PosArg) contain pointers into Argv[], so Argv[]       |
	//| must not be modified after passing it to this function().                                           |
	//+=====================================================================================================+
	//| This function guarantees that neither Option nor OptArg will be NULL pointers, both will point to   |
	//| readonly strings and that Option will always be at least 3 characters. i.e., '-', 'a', '\0'.        |
	//|                                                                                                     |
	//| This function also guarantees that for all APOLLO_ARG_REQUIRED, OptArg will never be an empty       |
	//| string ("\0"), for all APOLLO_ARG_OPTIONAL, OptArg may be optionally empty, and that for all        |
	//| APOLLO_ARG_NULLARGS OptArg will always be empty.                                                    |
	//+=====================================================================================================+
	while (ApolloParseOpt(Argc, Argv, &Apollo, OptList, APOLLO_ARRLEN(OptList), 0) == 0) {
		if (ApolloOptCheck(&Apollo, "--help", "-h") == 0) {
			(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
		}
		else if (ApolloOptCheck(&Apollo, "--testing", "-t") == 0) {
			(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
		}
		else if (ApolloOptCheck(&Apollo, "--version", "-V") == 0) {
			(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
		}
		else {
			//+=====================================================================================+
			//| Unreachable, since all registered options have been handled above.                  |
			//+=====================================================================================+
			(void)fprintf(stderr, "%s: Fatal error: Unhandled Option '%s'\n", Program, Apollo.Option);
			return EXIT_FAILURE;
		}
	}

	//+=====================================================================================================+
	//| Apollo.ParserStatus contains information about the parser and must be checked.                      |
	//+=====================================================================================================+
	if (Apollo.ParserStatus != APOLLO_EXIT_NO_FAILURE) {
		switch (Apollo.ParserStatus) {
			//+=====================================================================================+
			//| An unregistered long option was detected.                                           |
			//+=====================================================================================+
			case APOLLO_EXIT_INVALID_LNGOPT:
				(void)fprintf(stderr, "%s: Unrecognized option '%s'\n", Program, Apollo.Option);
				break;
			//+=====================================================================================+
			//| An unregistered short option was detected. This will print the UTF-8 replacement    |
			//| char if the short option is not valid UTF-8.                                        |
			//+=====================================================================================+
			case APOLLO_EXIT_INVALID_SHTOPT:
				(void)fprintf(stderr, "%s: Invalid option -- '%s'\n", Program, &Apollo.Option[1]);
				break;
			//+=====================================================================================+
			//| An APOLLO_ARG_OPTIONAL or APOLLO_ARG_REQUIRED option was not provided an            |
			//| argument.                                                                           |
			//+=====================================================================================+
			case APOLLO_EXIT_MISSING_OPTARG:
				(void)fprintf(stderr, "%s: An argument is required for '%s' but none was supplied\n", Program, Apollo.Option);
				break;
			//+=====================================================================================+
			//| An APOLLO_ARG_NULLARGS option was provided an argument.                             |
			//+=====================================================================================+
			case APOLLO_EXIT_INVALID_OPTARG:
				(void)fprintf(stderr, "%s: '%s' does not accept any arguments but '%s' was supplied\n", Program, Apollo.Option, Apollo.OptArg);
				break;
			//+=====================================================================================+
			//| An API precondition was violated. Check your code.                                  |
			//+=====================================================================================+
			default:
				(void)fprintf(stderr, "%s: Fatal error: API precondition violation\n", Program);
				break;
		}

		return 2;
	}

	//+=====================================================================================================+
	//| No options were provided to the program.                                                            |
	//+=====================================================================================================+
	if (Apollo.OptLen == 0) {
		(void)fprintf(stderr, "%s: Missing options\n", Program);
		return EXIT_FAILURE;
	}

	//+=====================================================================================================+
	//| No arguments were provided to the program.                                                          |
	//+=====================================================================================================+
	if (Apollo.PosLen == 0) {
		(void)fprintf(stderr, "%s: Missing arguments\n", Program);
		return EXIT_FAILURE;
	}

	//+=====================================================================================================+
	//| ApolloParseOpt guarantees that for Index values < Apollo.PosLen, Apollo.PosArg[Index] will not      |
	//| be a NULL pointer.                                                                                  |
	//+=====================================================================================================+
	for (size_t Index = 0; Index < Apollo.PosLen; Index += 1) {
		(void)fprintf(stdout, "%s: Argument %zu: %s\n", Program, Index, Apollo.PosArg[Index]);
	}

	return EXIT_SUCCESS;
}

int main(int Argc, char *Argv[]) {
	const char *Program = "Example";

	struct ApolloOptList OptList[] = {
		{
			.LongOpt = "--help",
			.ShortOpt = "-h",
			.HasArg = APOLLO_ARG_NULLARGS
		},
		{
			.LongOpt = "--preserve",
			.ShortOpt = "-p",
			.HasArg = APOLLO_ARG_REQUIRED
		},
		{
			.LongOpt = "",
			.ShortOpt = "-R",
			.HasArg = APOLLO_ARG_NULLARGS
		},
		{
			.LongOpt = "--recursive",
			.ShortOpt = "-r",
			.HasArg = APOLLO_ARG_NULLARGS
		},
		{
			.LongOpt = "--suffix",
			.ShortOpt = "-S",
			.HasArg = APOLLO_ARG_OPTIONAL
		},
		{
			.LongOpt = "--verbose",
			.ShortOpt = "-v",
			.HasArg = APOLLO_ARG_NULLARGS
		},
		{
			.LongOpt = "--version",
			.ShortOpt = "-V",
			.HasArg = APOLLO_ARG_NULLARGS
		},
	};

	struct Apollo Apollo = { 0 };

	while (ApolloParseOpt(Argc, Argv, &Apollo, OptList, APOLLO_ARRLEN(OptList), APOLLO_MODE_SUBCOMMAND) == 0) {
		if (ApolloOptCheck(&Apollo, "--help", "-h") == 0) {
			(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
		}
		else if (ApolloOptCheck(&Apollo, "--preserve", "-p") == 0) {
			(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
		}
		else if (ApolloOptCheck(&Apollo, "--recursive", "-r") == 0 || ApolloOptCheck(&Apollo, "", "-R") == 0) {
			(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
		}
		else if (ApolloOptCheck(&Apollo, "--suffix", "-S") == 0) {
			(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
		}
		else if (ApolloOptCheck(&Apollo, "--verbose", "-v") == 0) {
			(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
		}
		else if (ApolloOptCheck(&Apollo, "--version", "-V") == 0) {
			(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
		}
		else {
			(void)fprintf(stderr, "%s: Fatal error: Unhandled Option '%s'\n", Program, Apollo.Option);
			return EXIT_FAILURE;
		}
	}

	if (Apollo.ParserStatus != APOLLO_EXIT_NO_FAILURE) {
		switch (Apollo.ParserStatus) {
			case APOLLO_EXIT_INVALID_LNGOPT:
				(void)fprintf(stderr, "%s: Unrecognized option '%s'\n", Program, Apollo.Option);
				break;

			case APOLLO_EXIT_INVALID_SHTOPT:
				(void)fprintf(stderr, "%s: Invalid option -- '%s'\n", Program, &Apollo.Option[1]);
				break;

			case APOLLO_EXIT_MISSING_OPTARG:
				(void)fprintf(stderr, "%s: An argument is required for '%s' but none was supplied\n", Program, Apollo.Option);
				break;

			case APOLLO_EXIT_INVALID_OPTARG:
				(void)fprintf(stderr, "%s: '%s' does not accept any arguments but '%s' was supplied\n", Program, Apollo.Option, Apollo.OptArg);
				break;

			default:
				(void)fprintf(stderr, "%s: Fatal error: API precondition violation\n", Program);
				break;
		}

		return 2;
	}

	if (Apollo.OptLen == 0) {
		(void)fprintf(stderr, "%s: Missing options\n", Program);
		return EXIT_FAILURE;
	}

	if (Apollo.PosLen == 0) {
		(void)fprintf(stderr, "%s: Missing arguments\n", Program);
		return EXIT_FAILURE;
	}

	//+=====================================================================================================+
	//| In subcommand mode, the Apollo.PosLen field contains the index of the first detected non-option.    |
	//+=====================================================================================================+
	const char *Subcommand = Argv[Apollo.PosLen];

	if (strcmp(Subcommand, "Commit") != 0) {
		(void)fprintf(stderr, "%s: '%s' is not a built in program\n", Program, Subcommand);
		return EXIT_FAILURE;
	}

	return CommitMain(Argc - (int)Apollo.PosLen, Argv + Apollo.PosLen);
}
