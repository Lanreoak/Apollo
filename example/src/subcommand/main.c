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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "apollo.h"

//+-------------------------------------------------------------------------------------------------------------+
//| (Optionally) include this to guard against apollo() version mismatches.                                     |
//+-------------------------------------------------------------------------------------------------------------+
#ifdef APOLLO_VERSION
	#if (APOLLO_VERSION_MAJOR != 2 || APOLLO_VERSION_MINOR != 0 || APOLLO_VERSION_PATCH != 0)
		#error "Only libapollo version 2.0.0 is currently supported"
	#endif
#endif

//+-------------------------------------------------------------------------------------------------------------+
//| Handles the `commit' subcommand.                                                                            |
//|                                                                                                             |
//| For multi-call binaries, the logic is the same, just add a check to call this function if Argv[0] is        |
//| commit.                                                                                                     |
//+-------------------------------------------------------------------------------------------------------------+
static int CommitMain(int Argc, char *Argv[]) {
	//+-----------------------------------------------------------------------------------------------------+
	//| (Optionally) declare the name of this subcommand.                                                   |
	//+-----------------------------------------------------------------------------------------------------+
	const char *Program = "commit";

	//+-----------------------------------------------------------------------------------------------------+
	//| Declare supported program options -- LongOpt, ShortOpt, HasArg.                                     |
	//|                                                                                                     |
	//| Either LongOpt or ShortOpt can be empty for options that do not have corresponding long option      |
	//| or short option respectively, but both cannot be empty and neither can be NULL.                     |
	//|                                                                                                     |
	//| HasArg can only be either of APOLLO_ARG_FALSE, APOLLO_ARG_TRUE or APOLLO_ARG_OPTIONAL.              |
	//+---------+-------------------------------------------------------------------------------------------+
	//| EXAMPLE |                                                                                           |
	//+---------+-------------------------------------------------------------------------------------------+
	//| { "",       "-h", APOLLO_ARG_FALSE }, -- Valid.                                                     |
	//| { "--help", "",   APOLLO_ARG_FALSE }, -- Valid.                                                     |
	//| { "--help", "-h", APOLLO_ARG_FALSE }, -- Valid.                                                     |
	//| { "",       "",   APOLLO_ARG_FALSE }, -- Invalid.                                                   |
	//| { "--help", NULL, APOLLO_ARG_FALSE }, -- Invalid.                                                   |
	//+-----------------------------------------------------------------------------------------------------+
	const struct ApolloOptList DecOpt[] = {
		{ "--help",    "-h", APOLLO_ARG_FALSE },
		{ "--testing", "-t", APOLLO_ARG_FALSE },
		{ "--version", "-V", APOLLO_ARG_FALSE },
	};

	//+-----------------------------------------------------------------------------------------------------+
	//| ApolloParsedOpt must be zero initialized before calling Apollo().                                   |
	//+-----------------------------------------------------------------------------------------------------+
	struct ApolloParsedOpt Parsed = { 0 };

	//+-----------------------------------------------------------------------------------------------------+
	//| To ensure efficiency, Parsed.(Option, OptArg, PosArg) contain pointers into Argv[], so Argv[]       |
	//| must not be modified after passing it to Apollo().                                                  |
	//+-----------------------------------------------------------------------------------------------------+
	//| Apollo() guarantees that neither Option nor OptArg will be a NULL pointer, both will point to       |
	//| readonly strings and that Option will always be atleast 3 characters i.e -a\0.                      |
	//|                                                                                                     |
	//| Apollo() also guarantees that for all APOLLO_ARG_TRUE, OptArg will never be an empty string, for    |
	//| all APOLLO_ARG_OPTIONAL, OptArg may be optionally empty, and for all APOLLO_ARG_FALSE OptArg will   |
	//| always be empty.                                                                                    |
	//+-----------------------------------------------------------------------------------------------------+
	//| For matching options without ShortOpt:                                                              |
	//| ApolloOptCheck(&Parsed, "--cpu-governor", "") == 0                                                  |
	//+-----------------------------------------------------------------------------------------------------+
	//| For matching options without LongOpt:                                                               |
	//| ApolloOptCheck(&Parsed, "", "-c") == 0                                                              |
	//+-----------------------------------------------------------------------------------------------------+
	while (Apollo(Argc, Argv, &Parsed, DecOpt, APOLLO_ARRAY_SIZE(DecOpt), 0) != -1) {
		if (ApolloOptCheck(&Parsed, "--help", "-h") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", Program, Parsed.Option, Parsed.OptArg);
		}
		else if (ApolloOptCheck(&Parsed, "--testing", "-t") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", Program, Parsed.Option, Parsed.OptArg);
		}
		else if (ApolloOptCheck(&Parsed, "--version", "-V") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", Program, Parsed.Option, Parsed.OptArg);
		}
		else {
			//+-------------------------------------------------------------------------------------+
			//| Unreachable, since all declared options have been handled above.                    |
			//+-------------------------------------------------------------------------------------+
			(void)fprintf(stderr, "%s: fatal error: Unhandled Option `%s'\n", Program, Parsed.Option);
			return EXIT_FAILURE;
		}
	}

	//+-----------------------------------------------------------------------------------------------------+
	//| Apollo does not differentiate between an option end detection and an error detection, so it has     |
	//| to be checked.                                                                                      |
	//|                                                                                                     |
	//| Apollo also provides the machinery for supplying custom error messages. Uncomment and modify the    |
	//| code provided below as needed.                                                                      |
	//+------+----------------------------------------------------------------------------------------------+
	//| NOTE |                                                                                              |
	//+------+----------------------------------------------------------------------------------------------+
	//| > ApolloStrError() should only be called if Parsed.ParserStatus != APOLLO_PARSE_COMPLETE.           |
	//+-----------------------------------------------------------------------------------------------------+
	if (Parsed.ParserStatus != APOLLO_PARSE_COMPLETE) {
		(void)fprintf(stderr, "%s: failed to parse option `%s': %s\n", Program, Parsed.Option, ApolloStrError(&Parsed));

		/*
		switch (Parsed.ParserStatus) {
			//+-------------------------------------------------------------------------------------+
			//| An unrecognized long option was detected.                                           |
			//+-------------------------------------------------------------------------------------+
			case APOLLO_UNRECOGNIZED_OPTION: {
				(void)fprintf(stderr, "%s: unrecognized option `%s'\n", Program, Parsed.Option);
				break;
			};

			//+-------------------------------------------------------------------------------------+
			//| An unrecognized short option was detected.                                          |
			//+-------------------------------------------------------------------------------------+
			case APOLLO_INVALID_OPTION: {
				(void)fprintf(stderr, "%s: invalid option -- `%s'\n", Program, Parsed.Option + 1);
				break;
			};

			//+-------------------------------------------------------------------------------------+
			//| An APOLLO_ARG_OPTIONAL or APOLLO_ARG_TRUE option was not provided an argument.      |
			//+-------------------------------------------------------------------------------------+
			case APOLLO_MISSING_ARGUMENT: {
				(void)fprintf(stderr, "%s: an argument is required for `%s' but none was supplied\n", Program, Parsed.Option);
				break;
			};

			//+-------------------------------------------------------------------------------------+
			//| An APOLLO_ARG_FALSE option was provided an argument. The Parsed.OptArg field will   |
			//| contain the unexpected argument.                                                    |
			//+-------------------------------------------------------------------------------------+
			case APOLLO_UNEXPECTED_ARGUMENT: {
				(void)fprintf(stderr, "%s: `%s' does not accept any arguments but '%s' was supplied\n", Program, Parsed.Option, Parsed.OptArg);
				break;
			};

			//+-------------------------------------------------------------------------------------+
			//| Unreachable, since all parser states have been handled above.                       |
			//+-------------------------------------------------------------------------------------+
			default: {
				break;
			};
		};
		*/

		return APOLLO_ERROR_CODE;
	}

	//+-----------------------------------------------------------------------------------------------------+
	//| No options were provided to the program.                                                            |
	//+-----------------------------------------------------------------------------------------------------+
	if (Parsed.OptLen == 0) {
		(void)fprintf(stderr, "%s: missing options\n", Program);
		return EXIT_FAILURE;
	}

	//+-----------------------------------------------------------------------------------------------------+
	//| No arguments were provided to the program.                                                          |
	//+-----------------------------------------------------------------------------------------------------+
	if (Parsed.PosLen == 0) {
		(void)fprintf(stderr, "%s: missing arguments\n", Program);
		return EXIT_FAILURE;
	}

	//+-----------------------------------------------------------------------------------------------------+
	//| Apollo() guarantees that for Index values < Parsed.PosLen, Parsed.PosArg[Index] will not be a       |
	//| NULL pointer and will point to readonly strings.                                                    |
	//+-----------------------------------------------------------------------------------------------------+
	for (size_t Index = 0; Index < Parsed.PosLen; Index += 1) {
		(void)fprintf(stdout, "%s: Argument %zu: %s\n", Program, Index, Parsed.PosArg[Index]);
	}

	return EXIT_SUCCESS;
}

int main(int Argc, char *Argv[]) {
	const char *Program = "example";

	const struct ApolloOptList DecOpt[] = {
		{ "--help",      "-h", APOLLO_ARG_FALSE    },
		{ "--preserve",  "-p", APOLLO_ARG_TRUE     },
		{ "--recursive", "-R", APOLLO_ARG_FALSE    },
		{ "--recursive", "-r", APOLLO_ARG_FALSE    },
		{ "--suffix",    "-S", APOLLO_ARG_OPTIONAL },
		{ "--verbose",   "-v", APOLLO_ARG_FALSE    },
		{ "--version",   "-V", APOLLO_ARG_FALSE    },
	};

	struct ApolloParsedOpt Parsed = { 0 };

	while (Apollo(Argc, Argv, &Parsed, DecOpt, APOLLO_ARRAY_SIZE(DecOpt), APOLLO_SUBCOMMAND_MODE) != -1) {
		if (ApolloOptCheck(&Parsed, "--help", "-h") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", Program, Parsed.Option, Parsed.OptArg);
		}
		else if (ApolloOptCheck(&Parsed, "--preserve", "-p") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", Program, Parsed.Option, Parsed.OptArg);
		}
		else if (ApolloOptCheck(&Parsed, "--recursive", "-r") == 0 || ApolloOptCheck(&Parsed, "", "-R") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", Program, Parsed.Option, Parsed.OptArg);
		}
		else if (ApolloOptCheck(&Parsed, "--suffix", "-S") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", Program, Parsed.Option, Parsed.OptArg);
		}
		else if (ApolloOptCheck(&Parsed, "--verbose", "-v") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", Program, Parsed.Option, Parsed.OptArg);
		}
		else if (ApolloOptCheck(&Parsed, "--version", "-V") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", Program, Parsed.Option, Parsed.OptArg);
		}
		else {
			(void)fprintf(stderr, "%s: fatal error: Unhandled Option `%s'\n", Program, Parsed.Option);
			return EXIT_FAILURE;
		}
	}

	if (Parsed.ParserStatus != APOLLO_PARSE_COMPLETE) {
		(void)fprintf(stderr, "%s: failed to parse option `%s': %s\n", Program, Parsed.Option, ApolloStrError(&Parsed));
		return APOLLO_ERROR_CODE;
	}

	if (Parsed.OptLen == 0) {
		(void)fprintf(stderr, "%s: missing options\n", Program);
		return EXIT_FAILURE;
	}

	if (Parsed.PosLen == 0) {
		(void)fprintf(stderr, "%s: missing arguments\n", Program);
		return EXIT_FAILURE;
	}

	//+-----------------------------------------------------------------------------------------------------+
	//| In sub command mode, the Parsed.PosLen field contains the index of the first detected non-option /  |
	//| freestanding argument.                                                                              |
	//+-----------------------------------------------------------------------------------------------------+
	const char *SubCommand = Argv[Parsed.PosLen];

	//+-----------------------------------------------------------------------------------------------------+
	//| Handles the `commit' sub command.                                                                   |
	//+-----------------------------------------------------------------------------------------------------+
	if (strcmp(SubCommand, "commit") == 0) {
		return CommitMain(Argc - (int)Parsed.PosLen, Argv + Parsed.PosLen);
	}

	(void)fprintf(stderr, "%s: `%s' is not a built in program\n", Program, SubCommand);
	return EXIT_FAILURE;
}
