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
	#define BIN "./Build/TestSubcommand.exe"
	#define TAIL "\r\n"
#else
	#define BIN "./Build/TestSubcommand"
	#define TAIL "\n"
#endif

static void RunTest__(struct BifrostHeap *Heap) {
	(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0,
		"+===============================================================================================================+\n"
		"| Running ApolloParseOpt() subcommand tests.                                                                    |\n"
		"+===============================================================================================================+\n"
	);

	//+=====================================================================================================+
	//| TestSubcommand commit --help.                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "Commit", "--help", NULL },
		"",
		"",
		"Commit: Option: '--help' Argument: ''" TAIL,
		0
	);

	//+=====================================================================================================+
	//| TestSubcommand commit --/help.                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "Commit", "--/help", NULL },
		"",
		"Commit: Missing command line arguments" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand --/.                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/", NULL },
		"",
		"TestSubcommand: Unrecognized option '--/'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| TestSubcommand -/.                                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-/", NULL },
		"",
		"TestSubcommand: Invalid option -- '/'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| TestSubcommand --.                                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", NULL },
		"",
		"TestSubcommand: Missing arguments" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand Commit --.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "Commit", "--", NULL },
		"",
		"Commit: Missing command line arguments" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand --never-matched=ersta.                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--never-matched", "ersta", NULL },
		"",
		"TestSubcommand: Unrecognized option '--never-matched'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| TestSubcommand --never-matched=ersta.                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n=ersta", NULL },
		"",
		"TestSubcommand: Invalid option -- 'n'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| TestSubcommand --never-matched.                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--never-matched", NULL },
		"",
		"TestSubcommand: Unrecognized option '--never-matched'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| TestSubcommand --never-matched.                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n", NULL },
		"",
		"TestSubcommand: Invalid option -- 'n'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| TestSubcommand --/never-matched.                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/never-matched", NULL },
		"",
		"TestSubcommand: Unrecognized option '--/never-matched'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| TestSubcommand --/never-matched.                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-/n", NULL },
		"",
		"TestSubcommand: Invalid option -- 'n'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| TestSubcommand --tower=sd.                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--tower=sd", NULL },
		"",
		"TestSubcommand: Unrecognized option '--tower'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| TestSubcommand --heling=s.                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--heling=s", NULL },
		"",
		"TestSubcommand: Unrecognized option '--heling'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| TestSubcommand -<UTF-8 CHARACTER>.                                                                  |
	//+=====================================================================================================+
	{
		struct TestUnicode { char **Inp; const char *Out; } Args[] = {
			{
				.Inp = (char *[]) { BIN, "-}", NULL },
				.Out = "TestSubcommand: Invalid option -- '}'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-€", NULL },
				.Out = "TestSubcommand: Invalid option -- '€'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-߿", NULL },
				.Out = "TestSubcommand: Invalid option -- '߿'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-ࠀ", NULL },
				.Out = "TestSubcommand: Invalid option -- 'ࠀ'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-က", NULL },
				.Out = "TestSubcommand: Invalid option -- 'က'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-쿿", NULL },
				.Out = "TestSubcommand: Invalid option -- '쿿'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-퀀", NULL },
				.Out = "TestSubcommand: Invalid option -- '퀀'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-ퟀ", NULL },
				.Out = "TestSubcommand: Invalid option -- 'ퟀ'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-\uE000", NULL },
				.Out = "TestSubcommand: Invalid option -- '\uE000'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-\uFFFF", NULL },
				.Out = "TestSubcommand: Invalid option -- '\uFFFF'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-𐀀", NULL },
				.Out = "TestSubcommand: Invalid option -- '𐀀'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-𘚟", NULL },
				.Out = "TestSubcommand: Invalid option -- '𘚟'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-■", NULL },
				.Out = "TestSubcommand: Invalid option -- '■'" TAIL,
			},
		};

		for (size_t Index = 0; Index < sizeof(Args) / sizeof(Args[0]); Index += 1) {
			BifrostTestBin(Heap, Args[Index].Inp, "", Args[Index].Out, "", 2);
		}
	}

	//+=====================================================================================================+
	//| TestSubcommand test_string --help -kppow -p12 -p 1445 -r=56675 -y=-23 --help peeking \              |
	//| --testing=1212 -kdp23 -- broken_symlink_copy.                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "-y=-23", "--help", "--testing=1212", "-kdp23", NULL },
		"",
		"TestSubcommand: Missing arguments" TAIL,
		"TestSubcommand: Option: '--help' Argument: ''" TAIL
		"TestSubcommand: Option: '-k' Argument: ''" TAIL
		"TestSubcommand: Option: '-p' Argument: 'pow'" TAIL
		"TestSubcommand: Option: '-p' Argument: '12'" TAIL
		"TestSubcommand: Option: '-p' Argument: '1445'" TAIL
		"TestSubcommand: Option: '-p' Argument: '56675'" TAIL
		"TestSubcommand: Option: '-y' Argument: '-23'" TAIL
		"TestSubcommand: Option: '--help' Argument: ''" TAIL
		"TestSubcommand: Option: '--testing' Argument: '1212'" TAIL
		"TestSubcommand: Option: '-k' Argument: ''" TAIL
		"TestSubcommand: Option: '-d' Argument: ''" TAIL
		"TestSubcommand: Option: '-p' Argument: '23'" TAIL,
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand --/help -/kppow -/p12 -p 1445 -/p=56675 -y=-23 --/help --testing=1212 -/kdp23.       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/help", "-/kppow", "-/p12", "-p", "1445", "-/p=56675", "-y=-23", "--/help", "--testing=1212", "-/kdp23", NULL },
		"",
		"TestSubcommand: Missing arguments" TAIL,
		"TestSubcommand: Option: '-p' Argument: '1445'" TAIL
		"TestSubcommand: Option: '-y' Argument: '-23'" TAIL
		"TestSubcommand: Option: '--testing' Argument: '1212'" TAIL,
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand -- --■.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "--■", NULL },
		"",
		"TestSubcommand: '--■' is not a built in program" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand -- --.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "--", NULL },
		"",
		"TestSubcommand: '--' is not a built in program" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand -- -.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "-", NULL },
		"",
		"TestSubcommand: '-' is not a built in program" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand -.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-", NULL },
		"",
		"TestSubcommand: '-' is not a built in program" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand Commit --help.                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "Commit", "--help", NULL },
		"",
		"",
		"Commit: Option: '--help' Argument: ''" TAIL,
		0
	);

	//+=====================================================================================================+
	//| TestSubcommand -- Commit --help.                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "Commit", "--help", NULL },
		"",
		"",
		"Commit: Option: '--help' Argument: ''" TAIL,
		0
	);

	//+=====================================================================================================+
	//| TestSubcommand --help Commit.                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", "Commit", NULL },
		"",
		"Commit: Missing command line arguments" TAIL,
		"TestSubcommand: Option: '--help' Argument: ''" TAIL,
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand --help -- Commit.                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", "--", "Commit", NULL },
		"",
		"Commit: Missing command line arguments" TAIL,
		"TestSubcommand: Option: '--help' Argument: ''" TAIL,
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand --help Commit --something.                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", "Commit", "--something", NULL },
		"",
		"",
		"TestSubcommand: Option: '--help' Argument: ''" TAIL
		"Commit: Option: '--something' Argument: ''" TAIL,
		0
	);

	//+=====================================================================================================+
	//| TestSubcommand --help -- Commit --something.                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", "--", "Commit", "--something", NULL },
		"",
		"",
		"TestSubcommand: Option: '--help' Argument: ''" TAIL
		"Commit: Option: '--something' Argument: ''" TAIL,
		0
	);

	//+=====================================================================================================+
	//| TestSubcommand -- --help -- Commit --something.                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "--help", "--", "Commit", "--something", NULL },
		"",
		"TestSubcommand: '--help' is not a built in program" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand -- Commit -- --help --something.                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "Commit", "--", "--help", "--something", NULL },
		"",
		"",
		"Commit: Argument [0]: '--help'" TAIL
		"Commit: Argument [1]: '--something'" TAIL,
		0
	);

	//+=====================================================================================================+
	//| TestSubcommand -- Commit -sh -- --help --something.                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "Commit", "-sh", "--", "--help", "--something", NULL },
		"",
		"",
		"Commit: Option: '-s' Argument: ''" TAIL
		"Commit: Option: '-h' Argument: ''" TAIL
		"Commit: Argument [0]: '--help'" TAIL
		"Commit: Argument [1]: '--something'" TAIL,
		0
	);

	//+=====================================================================================================+
	//| TestSubcommand.                                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, NULL },
		"",
		"TestSubcommand: Missing arguments" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand Commit sd -.                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "Commit", "sd", "-", NULL },
		"",
		"",
		"Commit: Argument [0]: 'sd'" TAIL
		"Commit: Argument [1]: '-'" TAIL,
		0
	);

	//+=====================================================================================================+
	//| TestSubcommand -- Commit sd -.                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "Commit", "sd", "-", NULL },
		"",
		"",
		"Commit: Argument [0]: 'sd'" TAIL
		"Commit: Argument [1]: '-'" TAIL,
		0
	);
}

int main(void) {
	struct BifrostHeap Heap = { 0 };
	return (RunTest__(&Heap), BifrostMemFree(Heap.Ptr, Heap.Cap, 1, BIFROST_MEM_ZEROED), 0);
}
