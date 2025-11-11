#!/bin/sh
#+--------------------------------------------------------------------------------------------------------------+
#| Copyright (C) 2025 Kolade Ayomide                                                                            |
#+--------------------------------------------------------------------------------------------------------------+
#| This file is part of libapollo: <https://codeberg.org/lanre/apollo/>.                                        |
#+--------------------------------------------------------------------------------------------------------------+
#| This program is free software: you can redistribute it and / or modify it under the terms of the GNU         |
#| General Public License as published by the Free Software Foundation, either version 3 of the License,        |
#| or (at your option) any later version.                                                                       |
#|                                                                                                              |
#| This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even       |
#| the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public      |
#| License for more details.                                                                                    |
#|                                                                                                              |
#| You should have received a copy of the GNU General Public License along with this program. If not, see       |
#| <https://www.gnu.org/licenses/>.                                                                             |
#+--------------------------------------------------------------------------------------------------------------+

#+--------------------------------------------------------------------------------------------------------------+
#| Save the current directory.                                                                                  |
#+--------------------------------------------------------------------------------------------------------------+
CURRENT="$PWD"

#+--------------------------------------------------------------------------------------------------------------+
#| Set script name.                                                                                             |
#+--------------------------------------------------------------------------------------------------------------+
SCRIPT_NAME="${0##*/}"

#+--------------------------------------------------------------------------------------------------------------+
#| Set script directory.                                                                                        |
#+--------------------------------------------------------------------------------------------------------------+
SCRIPT_DIRECTORY="${0%/*}"

#+--------------------------------------------------------------------------------------------------------------+
#| Set help message.                                                                                            |
#+--------------------------------------------------------------------------------------------------------------+
HELP="$SCRIPT_NAME - Build script for apollo

Usage:
    $SCRIPT_NAME OPTION

Options:
    --debug
          Build libapollo as a static library with debug symbols enabled.

    --example-basic
          Build the single program example binary.

    --example-subcommand
          Build the example binary with support for subcommands.

    --help
          Display this help message and exit.

    --release
          Build libapollo as a static library in release mode i.e with the -DNDEBUG flag enabled.

You can report bugs by opening a new issue at <https://codeberg.org/lanre/apollo/>."

#+--------------------------------------------------------------------------------------------------------------+
#| Print formatted error messages.                                                                              |
#+--------------------------------------------------------------------------------------------------------------+
print_error() {
	if [ -t 2 ]; then
		printf "\033[1;31merror:\033[00m %s \n" "$@" >&2
		exit 1
	else
		printf "error: %s\n" "$@" >&2
		exit 1
	fi
}

#+--------------------------------------------------------------------------------------------------------------+
#| Set build flags.                                                                                             |
#+--------------------------------------------------------------------------------------------------------------+
CFLAGS="-std=c99
	-pedantic-errors
	-Wall
	-Wcast-align
	-Wconversion
	-Werror
	-Wextra
	-Winline
	-Wmissing-braces
	-Wmissing-declarations
	-Wmissing-prototypes
	-Wold-style-definition
	-Wpedantic
	-Wpointer-arith
	-Wredundant-decls
	-Wshadow
	-Wstrict-aliasing
	-Wstrict-prototypes
	-Wuninitialized
	-Wunreachable-code
	-Wunused-macros
	-Wunused-result
	-Wwrite-strings"

if [ -z "$TOOLCHAIN" ]; then
	print_error "missing TOOLCHAIN environment variable"
fi

#+--------------------------------------------------------------------------------------------------------------+
#| Build apollo as a static library.                                                                            |
#+--------------------------------------------------------------------------------------------------------------+
build_lib() {
	mkdir -p "build" 2>/dev/null || print_error "failed to create 'build' directory";

	if [ "$DEBUG" -eq 0 ]; then
		CFLAGS="$CFLAGS -DNDEBUG";
	fi

	$TOOLCHAIN $CFLAGS -I include -c src/apollo.c -o build/libapollo.o || exit 1;
}

#+--------------------------------------------------------------------------------------------------------------+
#| Build the example program or build and run tests.                                                            |
#+--------------------------------------------------------------------------------------------------------------+
build_extras() {
	mkdir -p "bin" 2>/dev/null || print_error "failed to create 'bin' directory";
	build_lib;

	if [ "$TEST" -eq 0 ]; then
		if [ $BASIC -eq 1 ]; then
			$TOOLCHAIN $CFLAGS -I include example/src/basic/main.c -o bin/example_basic build/libapollo.o || exit 1;
			return 0;
		else
			$TOOLCHAIN $CFLAGS -I include example/src/subcommand/main.c -o bin/example_subcommand build/libapollo.o || exit 1;
			return 0;
		fi
	fi

	BIFROST_FILE="bifrost.v1.0.1.zip";

	# Download and extract libbifrost if needed.
	if [ ! -f test/lib/bifrost/build.sh ]; then
		mkdir -p archive test/lib 2>/dev/null || print_error "failed to create 'archive' directory";

		if [ ! -f "archive/$BIFROST_FILE" ]; then
			if [ ! "$(which "wget")" ]; then
				print_error "Cannot proceed: Missing dependency 'wget'"
			fi

			wget "https://codeberg.org/lanre/bifrost/archive/v1.0.1.zip" -O "archive/$BIFROST_FILE" || print_error "failed to download '$BIFROST_FILE'";
		fi

		if [ ! "$(which "unzip")" ]; then
			print_error "Cannot proceed: Missing dependency 'unzip'"
		fi

		unzip "archive/$BIFROST_FILE" -d test/lib || print_error "failed to extract 'archive/$BIFROST_FILE'";
	fi

	# Build and run the test binary.
	if [ $BASIC -eq 1 ]; then
		$TOOLCHAIN $CFLAGS -I include test/src/basic/main.c -o bin/apollo_basic_testbin build/libapollo.o || exit 1;
		$TOOLCHAIN $CFLAGS -I test/lib/bifrost/include test/lib/bifrost/src/*.c test/src/basic/testrunner.c -o bin/apollo_basic_testrunner || exit 1;
	else
		$TOOLCHAIN $CFLAGS -I include test/src/subcommand/main.c -o bin/apollo_subcommand_testbin build/libapollo.o || exit 1;
		$TOOLCHAIN $CFLAGS -I test/lib/bifrost/include test/lib/bifrost/src/*.c test/src/subcommand/testrunner.c -o bin/apollo_subcommand_testrunner || exit 1;
	fi
}

#+--------------------------------------------------------------------------------------------------------------+
#| Parse command line arguments.                                                                                |
#+--------------------------------------------------------------------------------------------------------------+
check_input_option() {
	for primary_options in "$@"; do
		case "$primary_options" in
			--debug)
				cd "$SCRIPT_DIRECTORY" || exit 1
				DEBUG=1; build_lib;

				cd "$CURRENT" || exit 1
				exit 0
			;;
			--example-basic)
				cd "$SCRIPT_DIRECTORY" || exit 1
				DEBUG=1; TEST=0; BASIC=1; build_extras;

				cd "$CURRENT" || exit 1
				exit 0
			;;
			--example-subcommand)
				cd "$SCRIPT_DIRECTORY" || exit 1
				DEBUG=1; TEST=0; BASIC=0; build_extras;

				cd "$CURRENT" || exit 1
				exit 0
			;;
			--help)
				echo "$HELP"; exit 0
			;;
			--lint)
				if [ ! "$(which "cppcheck")" ]; then
					print_error "Missing dependency 'cppcheck'"
				fi

				cppcheck --std=c99 --check-level=exhaustive include/* src/* test/* example/*
				exit 0
			;;
			--release)
				cd "$SCRIPT_DIRECTORY" || exit 1
				DEBUG=0; build_lib;

				cd "$CURRENT" || exit 1
				exit 0
			;;
			--test-basic)
				cd "$SCRIPT_DIRECTORY" || exit 1
				DEBUG=1; TEST=1; BASIC=1; build_extras; ./bin/apollo_basic_testrunner;

				cd "$CURRENT" || exit 1
				exit 0
			;;
			--test-subcommand)
				cd "$SCRIPT_DIRECTORY" || exit 1
				DEBUG=1; TEST=1; BASIC=0; build_extras; ./bin/apollo_subcommand_testrunner;

				cd "$CURRENT" || exit 1
				exit 0
			;;
			--valgrind-example-basic)
				if [ ! "$(which "valgrind")" ] || [ ! "$(which "cat")" ]; then
					print_error "Missing dependency 'valgrind' or 'cat'"
				fi

				cd "$SCRIPT_DIRECTORY" || exit 1
				DEBUG=1; TEST=0; BASIC=1; build_extras;

				valgrind --show-leak-kinds=all --track-origins=yes --leak-check=full ./bin/example_basic $(cat test/tools/options.txt)

				cd "$CURRENT" || exit 1
				exit 0
			;;
			--valgrind-example-subcommand)
				if [ ! "$(which "valgrind")" ] || [ ! "$(which "cat")" ]; then
					print_error "Missing dependency 'valgrind' or 'cat'"
				fi

				cd "$SCRIPT_DIRECTORY" || exit 1
				DEBUG=1; TEST=0; BASIC=0; build_extras;

				valgrind --show-leak-kinds=all --track-origins=yes --leak-check=full ./bin/example_subcommand $(cat test/tools/options.txt)

				cd "$CURRENT" || exit 1
				exit 0
			;;
			--valgrind-test-basic)
				if [ ! "$(which "valgrind")" ]; then
					print_error "Missing dependency 'valgrind'"
				fi

				cd "$SCRIPT_DIRECTORY" || exit 1
				DEBUG=1; TEST=1; BASIC=1; build_extras;

				valgrind --show-leak-kinds=all --track-origins=yes --leak-check=full ./bin/apollo_basic_testrunner

				cd "$CURRENT" || exit 1
				exit 0
			;;
			--valgrind-test-subcommand)
				if [ ! "$(which "valgrind")" ]; then
					print_error "Missing dependency 'valgrind'"
				fi

				cd "$SCRIPT_DIRECTORY" || exit 1
				DEBUG=1; TEST=1; BASIC=0; build_extras;

				valgrind --show-leak-kinds=all --track-origins=yes --leak-check=full ./bin/apollo_subcommand_testrunner

				cd "$CURRENT" || exit 1
				exit 0
			;;
			*)
				if [ "$primary_options" = "$0" ]; then
					shift
				fi

				print_error "Unrecognized option \`${primary_options}'"
			;;
		esac
	done
}

#+--------------------------------------------------------------------------------------------------------------+
#| Main.                                                                                                        |
#+--------------------------------------------------------------------------------------------------------------+
if [ $# -eq 0 ]; then
	print_error "Missing command line options"
fi

check_input_option "$@";
