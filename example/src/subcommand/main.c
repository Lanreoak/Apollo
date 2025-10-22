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
	#if (APOLLO_VERSION_MAJOR != 1 || APOLLO_VERSION_MINOR != 0 || APOLLO_VERSION_PATCH != 0)
		#error "Only libapollo version 1.0.0 is currently supported"
	#endif
#endif

//+-------------------------------------------------------------------------------------------------------------+
//| Handles the `commit' subcommand.                                                                            |
//|                                                                                                             |
//| For multi-call binaries, the logic is the same, just add a check to call this function if argv[0] is        |
//| commit.                                                                                                     |
//+-------------------------------------------------------------------------------------------------------------+
static int commit_main(int argc, char *argv[]) {
	const char *program = "commit";

	const struct apollo_optlist options[] = {
		{ "--help",    "-h", APOLLO_ARG_FALSE },
		{ "--testing", "-t", APOLLO_ARG_FALSE },
		{ "--version", "-V", APOLLO_ARG_FALSE },
	};

	struct apollo_parsedopt parsed = { 0 };

	while (apollo(argc, argv, &parsed, options, APOLLO_ARRAY_SIZE(options), 0) != -1) {
		const char *option = parsed.option;
		const char *optarg = parsed.optarg;

		if (apollo_optcheck(option, "--help", "-h") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", program, option, optarg);
		}
		else if (apollo_optcheck(option, "--testing", "-t") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", program, option, optarg);
		}
		else if (apollo_optcheck(option, "--version", "-V") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", program, option, optarg);
		}
		else {
			(void)fprintf(stderr, "%s: fatal error: Unhandled option `%s'\n", program, option);
			return EXIT_FAILURE;
		}
	}

	if (parsed.parse_status != APOLLO_PARSE_COMPLETE) {
		(void)fprintf(stderr, "%s: failed to parse option `%s': %s\n", program, parsed.option, apollo_strerror(&parsed));
		return APOLLO_ERROR_CODE;
	}

	if (parsed.optlen == 0) {
		(void)fprintf(stderr, "%s: missing options\n", program);
		return EXIT_FAILURE;
	}

	if (parsed.poslen == 0) {
		(void)fprintf(stderr, "%s: missing arguments\n", program);
		return EXIT_FAILURE;
	}

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo() guarantees that for index values < parsed.poslen, parsed.posarg[index] will not be a       |
	//| NULL pointer and will point to readonly strings.                                                    |
	//+-----------------------------------------------------------------------------------------------------+
	for (size_t index = 0; index < parsed.poslen; index += 1) {
		(void)fprintf(stdout, "%s: Argument %zu: %s\n", program, index, parsed.posarg[index]);
	}

	return EXIT_SUCCESS;
}

int main(int argc, char *argv[]) {
	//+-----------------------------------------------------------------------------------------------------+
	//| (Optionally) declare the name of this program.                                                      |
	//+-----------------------------------------------------------------------------------------------------+
	const char *program = "example";

	//+-----------------------------------------------------------------------------------------------------+
	//| Declare supported program options -- longopt, shortopt, hasarg.                                     |
	//|                                                                                                     |
	//| Either longopt or shortopt can be empty for options that do not have corresponding long option      |
	//| or short option respectively, but both cannot be empty and neither can be NULL.                     |
	//|                                                                                                     |
	//| hasarg can only be either of APOLLO_ARG_FALSE, APOLLO_ARG_TRUE or APOLLO_ARG_OPTIONAL.              |
	//+-----------------------------------------------------------------------------------------------------+
	//| EXAMPLE:                                                                                            |
	//| { "",       "-h", APOLLO_ARG_FALSE }, -- Valid.                                                     |
	//| { "--help", "",   APOLLO_ARG_FALSE }, -- Valid.                                                     |
	//| { "",       "",   APOLLO_ARG_FALSE }, -- Invalid.                                                   |
	//| { "--help", NULL, APOLLO_ARG_FALSE }, -- Invalid.                                                   |
	//+-----------------------------------------------------------------------------------------------------+
	const struct apollo_optlist options[] = {
		{ "--help",      "-h", APOLLO_ARG_FALSE    },
		{ "--preserve",  "-p", APOLLO_ARG_TRUE     },
		{ "--recursive", "-R", APOLLO_ARG_FALSE    },
		{ "--recursive", "-r", APOLLO_ARG_FALSE    },
		{ "--suffix",    "-S", APOLLO_ARG_OPTIONAL },
		{ "--verbose",   "-v", APOLLO_ARG_FALSE    },
		{ "--version",   "-V", APOLLO_ARG_FALSE    },
	};

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_parsedopt must be zero initialized before calling apollo().                                  |
	//+-----------------------------------------------------------------------------------------------------+
	struct apollo_parsedopt parsed = { 0 };

	//+-----------------------------------------------------------------------------------------------------+
	//| To ensure efficiency, parsed.(option, optarg, posarg) contain pointers into argv[], so argv[]       |
	//| must not be modified after passing it to apollo().                                                  |
	//+-----------------------------------------------------------------------------------------------------+
	while (apollo(argc, argv, &parsed, options, APOLLO_ARRAY_SIZE(options), APOLLO_PRESERVE_ARGV) != -1) {
		//+---------------------------------------------------------------------------------------------+
		//| apollo() guarantees that neither option nor optarg will be a NULL pointer, both will        |
		//| point to readonly strings and that option will always be atleast 3 characters i.e -a\0.     |
		//|                                                                                             |
		//| apollo() also guarantees that for all APOLLO_ARG_TRUE, optarg will never be an empty        |
		//| string, for all APOLLO_ARG_OPTIONAL, optarg may be optionally empty, and for all            |
		//| APOLLO_ARG_FALSE optarg will always be empty.                                               |
		//+---------------------------------------------------------------------------------------------+
		const char *option = parsed.option;
		const char *optarg = parsed.optarg;

		//+---------------------------------------------------------------------------------------------+
		//| For matching options without shortopt:                                                      |
		//| apollo_optcheck(option, "--cpu-governor", "") == 0                                          |
		//+---------------------------------------------------------------------------------------------+
		//| For matching options without longopt:                                                       |
		//| apollo_optcheck(option, "", "-c") == 0                                                      |
		//+---------------------------------------------------------------------------------------------+

		if (apollo_optcheck(option, "--help", "-h") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", program, option, optarg);
		}
		else if (apollo_optcheck(option, "--preserve", "-p") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", program, option, optarg);
		}
		else if (apollo_optcheck(option, "--recursive", "-r") == 0 || apollo_optcheck(option, "", "-R") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", program, option, optarg);
		}
		else if (apollo_optcheck(option, "--suffix", "-S") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", program, option, optarg);
		}
		else if (apollo_optcheck(option, "--verbose", "-v") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", program, option, optarg);
		}
		else if (apollo_optcheck(option, "--version", "-V") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", program, option, optarg);
		}
		else {
			//+-------------------------------------------------------------------------------------+
			//| Unreachable, since all declared options have been handled above.                    |
			//+-------------------------------------------------------------------------------------+
			(void)fprintf(stderr, "%s: fatal error: Unhandled option `%s'\n", program, option);
			return EXIT_FAILURE;
		}
	}

	//+-----------------------------------------------------------------------------------------------------+
	//| Apollo does not differentiate between an option end detection and an error detection, so it has     |
	//| to be checked.                                                                                      |
	//+-----------------------------------------------------------------------------------------------------+
	//| NOTE:                                                                                               |
	//| apollo_strerror() should only be called if parsed.parse_status != APOLLO_PARSE_COMPLETE.            |
	//+-----------------------------------------------------------------------------------------------------+
	if (parsed.parse_status != APOLLO_PARSE_COMPLETE) {
		(void)fprintf(stderr, "%s: failed to parse option `%s': %s\n", program, parsed.option, apollo_strerror(&parsed));
		return APOLLO_ERROR_CODE;
	}

	//+-----------------------------------------------------------------------------------------------------+
	//| No options were provided to the program.                                                            |
	//+-----------------------------------------------------------------------------------------------------+
	if (parsed.optlen == 0) {
		(void)fprintf(stderr, "%s: missing options\n", program);
		return EXIT_FAILURE;
	}

	//+-----------------------------------------------------------------------------------------------------+
	//| No arguments were provided to the program.                                                          |
	//+-----------------------------------------------------------------------------------------------------+
	if (parsed.poslen == 0) {
		(void)fprintf(stderr, "%s: missing arguments\n", program);
		return EXIT_FAILURE;
	}

	//+-----------------------------------------------------------------------------------------------------+
	//| Handles `commit' subcommand.                                                                        |
	//+-----------------------------------------------------------------------------------------------------+
	if (strcmp(argv[parsed.poslen], "commit") == 0) {
		return commit_main(argc - (int)parsed.poslen, argv + parsed.poslen);
	}

	(void)fprintf(stderr, "%s: `%s' is not a built in program\n", program, argv[parsed.poslen]);
	return EXIT_FAILURE;
}
