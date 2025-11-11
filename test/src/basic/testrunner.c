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
	#define BIN "./bin/apollo_basic_testbin.exe"
	#define TAIL "\r\n"
#else
	#define BIN "./bin/apollo_basic_testbin"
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
	//| apollo_testbin --help -kppow -y12 -\xFF.                                                            |
	//+-----------------------------------------------------------------------------------------------------+
	success =
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
		"apollo_testbin: Option: `-k' Argument: ''" TAIL
		"apollo_testbin: Option: `-p' Argument: 'pow'" TAIL
		"apollo_testbin: Option: `-y' Argument: '12'" TAIL;
	error = "apollo_testbin: failed to parse option `-\uFFFD': Unrecognized option" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " --help -kppow -y12 -\xFF", NULL, success, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --help -kppow -y12 -kkd=k\xFF.                                                       |
	//+-----------------------------------------------------------------------------------------------------+
	success =
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
		"apollo_testbin: Option: `-k' Argument: ''" TAIL
		"apollo_testbin: Option: `-p' Argument: 'pow'" TAIL
		"apollo_testbin: Option: `-y' Argument: '12'" TAIL
		"apollo_testbin: Option: `-k' Argument: ''" TAIL
		"apollo_testbin: Option: `-k' Argument: ''" TAIL;
	error = "apollo_testbin: failed to parse option `-d': Unexpected argument" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " --help -kppow -y12 -kkd=k\xFF", NULL, success, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -}.                                                                                  |
	//+-----------------------------------------------------------------------------------------------------+
	error = "apollo_testbin: failed to parse option `-}': Unrecognized option" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " -}", NULL, NULL, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -€.                                                                                  |
	//+-----------------------------------------------------------------------------------------------------+
	error = "apollo_testbin: failed to parse option `-€': Unrecognized option" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " -€", NULL, NULL, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -߿.                                                                                  |
	//+-----------------------------------------------------------------------------------------------------+
	error = "apollo_testbin: failed to parse option `-߿': Unrecognized option" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " -߿", NULL, NULL, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -ࠀ.                                                                                  |
	//+-----------------------------------------------------------------------------------------------------+
	error = "apollo_testbin: failed to parse option `-ࠀ': Unrecognized option" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " -ࠀ", NULL, NULL, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -က.                                                                                  |
	//+-----------------------------------------------------------------------------------------------------+
	error = "apollo_testbin: failed to parse option `-က': Unrecognized option" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " -က", NULL, NULL, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -쿿.                                                                                 |
	//+-----------------------------------------------------------------------------------------------------+
	error = "apollo_testbin: failed to parse option `-쿿': Unrecognized option" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " -쿿", NULL, NULL, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -퀀.                                                                                 |
	//+-----------------------------------------------------------------------------------------------------+
	error = "apollo_testbin: failed to parse option `-퀀': Unrecognized option" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " -퀀", NULL, NULL, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -ퟀ.                                                                                  |
	//+-----------------------------------------------------------------------------------------------------+
	error = "apollo_testbin: failed to parse option `-ퟀ': Unrecognized option" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " -ퟀ", NULL, NULL, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -\uE000.                                                                             |
	//+-----------------------------------------------------------------------------------------------------+
	error = "apollo_testbin: failed to parse option `-\uE000': Unrecognized option" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " -\uE000", NULL, NULL, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -\uFFFF.                                                                             |
	//+-----------------------------------------------------------------------------------------------------+
	error = "apollo_testbin: failed to parse option `-\uFFFF': Unrecognized option" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " -\uFFFF", NULL, NULL, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -𐀀.                                                                                  |
	//+-----------------------------------------------------------------------------------------------------+
	error = "apollo_testbin: failed to parse option `-𐀀': Unrecognized option" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " -𐀀", NULL, NULL, error, 2);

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
	//| apollo_testbin test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 --help=--testing=1212 \       |
	//| -kdp23 -- broken_symlink_copy.                                                                      |
	//+-----------------------------------------------------------------------------------------------------+
	success =
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
		"apollo_testbin: Option: `-k' Argument: ''" TAIL
		"apollo_testbin: Option: `-p' Argument: 'pow'" TAIL
		"apollo_testbin: Option: `-p' Argument: '12'" TAIL
		"apollo_testbin: Option: `-p' Argument: '1445'" TAIL
		"apollo_testbin: Option: `-p' Argument: '56675'" TAIL
		"apollo_testbin: Option: `-y' Argument: '-23'" TAIL;
	error = "apollo_testbin: failed to parse option `--help': Unexpected argument" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 --help=--testing=1212 -kdp23 -- broken_symlink_copy", NULL, success, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 -d=testing=1212 -kdp23 \      |
	//| -- broken_symlink_copy.                                                                             |
	//+-----------------------------------------------------------------------------------------------------+
	success =
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
		"apollo_testbin: Option: `-k' Argument: ''" TAIL
		"apollo_testbin: Option: `-p' Argument: 'pow'" TAIL
		"apollo_testbin: Option: `-p' Argument: '12'" TAIL
		"apollo_testbin: Option: `-p' Argument: '1445'" TAIL
		"apollo_testbin: Option: `-p' Argument: '56675'" TAIL
		"apollo_testbin: Option: `-y' Argument: '-23'" TAIL;
	error = "apollo_testbin: failed to parse option `-d': Unexpected argument" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 -d=testing=1212 -kdp23 -- broken_symlink_copy", NULL, success, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --help -kppow -y --disable --testing=1212 -kdp23 -- broken_symlink_copy.             |
	//+-----------------------------------------------------------------------------------------------------+
	success =
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
		"apollo_testbin: Option: `-k' Argument: ''" TAIL
		"apollo_testbin: Option: `-p' Argument: 'pow'" TAIL;
	error = "apollo_testbin: failed to parse option `-y': Missing argument" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " --help -kppow -y --disable --testing=1212 -kdp23 -- broken_symlink_copy", NULL, success, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --help -kdp23 --testing -- broken_symlink_copy.                                      |
	//+-----------------------------------------------------------------------------------------------------+
	success =
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
		"apollo_testbin: Option: `-k' Argument: ''" TAIL
		"apollo_testbin: Option: `-d' Argument: ''" TAIL
		"apollo_testbin: Option: `-p' Argument: '23'" TAIL;
	error = "apollo_testbin: failed to parse option `--testing': Missing argument" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " --help -kdp23 --testing -- broken_symlink_copy", NULL, success, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --help -p12 -p 1445 -p=56675 -y=-23 --testing= 1212 -kdp23 -- broken_symlink_copy.   |
	//+-----------------------------------------------------------------------------------------------------+
	success =
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
		"apollo_testbin: Option: `-p' Argument: '12'" TAIL
		"apollo_testbin: Option: `-p' Argument: '1445'" TAIL
		"apollo_testbin: Option: `-p' Argument: '56675'" TAIL
		"apollo_testbin: Option: `-y' Argument: '-23'" TAIL;
	error = "apollo_testbin: failed to parse option `--testing': Missing argument" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " --help -p12 -p 1445 -p=56675 -y=-23 --testing= 1212 -kdp23 -- broken_symlink_copy", NULL, success, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --help -p12 -p 1445 -p=56675 -y=-23 -y= 1212 -kdp23 -- broken_symlink_copy.          |
	//+-----------------------------------------------------------------------------------------------------+
	success =
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
		"apollo_testbin: Option: `-p' Argument: '12'" TAIL
		"apollo_testbin: Option: `-p' Argument: '1445'" TAIL
		"apollo_testbin: Option: `-p' Argument: '56675'" TAIL
		"apollo_testbin: Option: `-y' Argument: '-23'" TAIL;
	error = "apollo_testbin: failed to parse option `-y': Missing argument" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " --help -p12 -p 1445 -p=56675 -y=-23 -y= 1212 -kdp23 -- broken_symlink_copy", NULL, success, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin test_string --help --testing -1212 -kdp23 -- broken_symlink_copy.                    |
	//+-----------------------------------------------------------------------------------------------------+
	success = "apollo_testbin: Option: `--help' Argument: ''" TAIL;
	error = "apollo_testbin: failed to parse option `--testing': Missing argument" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " test_string --help --testing -1212 -kdp23 -- broken_symlink_copy", NULL, success, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --help --testing1212 -kdp23 -- broken_symlink_copy.                                  |
	//+-----------------------------------------------------------------------------------------------------+
	success = "apollo_testbin: Option: `--help' Argument: ''" TAIL;
	error = "apollo_testbin: failed to parse option `--testing1212': Unrecognized option" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " --help --testing1212 -kdp23 -- broken_symlink_copy", NULL, success, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin test_string --help -kppow -p12 -p 1445 -p=56675 - -y=-23 --help --testing=1212 \     |
	//| -kdp23 -- broken_symlink_copy.                                                                      |
	//+-----------------------------------------------------------------------------------------------------+
	success =
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
		"apollo_testbin: Option: `-k' Argument: ''" TAIL
		"apollo_testbin: Option: `-p' Argument: 'pow'" TAIL
		"apollo_testbin: Option: `-p' Argument: '12'" TAIL
		"apollo_testbin: Option: `-p' Argument: '1445'" TAIL
		"apollo_testbin: Option: `-p' Argument: '56675'" TAIL;
	error = "apollo_testbin: failed to parse option `-': Unrecognized option" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " test_string --help -kppow -p12 -p 1445 -p=56675 - -y=-23 --help --testing=1212 -kdp23 -- broken_symlink_copy", NULL, success, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin test_string --help -kppow -p12 -p 1445 -p=56675 '- ' -y=-23 --help \                 |
	//| --testing=1212 -kdp23 -- broken_symlink_copy.                                                       |
	//+-----------------------------------------------------------------------------------------------------+
	success =
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
		"apollo_testbin: Option: `-k' Argument: ''" TAIL
		"apollo_testbin: Option: `-p' Argument: 'pow'" TAIL
		"apollo_testbin: Option: `-p' Argument: '12'" TAIL
		"apollo_testbin: Option: `-p' Argument: '1445'" TAIL
		"apollo_testbin: Option: `-p' Argument: '56675'" TAIL;
	error = "apollo_testbin: failed to parse option `- ': Unrecognized option" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " test_string --help -kppow -p12 -p 1445 -p=56675 \"- \" -y=-23 --help --testing=1212 -kdp23 -- broken_symlink_copy", NULL, success, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin test_string --help -kppow -p12 -p 1445 -rp=56675 -y=-23 --help --testing=1212 \      |
	//| -kdp23 -- broken_symlink_copy.                                                                      |
	//+-----------------------------------------------------------------------------------------------------+
	success =
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
		"apollo_testbin: Option: `-k' Argument: ''" TAIL
		"apollo_testbin: Option: `-p' Argument: 'pow'" TAIL
		"apollo_testbin: Option: `-p' Argument: '12'" TAIL
		"apollo_testbin: Option: `-p' Argument: '1445'" TAIL;
	error = "apollo_testbin: failed to parse option `-r': Unrecognized option" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " test_string --help -kppow -p12 -p 1445 -rp=56675 -y=-23 --help --testing=1212 -kdp23 -- broken_symlink_copy", NULL, success, error, 2);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin.                                                                                     |
	//+-----------------------------------------------------------------------------------------------------+
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN, NULL, NULL, NULL, 0);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin test_string.                                                                         |
	//+-----------------------------------------------------------------------------------------------------+
	success = "apollo_testbin: Argument 0: test_string" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " test_string", NULL, success, NULL, 0);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --help.                                                                              |
	//+-----------------------------------------------------------------------------------------------------+
	success = "apollo_testbin: Option: `--help' Argument: ''" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " --help", NULL, success, NULL, 0);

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
		"apollo_testbin: Option: `-p' Argument: '23'" TAIL
		"apollo_testbin: Argument 0: test_string" TAIL
		"apollo_testbin: Argument 1: peeking" TAIL
		"apollo_testbin: Argument 2: broken_symlink_copy" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 --help peeking --testing=1212 -kdp23 -- broken_symlink_copy", NULL, success, NULL, 0);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -- --help --testing 1212 -kdp23 -- broken_symlink_copy.                              |
	//+-----------------------------------------------------------------------------------------------------+
	success =
		"apollo_testbin: Argument 0: --help" TAIL
		"apollo_testbin: Argument 1: --testing" TAIL
		"apollo_testbin: Argument 2: 1212" TAIL
		"apollo_testbin: Argument 3: -kdp23" TAIL
		"apollo_testbin: Argument 4: --" TAIL
		"apollo_testbin: Argument 5: broken_symlink_copy" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " -- --help --testing 1212 -kdp23 -- broken_symlink_copy", NULL, success, NULL, 0);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --aruba 1212 --aruba=1223 --aruba --aruba --aruba=-12 --aruba.                       |
	//+-----------------------------------------------------------------------------------------------------+
	success =
		"apollo_testbin: Option: `--aruba' Argument: '1212'" TAIL
		"apollo_testbin: Option: `--aruba' Argument: '1223'" TAIL
		"apollo_testbin: Option: `--aruba' Argument: ''" TAIL
		"apollo_testbin: Option: `--aruba' Argument: ''" TAIL
		"apollo_testbin: Option: `--aruba' Argument: '-12'" TAIL
		"apollo_testbin: Option: `--aruba' Argument: ''" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " --aruba 1212 --aruba=1223 --aruba --aruba --aruba=-12 --aruba", NULL, success, NULL, 0);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -e 1212 -e=1223 -e2323 -ee -e -e=-12 -e.                                             |
	//+-----------------------------------------------------------------------------------------------------+
	success =
		"apollo_testbin: Option: `-e' Argument: '1212'" TAIL
		"apollo_testbin: Option: `-e' Argument: '1223'" TAIL
		"apollo_testbin: Option: `-e' Argument: '2323'" TAIL
		"apollo_testbin: Option: `-e' Argument: 'e'" TAIL
		"apollo_testbin: Option: `-e' Argument: ''" TAIL
		"apollo_testbin: Option: `-e' Argument: '-12'" TAIL
		"apollo_testbin: Option: `-e' Argument: ''" TAIL;
	(void)bifrost_runtest(&outstr, &errstr, &exitcode, BIN " -e 1212 -e=1223 -e2323 -ee -e -e=-12 -e", NULL, success, NULL, 0);

	free(errstr.strbuf);
	free(outstr.strbuf);

	return EXIT_SUCCESS;
}
