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
	//| Register supported program options -- LngOpt, ShtOpt, Ident, HasArg.                                |
	//+=====================================================================================================+
	//| * Either LngOpt or ShtOpt can be empty for options that do not have corresponding long option or    |
	//|   short option respectively, but both cannot be empty and neither can be NULL.                      |
	//| * HasArg can only be either of APOLLO_ARG_NOOPTARG, APOLLO_ARG_REQUIRED or APOLLO_ARG_OPTIONAL.     |
	//+=====================================================================================================+
	struct ApolloOpt OptList[] = {
		{
			.LngOpt = "--help",
			.ShtOpt = "-h",
			.Ident  = 'h',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--testing",
			.ShtOpt = "-t",
			.Ident  = 't',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--version",
			.ShtOpt = "-V",
			.Ident  = 'V',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
	};

	//+=====================================================================================================+
	//| Apollo must be zero initialized before calling ApolloParseOpt().                                    |
	//+=====================================================================================================+
	struct Apollo Apollo = { 0 };
	int Error = 0;

	//+=====================================================================================================+
	//| To ensure efficiency, Apollo.{ Option, OptArg, PosArg } contain pointers into Argv[], so Argv[]     |
	//| must not be modified after passing it to this function().                                           |
	//+=====================================================================================================+
	//| * ApolloParseOpt guarantees that neither Option nor OptArg will be NULL pointers, both will point   |
	//|   to readonly strings and that Option will always be at least 3 characters. i.e., '-', 'a', '\0'.   |
	//| * ApolloParseOpt also guarantees that for all APOLLO_ARG_REQUIRED, OptArg will never be an empty    |
	//|   string ("\0"), for all APOLLO_ARG_OPTIONAL, OptArg may be optionally empty, and that for all      |
	//|   APOLLO_ARG_NOOPTARG OptArg will always be empty.                                                  |
	//+=====================================================================================================+
	while ((Error = ApolloParseOpt(Argc, Argv, &Apollo, OptList, APOLLO_ARRLEN(OptList), 0)) == 0) {
		switch (Apollo.Ident) {
			case 'h':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
				break;

			case 't':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
				break;

			case 'V':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
				break;

			//+=====================================================================================+
			//| Unreachable, since all registered options have been handled above.                  |
			//+=====================================================================================+
			default:
				(void)fprintf(stderr, "%s: Fatal error: Unhandled Option '%s'\n", Program, Apollo.Option);
				return EXIT_FAILURE;
		}
	}

	switch (Error) {
		//+=============================================================================================+
		//| No error was detected.                                                                      |
		//+=============================================================================================+
		case APOLLO_EXIT_NOFAILURE:
			break;

		//+=============================================================================================+
		//| An unregistered long option was detected.                                                   |
		//+=============================================================================================+
		case APOLLO_EXIT_INVLNGOPT:
			(void)fprintf(stderr, "%s: Unrecognized option '%s'\n", Program, Apollo.Option);
			return 2;

		//+=============================================================================================+
		//| An unregistered short option was detected. This will print the UTF-8 replacement char, if   |
		//| the short option is not valid UTF-8.                                                        |
		//+=============================================================================================+
		case APOLLO_EXIT_INVSHTOPT:
			(void)fprintf(stderr, "%s: Invalid option -- '%s'\n", Program, &Apollo.Option[1]);
			return 2;

		//+=============================================================================================+
		//| An APOLLO_ARG_OPTIONAL or APOLLO_ARG_REQUIRED option was not provided an argument.          |
		//+=============================================================================================+
		case APOLLO_EXIT_MISOPTARG:
			(void)fprintf(stderr, "%s: An argument is required for '%s' but none was supplied\n", Program, Apollo.Option);
			return 2;

		//+=============================================================================================+
		//| An APOLLO_ARG_NOOPTARG option was provided an argument.                                     |
		//+=============================================================================================+
		case APOLLO_EXIT_INVOPTARG:
			(void)fprintf(stderr, "%s: '%s' does not accept any arguments but '%s' was supplied\n", Program, Apollo.Option, Apollo.OptArg);
			return 2;

		//+=============================================================================================+
		//| An API precondition was violated. Check your code.                                          |
		//+=============================================================================================+
		case APOLLO_EXIT_VIOLATION:
		default:
			(void)fprintf(stderr, "%s: Fatal error: API precondition violation\n", Program);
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

	struct ApolloOpt OptList[] = {
		{
			.LngOpt = "--help",
			.ShtOpt = "-h",
			.Ident  = 'h',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--preserve",
			.ShtOpt = "-p",
			.Ident  = 'p',
			.HasArg = APOLLO_ARG_REQUIRED,
		},
		{
			.LngOpt = "",
			.ShtOpt = "-R",
			.Ident  = 'r',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--recursive",
			.ShtOpt = "-r",
			.Ident  = 'r',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--suffix",
			.ShtOpt = "-S",
			.Ident  = 'S',
			.HasArg = APOLLO_ARG_OPTIONAL,
		},
		{
			.LngOpt = "--verbose",
			.ShtOpt = "-v",
			.Ident  = 'v',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--version",
			.ShtOpt = "-V",
			.Ident  = 'V',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
	};

	struct Apollo Apollo = { 0 };
	int Error = 0;

	while ((Error = ApolloParseOpt(Argc, Argv, &Apollo, OptList, APOLLO_ARRLEN(OptList), APOLLO_PARSE_SUBCOMMAND)) == 0) {
		switch (Apollo.Ident) {
			case 'h':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
				break;

			case 'p':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
				break;

			case 'r':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
				break;

			case 'S':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
				break;

			case 'v':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
				break;

			case 'V':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
				break;

			default:
				(void)fprintf(stderr, "%s: Fatal error: Unhandled Option '%s'\n", Program, Apollo.Option);
				return EXIT_FAILURE;
		}
	}

	switch (Error) {
		case APOLLO_EXIT_NOFAILURE:
			break;

		case APOLLO_EXIT_INVLNGOPT:
			(void)fprintf(stderr, "%s: Unrecognized option '%s'\n", Program, Apollo.Option);
			return 2;

		case APOLLO_EXIT_INVSHTOPT:
			(void)fprintf(stderr, "%s: Invalid option -- '%s'\n", Program, &Apollo.Option[1]);
			return 2;

		case APOLLO_EXIT_MISOPTARG:
			(void)fprintf(stderr, "%s: An argument is required for '%s' but none was supplied\n", Program, Apollo.Option);
			return 2;

		case APOLLO_EXIT_INVOPTARG:
			(void)fprintf(stderr, "%s: '%s' does not accept any arguments but '%s' was supplied\n", Program, Apollo.Option, Apollo.OptArg);
			return 2;

		case APOLLO_EXIT_VIOLATION:
		default:
			(void)fprintf(stderr, "%s: Fatal error: API precondition violation\n", Program);
			return 2;
	}

	if (Apollo.PosLen == 0) {
		(void)fprintf(stderr, "%s: Missing arguments\n", Program);
		return EXIT_FAILURE;
	}

	//+=====================================================================================================+
	//| In subcommand mode, the Apollo.PosArg contains the arguments remaining in Argv after the first      |
	//| detected non-option argument.                                                                       |
	//+=====================================================================================================+
	const char *Subcommand = Apollo.PosArg[0];

	if (strcmp(Subcommand, "Commit") != 0) {
		(void)fprintf(stderr, "%s: '%s' is not a built in program\n", Program, Subcommand);
		return EXIT_FAILURE;
	}

	return CommitMain((int)Apollo.PosLen, Apollo.PosArg);
}
