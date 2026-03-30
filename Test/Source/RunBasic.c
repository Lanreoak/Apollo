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

#include <Bifrost.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if (BIFROST_VERSION != 20260328L)
	#error "Only libBifrost version 2026.03.28 is currently supported."
#endif

#if defined(_WIN32)
	#define BIN "./Build/TestBasic.exe"
	#define TAIL "\r\n"
#else
	#define BIN "./Build/TestBasic"
	#define TAIL "\n"
#endif

int main(void) {
	struct BifrostProcess Process = { 0 };

	//+=====================================================================================================+
	//| TestBasic --help.                                                                                   |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --help",
		NULL,
		"TestBasic: Option: '--help' Argument: ''" TAIL,
		"",
		0
	);

	//+=====================================================================================================+
	//| TestBasic --/help.                                                                                  |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --/help",
		NULL,
		"",
		"TestBasic: Missing command line arguments" TAIL,
		1
	);

	//+=====================================================================================================+
	//| TestBasic --/.                                                                                      |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --/",
		NULL,
		"",
		"TestBasic: Unrecognized option '--/'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic -/.                                                                                       |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " -/",
		NULL,
		"",
		"TestBasic: Invalid option -- '/'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --.                                                                                       |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --",
		NULL,
		"",
		"TestBasic: Missing command line arguments" TAIL,
		1
	);

	//+=====================================================================================================+
	//| TestBasic --never-matched=ersta.                                                                    |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --never-matched=ersta",
		NULL,
		"",
		"TestBasic: Unrecognized option '--never-matched'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --never-matched=ersta.                                                                    |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " -nersta",
		NULL,
		"",
		"TestBasic: Invalid option -- 'n'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --never-matched.                                                                          |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --never-matched",
		NULL,
		"",
		"TestBasic: Unrecognized option '--never-matched'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --never-matched.                                                                          |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " -n",
		NULL,
		"",
		"TestBasic: Invalid option -- 'n'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --/never-matched.                                                                         |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --/never-matched",
		NULL,
		"",
		"TestBasic: Unrecognized option '--/never-matched'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --/never-matched.                                                                          |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " -/n",
		NULL,
		"",
		"TestBasic: Invalid option -- 'n'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --tower=sd.                                                                               |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --tower=sd",
		NULL,
		"",
		"TestBasic: Unrecognized option '--tower'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --heling=s.                                                                               |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --heling=s",
		NULL,
		"",
		"TestBasic: Unrecognized option '--heling'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --help -kppow -y12 -\xFF.                                                                 |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --help -kppow -y12 -\xFF",
		NULL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: 'pow'" TAIL
		"TestBasic: Option: '-y' Argument: '12'" TAIL,
		"TestBasic: Invalid option -- '\uFFFD'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --help -kppow -y12 -kkd=k\xFF.                                                            |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --help -kppow -y12 -kkd=k\xFF",
		NULL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: 'pow'" TAIL
		"TestBasic: Option: '-y' Argument: '12'" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL,
		"TestBasic: '-d' does not accept any arguments but 'k\xFF' was supplied" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic -<UTF-8 CHARACTER>.                                                                       |
	//+=====================================================================================================+
	{
		const char *Utf8Chars[] = { "}", "€", "߿", "ࠀ", "က", "쿿", "퀀", "ퟀ", "\uE000", "\uFFFF", "𐀀", "𘚟", "-■" };

		struct BifrostString String1 = { .Ptr = (char [128]) { 0 }, .Len = 0, .Cap = 128 };
		struct BifrostString String2 = { .Ptr = (char [128]) { 0 }, .Len = 0, .Cap = 128 };

		for (size_t Index = 0; Index < BIFROST_ARRLEN(Utf8Chars); Index += 1) {
			String1.Len = 0;
			(void)BifrostStringConcat(&String1, "%s -%s", BIN, Utf8Chars[Index]);

			const char *ErrFmt = (strcmp(Utf8Chars[Index], "-■") == 0) ? "TestBasic: Unrecognized option '-%s'" TAIL : "TestBasic: Invalid option -- '%s'" TAIL;

			String2.Len = 0;
			(void)BifrostStringConcat(&String2, ErrFmt, Utf8Chars[Index]);

			(void)BifrostExecTest(&Process, String1.Ptr, NULL, "", String2.Ptr, 2);
		}
	};

	//+=====================================================================================================+
	//| TestBasic test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 --help=--testing=1212 -kdp23 \     |
	//| -- broken_symlink_copy.                                                                             |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 --help=--testing=1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: 'pow'" TAIL
		"TestBasic: Option: '-p' Argument: '12'" TAIL
		"TestBasic: Option: '-p' Argument: '1445'" TAIL
		"TestBasic: Option: '-p' Argument: '56675'" TAIL
		"TestBasic: Option: '-y' Argument: '-23'" TAIL,
		"TestBasic: '--help' does not accept any arguments but '--testing=1212' was supplied" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 -d=testing=1212 -kdp23 -- \        |
	//| broken_symlink_copy.                                                                                |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 -d=testing=1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: 'pow'" TAIL
		"TestBasic: Option: '-p' Argument: '12'" TAIL
		"TestBasic: Option: '-p' Argument: '1445'" TAIL
		"TestBasic: Option: '-p' Argument: '56675'" TAIL
		"TestBasic: Option: '-y' Argument: '-23'" TAIL,
		"TestBasic: '-d' does not accept any arguments but 'testing=1212' was supplied" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 -d-testing=1212 -kdp23 -- \        |
	//| broken_symlink_copy.                                                                                |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 -d-testing=1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: 'pow'" TAIL
		"TestBasic: Option: '-p' Argument: '12'" TAIL
		"TestBasic: Option: '-p' Argument: '1445'" TAIL
		"TestBasic: Option: '-p' Argument: '56675'" TAIL
		"TestBasic: Option: '-y' Argument: '-23'" TAIL
		"TestBasic: Option: '-d' Argument: ''" TAIL,
		"TestBasic: Invalid option -- '-'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --help -kppow -y --disable --testing=1212 -kdp23 -- broken_symlink_copy.                  |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --help -kppow -y --disable --testing=1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: 'pow'" TAIL,
		"TestBasic: An argument is required for '-y' but none was supplied" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --help -kdp23 --testing -- broken_symlink_copy.                                           |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --help -kdp23 --testing -- broken_symlink_copy",
		NULL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-d' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: '23'" TAIL,
		"TestBasic: An argument is required for '--testing' but none was supplied" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --help -kdp23 --/testing -- broken_symlink_copy.                                          |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --/help -/kdp23 --/testing -- broken_symlink_copy",
		NULL,
		"",
		"TestBasic: An argument is required for '--testing' but none was supplied" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --help -/kdp23 --/testing -- broken_symlink_copy.                                         |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --/help -/kdp --/testing -- broken_symlink_copy",
		NULL,
		"",
		"TestBasic: An argument is required for '-p' but none was supplied" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --help -p12 -p 1445 -p=56675 -y=-23 --testing= 1212 -kdp23 -- broken_symlink_copy.        |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --help -p12 -p 1445 -p=56675 -y=-23 --testing= 1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: '12'" TAIL
		"TestBasic: Option: '-p' Argument: '1445'" TAIL
		"TestBasic: Option: '-p' Argument: '56675'" TAIL
		"TestBasic: Option: '-y' Argument: '-23'" TAIL,
		"TestBasic: An argument is required for '--testing' but none was supplied" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --help -p12 -p 1445 -p=56675 -y=-23 -y= 1212 -kdp23 -- broken_symlink_copy.               |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --help -p12 -p 1445 -p=56675 -y=-23 -y= 1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: '12'" TAIL
		"TestBasic: Option: '-p' Argument: '1445'" TAIL
		"TestBasic: Option: '-p' Argument: '56675'" TAIL
		"TestBasic: Option: '-y' Argument: '-23'" TAIL,
		"TestBasic: An argument is required for '-y' but none was supplied" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --help -p12 -p 1445 -p=56675 -y=-23 -kdy= 1212 -kdp23 -- broken_symlink_copy.             |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --help -p12 -p 1445 -p=56675 -y=-23 -kdy= 1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: '12'" TAIL
		"TestBasic: Option: '-p' Argument: '1445'" TAIL
		"TestBasic: Option: '-p' Argument: '56675'" TAIL
		"TestBasic: Option: '-y' Argument: '-23'" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-d' Argument: ''" TAIL,
		"TestBasic: An argument is required for '-y' but none was supplied" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic test_string --help --testing -1212 -kdp23 -- broken_symlink_copy.                         |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " test_string --help --testing -1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"TestBasic: Option: '--help' Argument: ''" TAIL,
		"TestBasic: An argument is required for '--testing' but none was supplied" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --help --testing1212 -kdp23 -- broken_symlink_copy.                                       |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --help --testing1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"TestBasic: Option: '--help' Argument: ''" TAIL,
		"TestBasic: Unrecognized option '--testing1212'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --help --testing-1212 -kdp23 -- broken_symlink_copy.                                      |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --help --testing-1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"TestBasic: Option: '--help' Argument: ''" TAIL,
		"TestBasic: Unrecognized option '--testing-1212'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic test_string --help -kppow -p12 -p 1445 -p=56675 '-- ' -y=-23 --help --testing=1212 \      |
	//| -kdp23 -- broken_symlink_copy.                                                                      |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " test_string --help -kppow -p12 -p 1445 -p=56675 \"-- \" -y=-23 --help --testing=1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: 'pow'" TAIL
		"TestBasic: Option: '-p' Argument: '12'" TAIL
		"TestBasic: Option: '-p' Argument: '1445'" TAIL
		"TestBasic: Option: '-p' Argument: '56675'" TAIL,
		"TestBasic: Unrecognized option '-- '" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic test_string --help -kppow -p12 -p 1445 -p=56675 '- ' -y=-23 --help --testing=1212 \       |
	//| -kdp23 -- broken_symlink_copy.                                                                      |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " test_string --help -kppow -p12 -p 1445 -p=56675 \"- \" -y=-23 --help --testing=1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: 'pow'" TAIL
		"TestBasic: Option: '-p' Argument: '12'" TAIL
		"TestBasic: Option: '-p' Argument: '1445'" TAIL
		"TestBasic: Option: '-p' Argument: '56675'" TAIL,
		"TestBasic: Invalid option -- ' '" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic test_string --help -kppow -p12 -p 1445 -rp=56675 -y=-23 --help --testing=1212 -kdp23 \    |
	//| -- broken_symlink_copy.                                                                             |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " test_string --help -kppow -p12 -p 1445 -rp=56675 -y=-23 --help --testing=1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: 'pow'" TAIL
		"TestBasic: Option: '-p' Argument: '12'" TAIL
		"TestBasic: Option: '-p' Argument: '1445'" TAIL,
		"TestBasic: Invalid option -- 'r'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic.                                                                                          |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN,
		NULL,
		"",
		"TestBasic: Missing command line arguments" TAIL,
		1
	);

	//+=====================================================================================================+
	//| TestBasic test_string.                                                                              |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " test_string",
		NULL,
		"TestBasic: Argument [0]: 'test_string'" TAIL,
		"",
		0
	);

	//+=====================================================================================================+
	//| TestBasic --help.                                                                                   |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --help",
		NULL,
		"TestBasic: Option: '--help' Argument: ''" TAIL,
		"",
		0
	);

	//+=====================================================================================================+
	//| TestBasic test_string --help -kppow -p12 -p 1445 -p=56675 - -y=-23 --help --testing=1212 -kdp23 \   |
	//|  -- broken_symlink_copy.                                                                            |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " test_string --help -kppow -p12 -p 1445 -p=56675 - -y=-23 --help --testing=1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: 'pow'" TAIL
		"TestBasic: Option: '-p' Argument: '12'" TAIL
		"TestBasic: Option: '-p' Argument: '1445'" TAIL
		"TestBasic: Option: '-p' Argument: '56675'" TAIL
		"TestBasic: Option: '-y' Argument: '-23'" TAIL
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '--testing' Argument: '1212'" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-d' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: '23'" TAIL
		"TestBasic: Argument [0]: 'test_string'" TAIL
		"TestBasic: Argument [1]: '-'" TAIL
		"TestBasic: Argument [2]: 'broken_symlink_copy'" TAIL,
		"",
		0
	);

	//+=====================================================================================================+
	//| TestBasic test_string --help -kppow -p12 -p 1445 -y=-23 --help peeking --testing=1212 -kdp23 -- \   |
	//| broken_symlink_copy.                                                                                |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 --help peeking --testing=1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: 'pow'" TAIL
		"TestBasic: Option: '-p' Argument: '12'" TAIL
		"TestBasic: Option: '-p' Argument: '1445'" TAIL
		"TestBasic: Option: '-p' Argument: '56675'" TAIL
		"TestBasic: Option: '-y' Argument: '-23'" TAIL
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '--testing' Argument: '1212'" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-d' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: '23'" TAIL
		"TestBasic: Argument [0]: 'test_string'" TAIL
		"TestBasic: Argument [1]: 'peeking'" TAIL
		"TestBasic: Argument [2]: 'broken_symlink_copy'" TAIL,
		"",
		0
	);

	//+=====================================================================================================+
	//| TestBasic test_string --/help -kppow -/p12 -/p 1445 -/p=56675 -/y=-23 --help peeking \              |
	//| --/testing=1212 -/kdp23 -- broken_symlink_copy.                                                     |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " test_string --/help -kppow -/p12 -/p 1445 -/p=56675 -/y=-23 --help peeking --/testing=1212 -/kdp23 -- broken_symlink_copy",
		NULL,
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: 'pow'" TAIL
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Argument [0]: 'test_string'" TAIL
		"TestBasic: Argument [1]: 'peeking'" TAIL
		"TestBasic: Argument [2]: 'broken_symlink_copy'" TAIL,
		"",
		0
	);

	//+=====================================================================================================+
	//| TestBasic -- --help --testing 1212 -kdp23 -- broken_symlink_copy.                                   |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " -- --help --testing 1212 -kdp23 -- broken_symlink_copy",
		NULL,
		"TestBasic: Argument [0]: '--help'" TAIL
		"TestBasic: Argument [1]: '--testing'" TAIL
		"TestBasic: Argument [2]: '1212'" TAIL
		"TestBasic: Argument [3]: '-kdp23'" TAIL
		"TestBasic: Argument [4]: '--'" TAIL
		"TestBasic: Argument [5]: 'broken_symlink_copy'" TAIL,
		"",
		0
	);

	//+=====================================================================================================+
	//| TestBasic --aruba 1212 --aruba=1223 --aruba --aruba --aruba=-12 --aruba.                            |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --aruba 1212 --aruba=1223 --aruba --aruba --aruba=-12 --aruba",
		NULL,
		"TestBasic: Option: '--aruba' Argument: '1212'" TAIL
		"TestBasic: Option: '--aruba' Argument: '1223'" TAIL
		"TestBasic: Option: '--aruba' Argument: ''" TAIL
		"TestBasic: Option: '--aruba' Argument: ''" TAIL
		"TestBasic: Option: '--aruba' Argument: '-12'" TAIL
		"TestBasic: Option: '--aruba' Argument: ''" TAIL,
		"",
		0
	);

	//+=====================================================================================================+
	//| TestBasic -e 1212 -e=1223 -e2323 -ee -e -e=-12 -e.                                                  |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " -e 1212 -e=1223 -e2323 -ee -e -e=-12 -e",
		NULL,
		"TestBasic: Option: '-e' Argument: '1212'" TAIL
		"TestBasic: Option: '-e' Argument: '1223'" TAIL
		"TestBasic: Option: '-e' Argument: '2323'" TAIL
		"TestBasic: Option: '-e' Argument: 'e'" TAIL
		"TestBasic: Option: '-e' Argument: ''" TAIL
		"TestBasic: Option: '-e' Argument: '-12'" TAIL
		"TestBasic: Option: '-e' Argument: ''" TAIL,
		"",
		0
	);

	BifrostFree(Process.StdErr.Ptr, Process.StdErr.Cap, sizeof(*Process.StdErr.Ptr), BIFROST_MEM_ERASE);
	BifrostFree(Process.StdOut.Ptr, Process.StdOut.Cap, sizeof(*Process.StdOut.Ptr), BIFROST_MEM_ERASE);

	return EXIT_SUCCESS;
}
