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

#include "bifrost.h"

#ifdef BIFROST_VERSION
	#if (BIFROST_VERSION_MAJOR != 2 || BIFROST_VERSION_MINOR != 0 || BIFROST_VERSION_PATCH != 0)
		#error "Only libbifrost version 2.0.0 is currently supported"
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
	//| apollo_testbin --help -kppow -y12 -\xFF.                                                            |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " --help -kppow -y12 -\xFF",
		NULL,
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
			"apollo_testbin: Option: `-k' Argument: ''" TAIL
			"apollo_testbin: Option: `-p' Argument: 'pow'" TAIL
			"apollo_testbin: Option: `-y' Argument: '12'" TAIL,
		"apollo_testbin: failed to parse option `-\uFFFD': Unrecognized option" TAIL,
		2
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --help -kppow -y12 -kkd=k\xFF.                                                       |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " --help -kppow -y12 -kkd=k\xFF",
		NULL,
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
			"apollo_testbin: Option: `-k' Argument: ''" TAIL
			"apollo_testbin: Option: `-p' Argument: 'pow'" TAIL
			"apollo_testbin: Option: `-y' Argument: '12'" TAIL
			"apollo_testbin: Option: `-k' Argument: ''" TAIL
			"apollo_testbin: Option: `-k' Argument: ''" TAIL,
		"apollo_testbin: failed to parse option `-d': Unexpected argument" TAIL,
		2
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -<UTF-8 CHARACTER>.                                                                  |
	//+-----------------------------------------------------------------------------------------------------+
	{
		const char *Utf8Chars[] = { "}", "€", "߿", "ࠀ", "က", "쿿", "퀀", "ퟀ", "\uE000", "\uFFFF", "𐀀", "𘚟", "-■" };

		char Buffer[512] = { 0 };
		size_t Buflen = 512;

		for (size_t Index = 0; Index < sizeof(Utf8Chars) / sizeof(Utf8Chars[0]); Index += 1) {
			size_t CommandLen = strlen(BIN) + strlen(Utf8Chars[Index]) + 8;
			Buffer[CommandLen] = '\0';

			(void)snprintf(
				Buffer,
				CommandLen,
				"%s -%s", BIN, Utf8Chars[Index]
			);

			(void)snprintf(
				Buffer + CommandLen,
				Buflen - CommandLen,
				"apollo_testbin: failed to parse option `-%s': Unrecognized option" TAIL, Utf8Chars[Index]
			);

			(void)BifrostRunTest(
				&StdOut,
				&StdErr,
				&ExitCode,
				Buffer,
				NULL,
				NULL,
				Buffer + CommandLen,
				2
			);
		}
	}

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 --help=--testing=1212 \       |
	//| -kdp23 -- broken_symlink_copy.                                                                      |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 --help=--testing=1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
			"apollo_testbin: Option: `-k' Argument: ''" TAIL
			"apollo_testbin: Option: `-p' Argument: 'pow'" TAIL
			"apollo_testbin: Option: `-p' Argument: '12'" TAIL
			"apollo_testbin: Option: `-p' Argument: '1445'" TAIL
			"apollo_testbin: Option: `-p' Argument: '56675'" TAIL
			"apollo_testbin: Option: `-y' Argument: '-23'" TAIL,
		"apollo_testbin: failed to parse option `--help': Unexpected argument" TAIL,
		2
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 -d=testing=1212 -kdp23 \      |
	//| -- broken_symlink_copy.                                                                             |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 -d=testing=1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
			"apollo_testbin: Option: `-k' Argument: ''" TAIL
			"apollo_testbin: Option: `-p' Argument: 'pow'" TAIL
			"apollo_testbin: Option: `-p' Argument: '12'" TAIL
			"apollo_testbin: Option: `-p' Argument: '1445'" TAIL
			"apollo_testbin: Option: `-p' Argument: '56675'" TAIL
			"apollo_testbin: Option: `-y' Argument: '-23'" TAIL,
		"apollo_testbin: failed to parse option `-d': Unexpected argument" TAIL,
		2
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --help -kppow -y --disable --testing=1212 -kdp23 -- broken_symlink_copy.             |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " --help -kppow -y --disable --testing=1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"apollo_testbin: Option: `--help' Argument: ''" TAIL "apollo_testbin: Option: `-k' Argument: ''" TAIL "apollo_testbin: Option: `-p' Argument: 'pow'" TAIL,
		"apollo_testbin: failed to parse option `-y': Missing argument" TAIL,
		2
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --help -kdp23 --testing -- broken_symlink_copy.                                      |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " --help -kdp23 --testing -- broken_symlink_copy",
		NULL,
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
			"apollo_testbin: Option: `-k' Argument: ''" TAIL
			"apollo_testbin: Option: `-d' Argument: ''" TAIL
			"apollo_testbin: Option: `-p' Argument: '23'" TAIL,
		"apollo_testbin: failed to parse option `--testing': Missing argument" TAIL,
		2
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --help -p12 -p 1445 -p=56675 -y=-23 --testing= 1212 -kdp23 -- broken_symlink_copy.   |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " --help -p12 -p 1445 -p=56675 -y=-23 --testing= 1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
			"apollo_testbin: Option: `-p' Argument: '12'" TAIL
			"apollo_testbin: Option: `-p' Argument: '1445'" TAIL
			"apollo_testbin: Option: `-p' Argument: '56675'" TAIL
			"apollo_testbin: Option: `-y' Argument: '-23'" TAIL,
		"apollo_testbin: failed to parse option `--testing': Missing argument" TAIL,
		2
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --help -p12 -p 1445 -p=56675 -y=-23 -y= 1212 -kdp23 -- broken_symlink_copy.          |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " --help -p12 -p 1445 -p=56675 -y=-23 -y= 1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
			"apollo_testbin: Option: `-p' Argument: '12'" TAIL
			"apollo_testbin: Option: `-p' Argument: '1445'" TAIL
			"apollo_testbin: Option: `-p' Argument: '56675'" TAIL
			"apollo_testbin: Option: `-y' Argument: '-23'" TAIL,
		"apollo_testbin: failed to parse option `-y': Missing argument" TAIL,
		2
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin test_string --help --testing -1212 -kdp23 -- broken_symlink_copy.                    |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " test_string --help --testing -1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"apollo_testbin: Option: `--help' Argument: ''" TAIL,
		"apollo_testbin: failed to parse option `--testing': Missing argument" TAIL,
		2
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --help --testing1212 -kdp23 -- broken_symlink_copy.                                  |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " --help --testing1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"apollo_testbin: Option: `--help' Argument: ''" TAIL,
		"apollo_testbin: failed to parse option `--testing1212': Unrecognized option" TAIL,
		2
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin test_string --help -kppow -p12 -p 1445 -p=56675 - -y=-23 --help --testing=1212 \     |
	//| -kdp23 -- broken_symlink_copy.                                                                      |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " test_string --help -kppow -p12 -p 1445 -p=56675 - -y=-23 --help --testing=1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
			"apollo_testbin: Option: `-k' Argument: ''" TAIL
			"apollo_testbin: Option: `-p' Argument: 'pow'" TAIL
			"apollo_testbin: Option: `-p' Argument: '12'" TAIL
			"apollo_testbin: Option: `-p' Argument: '1445'" TAIL
			"apollo_testbin: Option: `-p' Argument: '56675'" TAIL,
		"apollo_testbin: failed to parse option `-': Unrecognized option" TAIL,
		2
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin test_string --help -kppow -p12 -p 1445 -p=56675 '- ' -y=-23 --help \                 |
	//| --testing=1212 -kdp23 -- broken_symlink_copy.                                                       |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " test_string --help -kppow -p12 -p 1445 -p=56675 \"- \" -y=-23 --help --testing=1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
			"apollo_testbin: Option: `-k' Argument: ''" TAIL
			"apollo_testbin: Option: `-p' Argument: 'pow'" TAIL
			"apollo_testbin: Option: `-p' Argument: '12'" TAIL
			"apollo_testbin: Option: `-p' Argument: '1445'" TAIL
			"apollo_testbin: Option: `-p' Argument: '56675'" TAIL,
		"apollo_testbin: failed to parse option `- ': Unrecognized option" TAIL,
		2
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin test_string --help -kppow -p12 -p 1445 -rp=56675 -y=-23 --help --testing=1212 \      |
	//| -kdp23 -- broken_symlink_copy.                                                                      |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " test_string --help -kppow -p12 -p 1445 -rp=56675 -y=-23 --help --testing=1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"apollo_testbin: Option: `--help' Argument: ''" TAIL
			"apollo_testbin: Option: `-k' Argument: ''" TAIL
			"apollo_testbin: Option: `-p' Argument: 'pow'" TAIL
			"apollo_testbin: Option: `-p' Argument: '12'" TAIL
			"apollo_testbin: Option: `-p' Argument: '1445'" TAIL,
		"apollo_testbin: failed to parse option `-r': Unrecognized option" TAIL,
		2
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
		"apollo_testbin: missing command line arguments" TAIL,
		1
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin test_string.                                                                         |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " test_string",
		NULL,
		"apollo_testbin: Argument 0: test_string" TAIL,
		NULL,
		0
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --help.                                                                              |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " --help",
		NULL,
		"apollo_testbin: Option: `--help' Argument: ''" TAIL,
		NULL,
		0
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin test_string --help -kppow -p12 -p 1445 -y=-23 --help peeking --testing=1212 \        |
	//| -kdp23 -- broken_symlink_copy.                                                                      |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 --help peeking --testing=1212 -kdp23 -- broken_symlink_copy",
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
			"apollo_testbin: Option: `-p' Argument: '23'" TAIL
			"apollo_testbin: Argument 0: test_string" TAIL
			"apollo_testbin: Argument 1: peeking" TAIL
			"apollo_testbin: Argument 2: broken_symlink_copy" TAIL,
		NULL,
		0
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -- --help --testing 1212 -kdp23 -- broken_symlink_copy.                              |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " -- --help --testing 1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"apollo_testbin: Argument 0: --help" TAIL
			"apollo_testbin: Argument 1: --testing" TAIL
			"apollo_testbin: Argument 2: 1212" TAIL
			"apollo_testbin: Argument 3: -kdp23" TAIL
			"apollo_testbin: Argument 4: --" TAIL
			"apollo_testbin: Argument 5: broken_symlink_copy" TAIL,
		NULL,
		0
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin --aruba 1212 --aruba=1223 --aruba --aruba --aruba=-12 --aruba.                       |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " --aruba 1212 --aruba=1223 --aruba --aruba --aruba=-12 --aruba",
		NULL,
		"apollo_testbin: Option: `--aruba' Argument: '1212'" TAIL
			"apollo_testbin: Option: `--aruba' Argument: '1223'" TAIL
			"apollo_testbin: Option: `--aruba' Argument: ''" TAIL
			"apollo_testbin: Option: `--aruba' Argument: ''" TAIL
			"apollo_testbin: Option: `--aruba' Argument: '-12'" TAIL
			"apollo_testbin: Option: `--aruba' Argument: ''" TAIL,
		NULL,
		0
	);

	//+-----------------------------------------------------------------------------------------------------+
	//| apollo_testbin -e 1212 -e=1223 -e2323 -ee -e -e=-12 -e.                                             |
	//+-----------------------------------------------------------------------------------------------------+
	(void)BifrostRunTest(
		&StdOut,
		&StdErr,
		&ExitCode,
		BIN " -e 1212 -e=1223 -e2323 -ee -e -e=-12 -e",
		NULL,
		"apollo_testbin: Option: `-e' Argument: '1212'" TAIL
			"apollo_testbin: Option: `-e' Argument: '1223'" TAIL
			"apollo_testbin: Option: `-e' Argument: '2323'" TAIL
			"apollo_testbin: Option: `-e' Argument: 'e'" TAIL
			"apollo_testbin: Option: `-e' Argument: ''" TAIL
			"apollo_testbin: Option: `-e' Argument: '-12'" TAIL
			"apollo_testbin: Option: `-e' Argument: ''" TAIL,
		NULL,
		0
	);

	free(StdErr.StrBuf);
	free(StdOut.StrBuf);

	return EXIT_SUCCESS;
}
