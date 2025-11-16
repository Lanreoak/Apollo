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

static int CommitMain(int Argc, char *Argv[]) {
	const char *Program = "commit";

	const struct ApolloOptList DecOpt[] = {
		{ "--help",      "-h", APOLLO_ARG_FALSE },
		{ "--something", "-s", APOLLO_ARG_FALSE },
		{ "--version",   "-V", APOLLO_ARG_FALSE },
	};

	struct ApolloParsedOpt Parsed = { 0 };

	while (Apollo(Argc, Argv, &Parsed, DecOpt, APOLLO_ARRAY_SIZE(DecOpt), 0) != -1) {
		if (ApolloOptCheck(&Parsed, "--help", "-h") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", Program, Parsed.Option, Parsed.OptArg);
		}
		else if (ApolloOptCheck(&Parsed, "--something", "-s") == 0) {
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

	if (Parsed.OptLen == 0 && Parsed.PosLen == 0) {
		(void)fprintf(stderr, "%s: missing command line arguments\n", Program);
		return EXIT_FAILURE;
	}

	for (size_t Index = 0; Index < Parsed.PosLen; Index += 1) {
		(void)fprintf(stdout, "%s: Argument %zu: %s\n", Program, Index, Parsed.PosArg[Index]);
	}

	return EXIT_SUCCESS;
}

int main(int Argc, char *Argv[]) {
	const char *Program = "apollo_testbin";

	const struct ApolloOptList DecOpt[] = {
		{ "",              "-e", APOLLO_ARG_OPTIONAL },
		{ "",              "-k", APOLLO_ARG_FALSE    },
		{ "",              "-y", APOLLO_ARG_TRUE     },

		{ "--color",       "-C", APOLLO_ARG_OPTIONAL },
		{ "--disable",     "-d", APOLLO_ARG_FALSE    },
		{ "--power-level", "-p", APOLLO_ARG_TRUE     },

		{ "--aruba",       "",   APOLLO_ARG_OPTIONAL },
		{ "--help",        "",   APOLLO_ARG_FALSE    },
		{ "--testing",     "",   APOLLO_ARG_TRUE     },
	};

	struct ApolloParsedOpt Parsed = { 0 };

	while (Apollo(Argc, Argv, &Parsed, DecOpt, APOLLO_ARRAY_SIZE(DecOpt), APOLLO_SUBCOMMAND_MODE) != -1) {
		if (ApolloOptCheck(&Parsed, "", "-e") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", Program, Parsed.Option, Parsed.OptArg);
		}
		else if (ApolloOptCheck(&Parsed, "", "-k") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", Program, Parsed.Option, Parsed.OptArg);
		}
		else if (ApolloOptCheck(&Parsed, "", "-y") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", Program, Parsed.Option, Parsed.OptArg);
		}
		else if (ApolloOptCheck(&Parsed, "--aruba", "") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", Program, Parsed.Option, Parsed.OptArg);
		}
		else if (ApolloOptCheck(&Parsed, "--color", "-C") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", Program, Parsed.Option, Parsed.OptArg);
		}
		else if (ApolloOptCheck(&Parsed, "--disable", "-d") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", Program, Parsed.Option, Parsed.OptArg);
		}
		else if (ApolloOptCheck(&Parsed, "--help", "") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", Program, Parsed.Option, Parsed.OptArg);
		}
		else if (ApolloOptCheck(&Parsed, "--power-level", "-p") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", Program, Parsed.Option, Parsed.OptArg);
		}
		else if (ApolloOptCheck(&Parsed, "--testing", "") == 0) {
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

	if (Parsed.PosLen == 0) {
		(void)fprintf(stderr, "%s: missing arguments\n", Program);
		return EXIT_FAILURE;
	}

	const char *SubCommand = Argv[Parsed.PosLen];

	if (strcmp(SubCommand, "commit") == 0) {
		return CommitMain(Argc - (int)Parsed.PosLen, Argv + Parsed.PosLen);
	}

	(void)fprintf(stderr, "%s: `%s' is not a built in program\n", Program, SubCommand);
	return EXIT_FAILURE;
}
