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

#if (BIFROST_VERSION != 20260601L)
	#error "Only libBifrost version 2026.06.01 is currently supported."
#endif

#if defined(_WIN32)
	#define BIN "./Build/TestBasic.exe"
	#define TAIL "\r\n"
#else
	#define BIN "./Build/TestBasic"
	#define TAIL "\n"
#endif

static void RunTest__(struct BifrostHeap *Heap) {
	(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0,
		"+===============================================================================================================+\n"
		"| Running ApolloParseOpt() basic tests.                                                                         |\n"
		"+===============================================================================================================+\n"
	);

	//+=====================================================================================================+
	//| TestBasic --help.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", NULL },
		"",
		"",
		"TestBasic: Option: '--help' Argument: ''" TAIL,
		0
	);

	//+=====================================================================================================+
	//| TestBasic --/help.                                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/help", NULL },
		"",
		"TestBasic: Missing command line arguments" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| TestBasic --/.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/", NULL },
		"",
		"TestBasic: Unrecognized option '--/'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| TestBasic -/.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-/", NULL },
		"",
		"TestBasic: Invalid option -- '/'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| TestBasic --.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", NULL },
		"",
		"TestBasic: Missing command line arguments" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| TestBasic --never-matched=ersta.                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--never-matched=ersta", NULL },
		"",
		"TestBasic: Unrecognized option '--never-matched'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| TestBasic --never-matched=ersta.                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-nersta", NULL },
		"",
		"TestBasic: Invalid option -- 'n'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| TestBasic --never-matched.                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--never-matched", NULL },
		"",
		"TestBasic: Unrecognized option '--never-matched'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| TestBasic --never-matched.                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n", NULL },
		"",
		"TestBasic: Invalid option -- 'n'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| TestBasic --/never-matched.                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/never-matched", NULL },
		"",
		"TestBasic: Unrecognized option '--/never-matched'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| TestBasic --/never-matched.                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-/n", NULL },
		"",
		"TestBasic: Invalid option -- 'n'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| TestBasic --tower=sd.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--tower=sd", NULL },
		"",
		"TestBasic: Unrecognized option '--tower'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| TestBasic --heling=s.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--heling=s", NULL },
		"",
		"TestBasic: Unrecognized option '--heling'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| TestBasic --help -kppow -y12 -\xFF.                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", "-kppow", "-y12", "-\xFF", NULL },
		"",
		"TestBasic: Invalid option -- '\uFFFD'" TAIL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: 'pow'" TAIL
		"TestBasic: Option: '-y' Argument: '12'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --help -kppow -y12 -kkd=k\xFF.                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", "-kppow", "-y12", "-kkd=k\xFF", NULL },
		"",
		"TestBasic: '-d' does not accept any arguments but 'k\xFF' was supplied" TAIL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: 'pow'" TAIL
		"TestBasic: Option: '-y' Argument: '12'" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic -<UTF-8 CHARACTER>.                                                                       |
	//+=====================================================================================================+
	{
		struct TestUnicode { char **Inp; const char *Out; } Args[] = {
			{
				.Inp = (char *[]) { BIN, "-}", NULL },
				.Out = "TestBasic: Invalid option -- '}'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-€", NULL },
				.Out = "TestBasic: Invalid option -- '€'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-߿", NULL },
				.Out = "TestBasic: Invalid option -- '߿'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-ࠀ", NULL },
				.Out = "TestBasic: Invalid option -- 'ࠀ'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-က", NULL },
				.Out = "TestBasic: Invalid option -- 'က'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-쿿", NULL },
				.Out = "TestBasic: Invalid option -- '쿿'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-퀀", NULL },
				.Out = "TestBasic: Invalid option -- '퀀'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-ퟀ", NULL },
				.Out = "TestBasic: Invalid option -- 'ퟀ'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-\uE000", NULL },
				.Out = "TestBasic: Invalid option -- '\uE000'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-\uFFFF", NULL },
				.Out = "TestBasic: Invalid option -- '\uFFFF'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-𐀀", NULL },
				.Out = "TestBasic: Invalid option -- '𐀀'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-𘚟", NULL },
				.Out = "TestBasic: Invalid option -- '𘚟'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-■", NULL },
				.Out = "TestBasic: Invalid option -- '■'" TAIL,
			},
		};

		for (size_t Index = 0; Index < sizeof(Args) / sizeof(Args[0]); Index += 1) {
			BifrostTestBin(Heap, Args[Index].Inp, "", Args[Index].Out, "", 2);
		}
	}

	//+=====================================================================================================+
	//| TestBasic test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 --help=--testing=1212 -kdp23 \     |
	//| -- broken_symlink_copy.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "-y=-23", "--help=--testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		"",
		"TestBasic: '--help' does not accept any arguments but '--testing=1212' was supplied" TAIL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: 'pow'" TAIL
		"TestBasic: Option: '-p' Argument: '12'" TAIL
		"TestBasic: Option: '-p' Argument: '1445'" TAIL
		"TestBasic: Option: '-p' Argument: '56675'" TAIL
		"TestBasic: Option: '-y' Argument: '-23'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 -d=testing=1212 -kdp23 -- \        |
	//| broken_symlink_copy.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "-y=-23", "-d=testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		"",
		"TestBasic: '-d' does not accept any arguments but 'testing=1212' was supplied" TAIL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: 'pow'" TAIL
		"TestBasic: Option: '-p' Argument: '12'" TAIL
		"TestBasic: Option: '-p' Argument: '1445'" TAIL
		"TestBasic: Option: '-p' Argument: '56675'" TAIL
		"TestBasic: Option: '-y' Argument: '-23'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 -d-testing=1212 -kdp23 -- \        |
	//| broken_symlink_copy.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "-y=-23", "-d-testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		"",
		"TestBasic: Invalid option -- '-'" TAIL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: 'pow'" TAIL
		"TestBasic: Option: '-p' Argument: '12'" TAIL
		"TestBasic: Option: '-p' Argument: '1445'" TAIL
		"TestBasic: Option: '-p' Argument: '56675'" TAIL
		"TestBasic: Option: '-y' Argument: '-23'" TAIL
		"TestBasic: Option: '-d' Argument: ''" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --help -kppow -y --disable --testing=1212 -kdp23 -- broken_symlink_copy.                  |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", "-kppow", "-y", "--disable", "--testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		"",
		"TestBasic: An argument is required for '-y' but none was supplied" TAIL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: 'pow'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --help -kdp23 --testing -- broken_symlink_copy.                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", "-kdp23", "--testing", "--", "broken_symlink_copy", NULL },
		"",
		"TestBasic: An argument is required for '--testing' but none was supplied" TAIL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-d' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: '23'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --help -kdp23 --/testing -- broken_symlink_copy.                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/help", "-/kdp23", "--/testing", "--", "broken_symlink_copy", NULL },
		"",
		"TestBasic: An argument is required for '--testing' but none was supplied" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| TestBasic --help -/kdp23 --/testing -- broken_symlink_copy.                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/help", "-/kdp", "--/testing", "--", "broken_symlink_copy", NULL },
		"",
		"TestBasic: An argument is required for '-p' but none was supplied" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| TestBasic --help -p12 -p 1445 -p=56675 -y=-23 --testing= 1212 -kdp23 -- broken_symlink_copy.        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", "-p12", "-p", "1445", "-p=56675", "-y=-23", "--testing=", "1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		"",
		"TestBasic: An argument is required for '--testing' but none was supplied" TAIL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: '12'" TAIL
		"TestBasic: Option: '-p' Argument: '1445'" TAIL
		"TestBasic: Option: '-p' Argument: '56675'" TAIL
		"TestBasic: Option: '-y' Argument: '-23'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --help -p12 -p 1445 -p=56675 -y=-23 -y= 1212 -kdp23 -- broken_symlink_copy.               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", "-p12", "-p", "1445", "-p=56675", "-y=-23", "-y=", "1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		"",
		"TestBasic: An argument is required for '-y' but none was supplied" TAIL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: '12'" TAIL
		"TestBasic: Option: '-p' Argument: '1445'" TAIL
		"TestBasic: Option: '-p' Argument: '56675'" TAIL
		"TestBasic: Option: '-y' Argument: '-23'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --help -p12 -p 1445 -p=56675 -y=-23 -kdy= 1212 -kdp23 -- broken_symlink_copy.             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", "-p12", "-p", "1445", "-p=56675", "-y=-23", "-kdy=", "1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		"",
		"TestBasic: An argument is required for '-y' but none was supplied" TAIL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: '12'" TAIL
		"TestBasic: Option: '-p' Argument: '1445'" TAIL
		"TestBasic: Option: '-p' Argument: '56675'" TAIL
		"TestBasic: Option: '-y' Argument: '-23'" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-d' Argument: ''" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic test_string --help --testing -1212 -kdp23 -- broken_symlink_copy.                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "test_string", "--help", "--testing", "-1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		"",
		"TestBasic: An argument is required for '--testing' but none was supplied" TAIL,
		"TestBasic: Option: '--help' Argument: ''" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --help --testing1212 -kdp23 -- broken_symlink_copy.                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", "--testing1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		"",
		"TestBasic: Unrecognized option '--testing1212'" TAIL,
		"TestBasic: Option: '--help' Argument: ''" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic --help --testing-1212 -kdp23 -- broken_symlink_copy.                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", "--testing-1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		"",
		"TestBasic: Unrecognized option '--testing-1212'" TAIL,
		"TestBasic: Option: '--help' Argument: ''" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic test_string --help -kppow -p12 -p 1445 -p=56675 '-- ' -y=-23 --help --testing=1212 \      |
	//| -kdp23 -- broken_symlink_copy.                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "-- ", "-y=-23", "--help", "--testing=1212", "-kdp23", "--" "broken_symlink_copy", NULL },
		"",
		"TestBasic: Unrecognized option '-- '" TAIL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: 'pow'" TAIL
		"TestBasic: Option: '-p' Argument: '12'" TAIL
		"TestBasic: Option: '-p' Argument: '1445'" TAIL
		"TestBasic: Option: '-p' Argument: '56675'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic test_string --help -kppow -p12 -p 1445 -p=56675 '- ' -y=-23 --help --testing=1212 \       |
	//| -kdp23 -- broken_symlink_copy.                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "- ", "-y=-23", "--help", "--testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		"",
		"TestBasic: Invalid option -- ' '" TAIL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: 'pow'" TAIL
		"TestBasic: Option: '-p' Argument: '12'" TAIL
		"TestBasic: Option: '-p' Argument: '1445'" TAIL
		"TestBasic: Option: '-p' Argument: '56675'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic test_string --help -kppow -p12 -p 1445 -rp=56675 -y=-23 --help --testing=1212 -kdp23 \    |
	//| -- broken_symlink_copy.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-rp=56675", "-y=-23", "--help", "--testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		"",
		"TestBasic: Invalid option -- 'r'" TAIL,
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: 'pow'" TAIL
		"TestBasic: Option: '-p' Argument: '12'" TAIL
		"TestBasic: Option: '-p' Argument: '1445'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestBasic.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, NULL },
		"",
		"TestBasic: Missing command line arguments" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| TestBasic test_string.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "test_string", NULL },
		"",
		"",
		"TestBasic: Argument [0]: 'test_string'" TAIL,
		0
	);

	//+=====================================================================================================+
	//| TestBasic --help.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", NULL },
		"",
		"",
		"TestBasic: Option: '--help' Argument: ''" TAIL,
		0
	);

	//+=====================================================================================================+
	//| TestBasic test_string --help -kppow -p12 -p 1445 -p=56675 - -y=-23 --help --testing=1212 -kdp23 \   |
	//|  -- broken_symlink_copy.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "-", "-y=-23", "--help", "--testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		"",
		"",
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
		0
	);

	//+=====================================================================================================+
	//| TestBasic test_string --help -kppow -p12 -p 1445 -y=-23 --help peeking --testing=1212 -kdp23 -- \   |
	//| broken_symlink_copy.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "-y=-23", "--help", "peeking", "--testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		"",
		"",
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
		0
	);

	//+=====================================================================================================+
	//| TestBasic test_string --/help -kppow -/p12 -/p 1445 -/p=56675 -/y=-23 --help peeking \              |
	//| --/testing=1212 -/kdp23 -- broken_symlink_copy.                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "test_string", "--/help", "-kppow", "-/p12", "-/p", "1445", "-/p=56675", "-/y=-23", "--help", "peeking", "--/testing=1212", "-/kdp23", "--", "broken_symlink_copy", NULL },
		"",
		"",
		"TestBasic: Option: '-k' Argument: ''" TAIL
		"TestBasic: Option: '-p' Argument: 'pow'" TAIL
		"TestBasic: Option: '--help' Argument: ''" TAIL
		"TestBasic: Argument [0]: 'test_string'" TAIL
		"TestBasic: Argument [1]: 'peeking'" TAIL
		"TestBasic: Argument [2]: 'broken_symlink_copy'" TAIL,
		0
	);

	//+=====================================================================================================+
	//| TestBasic -- --help --testing 1212 -kdp23 -- broken_symlink_copy.                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "--help", "--testing", "1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		"",
		"",
		"TestBasic: Argument [0]: '--help'" TAIL
		"TestBasic: Argument [1]: '--testing'" TAIL
		"TestBasic: Argument [2]: '1212'" TAIL
		"TestBasic: Argument [3]: '-kdp23'" TAIL
		"TestBasic: Argument [4]: '--'" TAIL
		"TestBasic: Argument [5]: 'broken_symlink_copy'" TAIL,
		0
	);

	//+=====================================================================================================+
	//| TestBasic --aruba 1212 --aruba=1223 --aruba --aruba --aruba=-12 --aruba.                            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--aruba", "1212", "--aruba=1223", "--aruba", "--aruba", "--aruba=-12", "--aruba", NULL },
		"",
		"",
		"TestBasic: Option: '--aruba' Argument: '1212'" TAIL
		"TestBasic: Option: '--aruba' Argument: '1223'" TAIL
		"TestBasic: Option: '--aruba' Argument: ''" TAIL
		"TestBasic: Option: '--aruba' Argument: ''" TAIL
		"TestBasic: Option: '--aruba' Argument: '-12'" TAIL
		"TestBasic: Option: '--aruba' Argument: ''" TAIL,
		0
	);

	//+=====================================================================================================+
	//| TestBasic -e 1212 -e=1223 -e2323 -ee -e -e=-12 -e.                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-e", "1212", "-e=1223", "-e2323", "-ee", "-e", "-e=-12", "-e", NULL },
		"",
		"",
		"TestBasic: Option: '-e' Argument: '1212'" TAIL
		"TestBasic: Option: '-e' Argument: '1223'" TAIL
		"TestBasic: Option: '-e' Argument: '2323'" TAIL
		"TestBasic: Option: '-e' Argument: 'e'" TAIL
		"TestBasic: Option: '-e' Argument: ''" TAIL
		"TestBasic: Option: '-e' Argument: '-12'" TAIL
		"TestBasic: Option: '-e' Argument: ''" TAIL,
		0
	);
}

int main(void) {
	struct BifrostHeap Heap = { 0 };
	return (RunTest__(&Heap), BifrostMemFree(Heap.Ptr, Heap.Cap, 1, BIFROST_MEM_ZEROED), 0);
}
