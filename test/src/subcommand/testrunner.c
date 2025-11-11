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
	#if (BIFROST_VERSION_MAJOR != 1 || BIFROST_VERSION_MINOR != 0 || BIFROST_VERSION_PATCH != 1)
		#error "Only libbifrost version 1.0.1 is currently supported"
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
	const char *error = NULL;
	const char *success = NULL;

	struct bifrost_string outstr = { .strbuf = NULL, .strlen = 0, .strcap = 0 };
	struct bifrost_string errstr = { .strbuf = NULL, .strlen = 0, .strcap = 0 };
	int exitcode = -1;

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --tower=sd.                                                                          |
	//+-----------------------------------------------------------------------------------------------------+
	error = "apollo_testbin: failed to parse option `--tower': Unrecognized option" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " --tower=sd", NULL, NULL, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --heling=s.                                                                          |
	//+-----------------------------------------------------------------------------------------------------+
	error = "apollo_testbin: failed to parse option `--heling': Unrecognized option" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " --heling=s", NULL, NULL, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -𘚟.                                                                                 |
	//+-----------------------------------------------------------------------------------------------------+
	error = "apollo_testbin: failed to parse option `-𘚟': Unrecognized option" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " -𘚟", NULL, NULL, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --■.                                                                                 |
	//+-----------------------------------------------------------------------------------------------------+
	error = "apollo_testbin: failed to parse option `--■': Unrecognized option" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " --■", NULL, NULL, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin test_string --help -kppow -p12 -p 1445 -r=56675 -y=-23 --help peeking \              |
	//| --testing=1212 -kdp23 -- broken_symlink_copy.                                                       |
	//+-----------------------------------------------------------------------------------------------------+
	success =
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
		"apollo_testbin: Option: `-p' Argument: '23'" TAIL;
	error = "apollo_testbin: missing arguments" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " --help -kppow -p12 -p 1445 -p=56675 -y=-23 --help --testing=1212 -kdp23", NULL, success, error, 1);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -- --■.                                                                              |
	//+-----------------------------------------------------------------------------------------------------+
	error = "apollo_testbin: `--■' is not a built in program" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " -- --■", NULL, NULL, error, 1);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -- --.                                                                               |
	//+-----------------------------------------------------------------------------------------------------+
	error = "apollo_testbin: `--' is not a built in program" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " -- --", NULL, NULL, error, 1);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin commit --help.                                                                       |
	//+-----------------------------------------------------------------------------------------------------+
	success =
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
		"commit: Option: `--help' Argument: ''" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " commit --help", NULL, success, NULL, 0);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -- commit --help.                                                                    |
	//+-----------------------------------------------------------------------------------------------------+
	success = "commit: Option: `--help' Argument: ''" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " -- commit --help", NULL, success, NULL, 0);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --help commit.                                                                       |
	//+-----------------------------------------------------------------------------------------------------+
	success = "apollo_testbin: Option: `--help' Argument: ''" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " --help commit", NULL, success, NULL, 0);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --help commit --something.                                                           |
	//+-----------------------------------------------------------------------------------------------------+
	success = "apollo_testbin: Option: `--help' Argument: ''" TAIL;
	error = "apollo_testbin: failed to parse option `--something': Unrecognized option" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " --help commit --something", NULL, success, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --help -- commit --something.                                                        |
	//+-----------------------------------------------------------------------------------------------------+
	success =
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
		"commit: Option: `--something' Argument: ''" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " --help -- commit --something", NULL, success, NULL, 0);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -- --help -- commit --something.                                                     |
	//+-----------------------------------------------------------------------------------------------------+
	error = "apollo_testbin: `--help' is not a built in program" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " -- --help -- commit --something", NULL, NULL, error, 1);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -- commit -- --help --something.                                                     |
	//+-----------------------------------------------------------------------------------------------------+
	success =
		"commit: Argument 0: --help" TAIL
		"commit: Argument 1: --something" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " -- commit -- --help --something", NULL, success, NULL, 0);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -- commit -sh -- --help --something.                                                 |
	//+-----------------------------------------------------------------------------------------------------+
	success =
		"commit: Option: `-s' Argument: ''" TAIL
		"commit: Option: `-h' Argument: ''" TAIL
		"commit: Argument 0: --help" TAIL
		"commit: Argument 1: --something" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " -- commit -sh -- --help --something", NULL, success, NULL, 0);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin.                                                                                     |
	//+-----------------------------------------------------------------------------------------------------+
	error = "apollo_testbin: missing arguments" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN, NULL, NULL, error, 1);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin commit sd.                                                                           |
	//+-----------------------------------------------------------------------------------------------------+
	success = "commit: Argument 0: sd" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " commit sd", NULL, success, NULL, 0);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -- commit sd.                                                                        |
	//+-----------------------------------------------------------------------------------------------------+
	success = "commit: Argument 0: sd" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " -- commit sd", NULL, success, NULL, 0);

	free(errstr.strbuf);
	free(outstr.strbuf);

	return EXIT_SUCCESS;
}
