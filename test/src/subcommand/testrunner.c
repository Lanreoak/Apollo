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

#include "bifrost.h"

#ifdef BIFROST_VERSION
	#if (BIFROST_VERSION_MAJOR != 2 || BIFROST_VERSION_MINOR != 0 || BIFROST_VERSION_PATCH != 0)
		#error "Only libbifrost version 2.0.0 is currently supported"
	#endif
#endif

#ifdef _WIN32
	#define BIN "./bin/apollo_subcommand_testbin.exe"
	#define TAIL "\r\n"
#else
	#define BIN "./bin/apollo_subcommand_testbin"
	#define TAIL "\n"
#endif

int main(void) {
	struct BifrostString StdOut = { .StrBuf = NULL, .StrLen = 0, .StrCap = 0 };
	struct BifrostString StdErr = { .StrBuf = NULL, .StrLen = 0, .StrCap = 0 };
	int ExitCode = -1;

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --tower=sd.                                                                          |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " --tower=sd",
		NULL,
		NULL,
		"apollo_testbin: failed to parse option `--tower': Unrecognized option" TAIL,
		2
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --heling=s.                                                                          |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " --heling=s",
		NULL,
		NULL,
		"apollo_testbin: failed to parse option `--heling': Unrecognized option" TAIL,
		2
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -𘚟.                                                                                 |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " -𘚟",
		NULL,
		NULL,
		"apollo_testbin: failed to parse option `-𘚟': Unrecognized option" TAIL,
		2
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --■.                                                                                 |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " --■",
		NULL,
		NULL,
		"apollo_testbin: failed to parse option `--■': Unrecognized option" TAIL,
		2
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin test_string --help -kppow -p12 -p 1445 -r=56675 -y=-23 --help peeking \              |
	//| --testing=1212 -kdp23 -- broken_symlink_copy.                                                       |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " --help -kppow -p12 -p 1445 -p=56675 -y=-23 --help --testing=1212 -kdp23",
		NULL,
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
			"apollo_testbin: Option: `-k' Argument: ''" TAIL
			"apollo_testbin: Option: `-p' Argument: 'pow'" TAIL
			"apollo_testbin: Option: `-p' Argument: '12'" TAIL
			"apollo_testbin: Option: `-p' Argument: '1445'" TAIL
			"apollo_testbin: Option: `-p' Argument: '56675'" TAIL
			"apollo_testbin: Option: `-y' Argument: '-23'" TAIL
			"apollo_testbin: Option: `--help' Argument: ''" TAIL
			"apollo_testbin: Option: `--testing' Argument: '1212'" TAIL
			"apollo_testbin: Option: `-k' Argument: ''" TAIL
			"apollo_testbin: Option: `-d' Argument: ''" TAIL
			"apollo_testbin: Option: `-p' Argument: '23'" TAIL,
		"apollo_testbin: missing arguments" TAIL,
		1
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -- --■.                                                                              |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " -- --■",
		NULL,
		NULL,
		"apollo_testbin: `--■' is not a built in program" TAIL,
		1
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -- --.                                                                               |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " -- --",
		NULL,
		NULL,
		"apollo_testbin: `--' is not a built in program" TAIL,
		1
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin commit --help.                                                                       |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " commit --help",
		NULL,
		"commit: Option: `--help' Argument: ''" TAIL,
		NULL,
		0
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -- commit --help.                                                                    |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " -- commit --help",
		NULL,
		"commit: Option: `--help' Argument: ''" TAIL,
		NULL,
		0
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --help commit.                                                                       |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " --help commit",
		NULL,
		"apollo_testbin: Option: `--help' Argument: ''" TAIL,
		"commit: missing command line arguments" TAIL,
		1
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --help -- commit.                                                                    |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " --help -- commit",
		NULL,
		"apollo_testbin: Option: `--help' Argument: ''" TAIL,
		"commit: missing command line arguments" TAIL,
		1
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --help commit --something.                                                           |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " --help commit --something",
		NULL,
		"apollo_testbin: Option: `--help' Argument: ''" TAIL "commit: Option: `--something' Argument: ''" TAIL,
		NULL,
		0
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --help -- commit --something.                                                        |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " --help -- commit --something",
		NULL,
		"apollo_testbin: Option: `--help' Argument: ''" TAIL "commit: Option: `--something' Argument: ''" TAIL,
		NULL,
		0
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -- --help -- commit --something.                                                     |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " -- --help -- commit --something",
		NULL,
		NULL,
		"apollo_testbin: `--help' is not a built in program" TAIL,
		1
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -- commit -- --help --something.                                                     |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " -- commit -- --help --something",
		NULL,
		"commit: Argument 0: --help" TAIL "commit: Argument 1: --something" TAIL,
		NULL,
		0
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -- commit -sh -- --help --something.                                                 |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " -- commit -sh -- --help --something",
		NULL,
		"commit: Option: `-s' Argument: ''" TAIL "commit: Option: `-h' Argument: ''" TAIL "commit: Argument 0: --help" TAIL "commit: Argument 1: --something" TAIL,
		NULL,
		0
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin.                                                                                     |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN,
		NULL,
		NULL,
		"apollo_testbin: missing arguments" TAIL,
		1
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin commit sd.                                                                           |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " commit sd",
		NULL,
		"commit: Argument 0: sd" TAIL,
		NULL,
		0
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -- commit sd.                                                                        |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " -- commit sd",
		NULL,
		"commit: Argument 0: sd" TAIL,
		NULL,
		0
	);

	free(StdErr.StrBuf);
	free(StdOut.StrBuf);

	return EXIT_SUCCESS;
}
