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
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int CommitMain(int Argc, char *Argv[]) {
	const char *Program = "Commit";

	struct ApolloOpt OptList[] = {
		{
			.LngOpt = "--help",
			.ShtOpt = "-h",
			.Ident  = 'h',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--something",
			.ShtOpt = "-s",
			.Ident  = 's',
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

	while ((Error = ApolloParseOpt(Argc, Argv, &Apollo, OptList, APOLLO_ARRLEN(OptList), 0)) == 0) {
		switch (Apollo.Ident) {
			case 'h':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
				break;

			case 's':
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

	if (Apollo.OptLen == 0 && Apollo.PosLen == 0) {
		(void)fprintf(stderr, "%s: Missing command line arguments\n", Program);
		return EXIT_FAILURE;
	}

	for (size_t Index = 0; Index < Apollo.PosLen; Index += 1) {
		(void)fprintf(stdout, "%s: Argument [%zu]: '%s'\n", Program, Index, Apollo.PosArg[Index]);
	}

	return EXIT_SUCCESS;
}

int main(int Argc, char *Argv[]) {
	const char *Program = "TestSubcommand";

	struct ApolloOpt OptList[] = {
		{
			.LngOpt = "",
			.ShtOpt = "-e",
			.Ident  = 'e',
			.HasArg = APOLLO_ARG_OPTIONAL,
		},
		{
			.LngOpt = "",
			.ShtOpt = "-k",
			.Ident  = 'k',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "",
			.ShtOpt = "-y",
			.Ident  = 'y',
			.HasArg = APOLLO_ARG_REQUIRED,
		},
		{
			.LngOpt = "--color",
			.ShtOpt = "-C",
			.Ident  = 'C',
			.HasArg = APOLLO_ARG_OPTIONAL,
		},
		{
			.LngOpt = "--disable",
			.ShtOpt = "-d",
			.Ident  = 'd',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--power-level",
			.ShtOpt = "-p",
			.Ident  = 'p',
			.HasArg = APOLLO_ARG_REQUIRED,
		},
		{
			.LngOpt = "--aruba",
			.ShtOpt = "",
			.Ident  = 'a',
			.HasArg = APOLLO_ARG_OPTIONAL,
		},
		{
			.LngOpt = "--help",
			.ShtOpt = "",
			.Ident  = 'h',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--testing",
			.ShtOpt = "",
			.Ident  = 't',
			.HasArg = APOLLO_ARG_REQUIRED,
		},
		{
			.LngOpt = "++never-matched",
			.ShtOpt = "+n",
			.Ident  = 'n',
			.HasArg = APOLLO_ARG_OPTIONAL,
		},
	};

	struct Apollo Apollo = { 0 };
	int Error = 0;

	while ((Error = ApolloParseOpt(Argc, Argv, &Apollo, OptList, APOLLO_ARRLEN(OptList), APOLLO_PARSE_SUBCOMMAND)) == 0) {
		switch (Apollo.Ident) {
			case 'e':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
				break;

			case 'k':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
				break;

			case 'y':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
				break;

			case 'C':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
				break;

			case 'd':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
				break;

			case 'p':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
				break;

			case 'a':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
				break;

			case 'h':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
				break;

			case 'n':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, Apollo.Option, Apollo.OptArg);
				break;

			case 't':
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

	const char *Subcommand = Apollo.PosArg[0];

	if (strcmp(Subcommand, "Commit") != 0) {
		(void)fprintf(stderr, "%s: '%s' is not a built in program\n", Program, Subcommand);
		return EXIT_FAILURE;
	}

	return CommitMain((int)Apollo.PosLen, Apollo.PosArg);
}
