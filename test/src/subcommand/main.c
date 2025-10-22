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

static int commit_main(int argc, char *argv[]) {
	const char *program = "commit";

	const struct apollo_optlist options[] = {
		{ "--help",      "-h", APOLLO_ARG_FALSE },
		{ "--something", "-s", APOLLO_ARG_FALSE },
		{ "--version",   "-V", APOLLO_ARG_FALSE },
	};

	struct apollo_parsedopt parsed = { 0 };

	while (apollo(argc, argv, &parsed, options, APOLLO_ARRAY_SIZE(options), 0) != -1) {
		const char *option = parsed.option;
		const char *optarg = parsed.optarg;

		if (apollo_optcheck(option, "--help", "-h") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", program, option, optarg);
		}
		else if (apollo_optcheck(option, "--something", "-s") == 0) {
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

	for (size_t index = 0; index < parsed.poslen; index += 1) {
		(void)fprintf(stdout, "%s: Argument %zu: %s\n", program, index, parsed.posarg[index]);
	}

	return EXIT_SUCCESS;
}

int main(int argc, char *argv[]) {
	const char *program = "apollo_testbin";

	const struct apollo_optlist options[] = {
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

	struct apollo_parsedopt parsed = { 0 };

	while (apollo(argc, argv, &parsed, options, APOLLO_ARRAY_SIZE(options), APOLLO_PRESERVE_ARGV) != -1) {
		const char *option = parsed.option;
		const char *optarg = parsed.optarg;

		if (apollo_optcheck(option, "", "-e") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", program, option, optarg);
		}
		else if (apollo_optcheck(option, "", "-k") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", program, option, optarg);
		}
		else if (apollo_optcheck(option, "", "-y") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", program, option, optarg);
		}
		else if (apollo_optcheck(option, "--aruba", "") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", program, option, optarg);
		}
		else if (apollo_optcheck(option, "--color", "-C") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", program, option, optarg);
		}
		else if (apollo_optcheck(option, "--disable", "-d") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", program, option, optarg);
		}
		else if (apollo_optcheck(option, "--help", "") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", program, option, optarg);
		}
		else if (apollo_optcheck(option, "--power-level", "-p") == 0) {
			(void)fprintf(stdout, "%s: Option: `%s' Argument: '%s'\n", program, option, optarg);
		}
		else if (apollo_optcheck(option, "--testing", "") == 0) {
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

	if (parsed.poslen == 0) {
		(void)fprintf(stderr, "%s: missing arguments\n", program);
		return EXIT_FAILURE;
	}

	if (strcmp(argv[parsed.poslen], "commit") == 0) {
		return commit_main(argc - (int)parsed.poslen, argv + parsed.poslen);
	}

	(void)fprintf(stderr, "%s: `%s' is not a built in program\n", program, argv[parsed.poslen]);
	return EXIT_FAILURE;
}
