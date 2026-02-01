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

//+=============================================================================================================+
//| INCLUDE GUARD.                                                                                              |
//+=============================================================================================================+
#if !defined(APOLLO_VERSION)

//+=============================================================================================================+
//| Needed for size_t, NULL and ptrdiff_t. Provide your own definitions for -nostdlib environments.             |
//+=============================================================================================================+
#include <stddef.h>

//+=============================================================================================================+
//| Version information.                                                                                        |
//+=============================================================================================================+
#define APOLLO_VERSION "3.0.0"
#define APOLLO_VERSION_MAJOR (3)
#define APOLLO_VERSION_MINOR (0)
#define APOLLO_VERSION_PATCH (0)

//+=============================================================================================================+
//| ApolloOptList flags.                                                                                        |
//+=============================================================================================================+
#if !defined(APOLLO_ARG_NULLARGS)
	//+=====================================================================================================+
	//| The specified option does not accept any argument.                                                  |
	//+=====================================================================================================+
	#define APOLLO_ARG_NULLARGS (-10)

	//+=====================================================================================================+
	//| The specified option accepts an optional argument.                                                  |
	//+=====================================================================================================+
	#define APOLLO_ARG_OPTIONAL (-20)

	//+=====================================================================================================+
	//| The specified option expects an argument.                                                           |
	//+=====================================================================================================+
	#define APOLLO_ARG_REQUIRED (-30)
#endif

//+=============================================================================================================+
//| ApolloParseOpt flags.                                                                                       |
//+=============================================================================================================+
#if !defined(APOLLO_MODE_SUBCOMMAND)
	//+=====================================================================================================+
	//| Enable subcommand parsing mode.                                                                     |
	//+=====================================================================================================+
	#define APOLLO_MODE_SUBCOMMAND (1 << 0)
#endif

//+=============================================================================================================+
//| The various possible states of the command line parser on exit.                                             |
//+=============================================================================================================+
#if !defined(APOLLO_EXIT_NO_FAILURE)
	//+=====================================================================================================+
	//| All provided options and arguments have been parsed successfully.                                   |
	//+=====================================================================================================+
	#define APOLLO_EXIT_NO_FAILURE (-1)

	//+=====================================================================================================+
	//| An API usage precondition was violated.                                                             |
	//+=====================================================================================================+
	#define APOLLO_EXIT_API_MISUSE (-2)

	//+=====================================================================================================+
	//| The long option currently being parsed is invalid / unregistered.                                   |
	//+=====================================================================================================+
	#define APOLLO_EXIT_INVALID_LNGOPT (-3)

	//+=====================================================================================================+
	//| The short option currently being parsed is invalid / unregistered.                                  |
	//+=====================================================================================================+
	#define APOLLO_EXIT_INVALID_SHTOPT (-4)

	//+=====================================================================================================+
	//| No argument was provided for a --option=argument or -o=argument command.                            |
	//+=====================================================================================================+
	#define APOLLO_EXIT_MISSING_OPTARG (-5)

	//+=====================================================================================================+
	//| An argument was provided for an option that accepts none.                                           |
	//+=====================================================================================================+
	#define APOLLO_EXIT_INVALID_OPTARG (-6)
#endif

//+=============================================================================================================+
//| Macro for retrieving the number of elements in a specified array.                                           |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Array__ is the array to return the size of.                                                               |
//+=============================================================================================================+
//| PRECONDITIONS                                                                                               |
//+=============================================================================================================+
//| * Array__ must be an argument without side effects.                                                         |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This macro will return a size_t containing the number of elements in the specified array.                   |
//+=============================================================================================================+
#define APOLLO_ARRLEN(Array__) (sizeof(Array__) / sizeof(Array__[0]))

//+=============================================================================================================+
//| The return type of ApolloParseOpt(). It contains the parsed option, its corresponding argument and          |
//| non-option / freestanding arguments.                                                                        |
//+=============================================================================================================+
struct Apollo {
	//+=====================================================================================================+
	//| The parsed long / short option.                                                                     |
	//+=====================================================================================================+
	const char *Option;

	//+=====================================================================================================+
	//| The corresponding argument of the parsed long / short option.                                       |
	//+=====================================================================================================+
	const char *OptArg;

	//+=====================================================================================================+
	//| Pointer array containing parsed freestanding (non-option) or positional arguments.                  |
	//+=====================================================================================================+
	char **PosArg;

	//+=====================================================================================================+
	//| Internal variable for tracking the length of the short option currently being parsed.               |
	//+=====================================================================================================+
	size_t ShtLen__;

	//+=====================================================================================================+
	//| Internal variable for tracking the character index of the short option currently being parsed.      |
	//+=====================================================================================================+
	size_t ShtInd__;

	//+=====================================================================================================+
	//| Internal variable for tracking the current index of Argv.                                           |
	//+=====================================================================================================+
	int OptInd__;

	//+=====================================================================================================+
	//| The total number of parsed freestanding or positional arguments.                                    |
	//+=====================================================================================================+
	unsigned int PosLen;

	//+=====================================================================================================+
	//| The total number of parsed long and short options.                                                  |
	//+=====================================================================================================+
	unsigned int OptLen;

	//+=====================================================================================================+
	//| The current status of the parser.                                                                   |
	//+=====================================================================================================+
	int ParserStatus;

	//+=====================================================================================================+
	//| Internal buffer for UTF-8 short options.                                                            |
	//+=====================================================================================================+
	char Utf8Buffer__[(sizeof(void *) > 6) ? sizeof(void *) : 6];
};

//+=============================================================================================================+
//| Structure for declaring / registering the long and short options of a program using this library.           |
//+=============================================================================================================+
struct ApolloOptList {
	//+=====================================================================================================+
	//| Supported long options. This field can be empty if a short option has no corresponding long         |
	//| option.                                                                                             |
	//+=====================================================================================================+
	//| PRECONDITIONS                                                                                       |
	//+=====================================================================================================+
	//| * LongOpt must be non-NULL and must be non-empty if the corresponding ShortOpt is empty.            |
	//| * If LongOpt is non-empty, it must start with double hypen '--'. i.e., "--test".                    |
	//+=====================================================================================================+
	const char *LongOpt;

	//+=====================================================================================================+
	//| Supported short options. This field can be empty if a long option has no corresponding short        |
	//| option.                                                                                             |
	//+=====================================================================================================+
	//| PRECONDITIONS                                                                                       |
	//+=====================================================================================================+
	//| * ShortOpt must be non-NULL and must be non-empty if the corresponding LongOpt is empty.            |
	//| * If ShortOpt is non-empty, it must not containing more than 3 characters, trailing NUL byte        |
	//|   inclusive. i.e., "-a".                                                                            |
	//+=====================================================================================================+
	const char ShortOpt[(sizeof(int) > 2) ? sizeof(int) : 4];

	//+=====================================================================================================+
	//| Specify if the registered long / short option requires an argument.                                 |
	//+=====================================================================================================+
	//| PRECONDITIONS                                                                                       |
	//+=====================================================================================================+
	//| * HasArg must be either of the APOLLO_ARG_* constants.                                              |
	//+=====================================================================================================+
	int HasArg;
};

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
int ApolloOptCheck(const struct Apollo *Apollo, const char *LongOpt, const char *ShortOpt);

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
int ApolloParseOpt(int Argc, char **Argv, struct Apollo *Apollo, const struct ApolloOptList *OptList, size_t ListLen, int Flag);

//+=============================================================================================================+
//| INCLUDE GUARD.                                                                                              |
//+=============================================================================================================+
#endif
