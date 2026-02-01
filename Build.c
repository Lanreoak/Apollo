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
#include <Bifrost.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>

struct SourceBin {
	const char *Source;
	const char *Bin;
};

struct Options {
	struct BifrostSlice BuildDir;
	struct SourceBin *Source;
	struct SourceBin *Example;
	struct SourceBin *Test;
	const char *Compiler;
	const char *Archive;
	const char *StaticLib;
	const char *Flags;
	unsigned int BuildExample;
	unsigned int BuildTest;
};

static int RunCommand__(struct BifrostString *String, struct BifrostProcess *Process) {
	int RetVal = BifrostExec(Process, String->Ptr, NULL);

	if (RetVal < 0) {
		(void)fprintf(stderr, "[ERROR]: '%s': %s\n", String->Ptr, strerror(-RetVal));
		return RetVal;
	}

	(void)fprintf(stdout, "%s: '%s'\n", (Process->RetVal == 0) ? "[INFO]" : "[ERROR]", String->Ptr);

	if (Process->StdOut->Len != 0) {
		(void)fprintf(stdout, "%s\n", Process->StdOut->Ptr);
	}

	if (Process->StdErr->Len != 0) {
		(void)fprintf(stdout, "%s\n", Process->StdErr->Ptr);
	}

	return (Process->RetVal == 0) ? 0 : -1;
}

int BuildStaticLib__(struct BifrostString *String, struct BifrostProcess *Process, struct Options *Options) {
	String->Len = 0;
	int RetVal = BifrostStringConcat(String, "%s %s", Options->Compiler, Options->Flags);

	if (RetVal < 0) {
		(void)fprintf(stderr, "Failed to build compiler argument: %s\n", strerror(-RetVal));
		return RetVal;
	}

	for (size_t Index = 0, TmpLen = String->Len; Options->Source[Index].Source != NULL; String->Len = TmpLen, Index += 1) {
		const char *Source = Options->Source[Index].Source;
		const char *Bin    = Options->Source[Index].Bin;
		RetVal = BifrostStringConcat(String, " -c %s -o %s/%s", Source, Options->BuildDir.Ptr, Bin);

		if (RetVal < 0) {
			(void)fprintf(stderr, "Failed to build compiler arguments: %s\n", strerror(-RetVal));
			return RetVal;
		}

		if ((RetVal = RunCommand__(String, Process)) < 0) {
			return RetVal;
		}
	}

	// Should never fail since no memory allocation happens here.
	String->Len = 0;
	(void)BifrostStringConcat(String, "%s rcs %s/%s %s/*.o", Options->Archive, Options->BuildDir.Ptr, Options->StaticLib, Options->BuildDir.Ptr);

	return RunCommand__(String, Process);
}

int BuildTest__(struct BifrostString *String, struct BifrostProcess *Process, struct Options *Options) {
	int RetVal = 0;

	// Should never fail since no memory allocation happens here.
	String->Len = 0;
	(void)BifrostStringConcat(String, "%s %s", Options->Compiler, Options->Flags);

	for (size_t Index = 0, TmpLen = String->Len; Options->Test[Index].Source != NULL; String->Len = TmpLen, Index += 1) {
		const char *Source = Options->Test[Index].Source;
		const char *Bin    = Options->Test[Index].Bin;

		RetVal = BifrostStringConcat(
			String,
			" -I Test/Lib/Bifrost/Include %s -o %s/%s %s/%s Test/Lib/Bifrost/Source/*.c",
			Source, Options->BuildDir.Ptr, Bin, Options->BuildDir.Ptr, Options->StaticLib
		);

		if (RetVal < 0) {
			(void)fprintf(stderr, "Failed to build compiler arguments: %s\n", strerror(-RetVal));
			return RetVal;
		}

		if ((RetVal = RunCommand__(String, Process)) < 0) {
			return RetVal;
		}
	}

	return RetVal;
}

int BuildExample__(struct BifrostString *String, struct BifrostProcess *Process, struct Options *Options) {
	int RetVal = 0;

	// Should never fail since no memory allocation happens here.
	String->Len = 0;
	(void)BifrostStringConcat(String, "%s %s", Options->Compiler, Options->Flags);

	for (size_t Index = 0, TmpLen = String->Len; Options->Example[Index].Source != NULL; String->Len = TmpLen, Index += 1) {
		const char *Source = Options->Example[Index].Source;
		const char *Bin    = Options->Example[Index].Bin;
		RetVal = BifrostStringConcat(String, " %s -o %s/%s %s/%s", Source, Options->BuildDir.Ptr, Bin, Options->BuildDir.Ptr, Options->StaticLib);

		if (RetVal < 0) {
			(void)fprintf(stderr, "Failed to build compiler arguments: %s\n", strerror(-RetVal));
			return RetVal;
		}

		if ((RetVal = RunCommand__(String, Process)) < 0) {
			return RetVal;
		}
	}

	return RetVal;
}

int main(int Argc, char *Argv[]) {
	const struct ApolloOptList OptList[] = {
		{ "--archive",       "-a", APOLLO_ARG_REQUIRED },
		{ "--build-example", "-e", APOLLO_ARG_NULLARGS },
		{ "--build-test",    "-t", APOLLO_ARG_NULLARGS },
		{ "--compiler",      "-c", APOLLO_ARG_REQUIRED },
	};

	struct Apollo Apollo = { 0 };
	struct Options Options = { 0 };

	while (ApolloParseOpt(Argc, Argv, &Apollo, OptList, APOLLO_ARRLEN(OptList), 0) == 0) {
		if (ApolloOptCheck(&Apollo, "--archive", "-a") == 0) {
			if (Options.Archive != NULL) {
				(void)fprintf(stderr, "'%s' cannot be specified multiple times\n", Apollo.Option);
				return EXIT_FAILURE;
			}

			Options.Archive = Apollo.OptArg;
		}
		else if (ApolloOptCheck(&Apollo, "--build-example", "-e") == 0) {
			Options.BuildExample = 1;
		}
		else if (ApolloOptCheck(&Apollo, "--build-test", "-t") == 0) {
			Options.BuildTest = 1;
		}
		else if (ApolloOptCheck(&Apollo, "--compiler", "-c") == 0) {
			if (Options.Compiler != NULL) {
				(void)fprintf(stderr, "'%s' cannot be specified multiple times\n", Apollo.Option);
				return EXIT_FAILURE;
			}

			Options.Compiler = Apollo.OptArg;
		}
		else {
			(void)fprintf(stderr, "Fatal error: Unhandled Option '%s'\n", Apollo.Option);
			return EXIT_FAILURE;
		}
	}

	if (Apollo.ParserStatus != APOLLO_EXIT_NO_FAILURE) {
		if (Apollo.ParserStatus == APOLLO_EXIT_INVALID_LNGOPT) {
			(void)fprintf(stderr, "Unrecognized option '%s'\n", Apollo.Option);
		}
		else if (Apollo.ParserStatus == APOLLO_EXIT_INVALID_SHTOPT) {
			(void)fprintf(stderr, "Invalid option -- '%s'\n", &Apollo.Option[1]);
		}
		else if (Apollo.ParserStatus == APOLLO_EXIT_MISSING_OPTARG) {
			(void)fprintf(stderr, "An argument is required for '%s' but none was supplied\n", Apollo.Option);
		}
		else if (Apollo.ParserStatus == APOLLO_EXIT_INVALID_OPTARG) {
			(void)fprintf(stderr, "'%s' does not accept any arguments but '%s' was supplied\n", Apollo.Option, Apollo.OptArg);
		}
		else {
			(void)fprintf(stderr, "Failed to parse option '%s': API precondition violation\n", Apollo.Option);
		}

		return 2;
	}

	if (Apollo.PosLen != 0) {
		(void)fprintf(stderr, "Unexpected argument '%s'\n", Apollo.PosArg[0]);
		return EXIT_FAILURE;
	}

	// Configure project options here.
	Options.Archive  = (Options.Archive  == NULL) ? "/usr/bin/ar"  : Options.Archive;
	Options.Compiler = (Options.Compiler == NULL) ? "/usr/bin/gcc" : Options.Compiler;
	Options.BuildDir = (struct BifrostSlice) {
		.Ptr = "Build",
		.Len = strlen("Build"),
	};
	Options.StaticLib = "libApollo.a";
	Options.Flags = (const char *) {
		"-O3 "
		"-std=c99 "
		"-Wall "
		"-Wextra "
		"-Winline "
		"-Wpedantic "
		"-I Include"
	};
	Options.Source = (struct SourceBin[]) {
		{ "Source/Apollo.c", "Apollo.o" },
		{ NULL,              NULL       },
	};
	Options.Example = (struct SourceBin[]) {
		{ "Example/Source/Basic.c",      "Basic"      },
		{ "Example/Source/Subcommand.c", "Subcommand" },
		{ NULL,                          NULL         },
	};
	Options.Test = (struct SourceBin[]) {
		{ "Test/Source/Basic.c",         "TestBasic"        },
		{ "Test/Source/Subcommand.c",    "TestSubcommand"   },
		{ "Test/Source/RunBasic.c",      "BasicRunner"      },
		{ "Test/Source/RunSubcommand.c", "SubcommandRunner" },
		{ NULL,                          NULL               },
	};

	int RetVal = BifrostCreateDir(Options.BuildDir, 0755, BIFROST_PATH_CREATE);

	if (RetVal < 0 && RetVal != -EEXIST) {
		(void)fprintf(stderr, "Failed to create build directory '%s': %s\n", Options.BuildDir.Ptr, strerror(-RetVal));
		return EXIT_FAILURE;
	}

	struct BifrostProcess Process = {
		.StdOut = &(struct BifrostString) { 0 },
		.StdErr = &(struct BifrostString) { 0 },
		.RetVal = -1,
		.Length = 0,
	};

	struct BifrostString String = { 0 };
	RetVal = BuildStaticLib__(&String, &Process, &Options);

	if (RetVal == 0 && Options.BuildTest == 1) {
		RetVal = BuildTest__(&String, &Process, &Options);
	}

	if (RetVal == 0 && Options.BuildExample == 1) {
		RetVal = BuildExample__(&String, &Process, &Options);
	}

	BifrostFree(String.Ptr, String.Cap, sizeof(char), BIFROST_MEM_ERASE);
	BifrostFree(Process.StdErr->Ptr, Process.StdErr->Cap, sizeof(char), BIFROST_MEM_ERASE);
	BifrostFree(Process.StdOut->Ptr, Process.StdOut->Cap, sizeof(char), BIFROST_MEM_ERASE);

	return (RetVal < 0) ? EXIT_FAILURE : EXIT_SUCCESS;
}
