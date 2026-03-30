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
	#define BIN "./Build/TestSubcommand.exe"
	#define TAIL "\r\n"
#else
	#define BIN "./Build/TestSubcommand"
	#define TAIL "\n"
#endif

int main(void) {
	struct BifrostProcess Process = { 0 };

	//+=====================================================================================================+
	//| TestSubcommand commit --help.                                                                       |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " Commit --help",
		NULL,
		"Commit: Option: '--help' Argument: ''" TAIL,
		"",
		0
	);

	//+=====================================================================================================+
	//| TestSubcommand commit --/help.                                                                      |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " Commit --/help",
		NULL,
		"",
		"Commit: Missing command line arguments" TAIL,
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand --/.                                                                                 |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --/",
		NULL,
		"",
		"TestSubcommand: Unrecognized option '--/'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestSubcommand -/.                                                                                  |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " -/",
		NULL,
		"",
		"TestSubcommand: Invalid option -- '/'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestSubcommand --.                                                                                  |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --",
		NULL,
		"",
		"TestSubcommand: Missing arguments" TAIL,
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand Commit --.                                                                           |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " Commit --",
		NULL,
		"",
		"Commit: Missing command line arguments" TAIL,
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand --never-matched=ersta.                                                               |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --never-matched ersta",
		NULL,
		"",
		"TestSubcommand: Unrecognized option '--never-matched'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestSubcommand --never-matched=ersta.                                                               |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " -n=ersta",
		NULL,
		"",
		"TestSubcommand: Invalid option -- 'n'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestSubcommand --never-matched.                                                                     |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --never-matched",
		NULL,
		"",
		"TestSubcommand: Unrecognized option '--never-matched'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestSubcommand --never-matched.                                                                     |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " -n",
		NULL,
		"",
		"TestSubcommand: Invalid option -- 'n'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestSubcommand --/never-matched.                                                                    |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --/never-matched",
		NULL,
		"",
		"TestSubcommand: Unrecognized option '--/never-matched'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestSubcommand --/never-matched.                                                                    |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " -/n",
		NULL,
		"",
		"TestSubcommand: Invalid option -- 'n'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestSubcommand --tower=sd.                                                                          |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --tower=sd",
		NULL,
		"",
		"TestSubcommand: Unrecognized option '--tower'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestSubcommand --heling=s.                                                                          |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --heling=s",
		NULL,
		"",
		"TestSubcommand: Unrecognized option '--heling'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| TestSubcommand -<UTF-8 CHARACTER>.                                                                  |
	//+=====================================================================================================+
	{
		const char *Utf8Chars[] = { "}", "€", "߿", "ࠀ", "က", "쿿", "퀀", "ퟀ", "\uE000", "\uFFFF", "𐀀", "𘚟", "-■" };

		struct BifrostString String1 = { .Ptr = (char [128]) { 0 }, .Len = 0, .Cap = 128 };
		struct BifrostString String2 = { .Ptr = (char [128]) { 0 }, .Len = 0, .Cap = 128 };

		for (size_t Index = 0; Index < BIFROST_ARRLEN(Utf8Chars); Index += 1) {
			String1.Len = 0;
			(void)BifrostStringConcat(&String1, "%s -%s", BIN, Utf8Chars[Index]);

			const char *ErrFmt = (strcmp(Utf8Chars[Index], "-■") == 0) ? "TestSubcommand: Unrecognized option '-%s'" TAIL : "TestSubcommand: Invalid option -- '%s'" TAIL;

			String2.Len = 0;
			(void)BifrostStringConcat(&String2, ErrFmt, Utf8Chars[Index]);

			(void)BifrostExecTest(&Process, String1.Ptr, NULL, "", String2.Ptr, 2);
		}
	};

	//+=====================================================================================================+
	//| TestSubcommand test_string --help -kppow -p12 -p 1445 -r=56675 -y=-23 --help peeking \              |
	//| --testing=1212 -kdp23 -- broken_symlink_copy.                                                       |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --help -kppow -p12 -p 1445 -p=56675 -y=-23 --help --testing=1212 -kdp23",
		NULL,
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
		"TestSubcommand: Missing arguments" TAIL,
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand --/help -/kppow -/p12 -p 1445 -/p=56675 -y=-23 --/help --testing=1212 -/kdp23.       |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --/help -/kppow -/p12 -p 1445 -/p=56675 -y=-23 --/help --testing=1212 -/kdp23",
		NULL,
		"TestSubcommand: Option: '-p' Argument: '1445'" TAIL
		"TestSubcommand: Option: '-y' Argument: '-23'" TAIL
		"TestSubcommand: Option: '--testing' Argument: '1212'" TAIL,
		"TestSubcommand: Missing arguments" TAIL,
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand -- --■.                                                                              |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " -- --■",
		NULL,
		"",
		"TestSubcommand: '--■' is not a built in program" TAIL,
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand -- --.                                                                               |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " -- --",
		NULL,
		"",
		"TestSubcommand: '--' is not a built in program" TAIL,
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand -- -.                                                                                |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " -- -",
		NULL,
		"",
		"TestSubcommand: '-' is not a built in program" TAIL,
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand -.                                                                                   |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " -",
		NULL,
		"",
		"TestSubcommand: '-' is not a built in program" TAIL,
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand Commit --help.                                                                       |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " Commit --help",
		NULL,
		"Commit: Option: '--help' Argument: ''" TAIL,
		"",
		0
	);

	//+=====================================================================================================+
	//| TestSubcommand -- Commit --help.                                                                    |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " -- Commit --help",
		NULL,
		"Commit: Option: '--help' Argument: ''" TAIL,
		"",
		0
	);

	//+=====================================================================================================+
	//| TestSubcommand --help Commit.                                                                       |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --help Commit",
		NULL,
		"TestSubcommand: Option: '--help' Argument: ''" TAIL,
		"Commit: Missing command line arguments" TAIL,
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand --help -- Commit.                                                                    |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --help -- Commit",
		NULL,
		"TestSubcommand: Option: '--help' Argument: ''" TAIL,
		"Commit: Missing command line arguments" TAIL,
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand --help Commit --something.                                                           |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --help Commit --something",
		NULL,
		"TestSubcommand: Option: '--help' Argument: ''" TAIL
		"Commit: Option: '--something' Argument: ''" TAIL,
		"",
		0
	);

	//+=====================================================================================================+
	//| TestSubcommand --help -- Commit --something.                                                        |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " --help -- Commit --something",
		NULL,
		"TestSubcommand: Option: '--help' Argument: ''" TAIL
		"Commit: Option: '--something' Argument: ''" TAIL,
		"",
		0
	);

	//+=====================================================================================================+
	//| TestSubcommand -- --help -- Commit --something.                                                     |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " -- --help -- Commit --something",
		NULL,
		"",
		"TestSubcommand: '--help' is not a built in program" TAIL,
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand -- Commit -- --help --something.                                                     |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " -- Commit -- --help --something",
		NULL,
		"Commit: Argument [0]: '--help'" TAIL
		"Commit: Argument [1]: '--something'" TAIL,
		"",
		0
	);

	//+=====================================================================================================+
	//| TestSubcommand -- Commit -sh -- --help --something.                                                 |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " -- Commit -sh -- --help --something",
		NULL,
		"Commit: Option: '-s' Argument: ''" TAIL
		"Commit: Option: '-h' Argument: ''" TAIL
		"Commit: Argument [0]: '--help'" TAIL
		"Commit: Argument [1]: '--something'" TAIL,
		"",
		0
	);

	//+=====================================================================================================+
	//| TestSubcommand.                                                                                     |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN,
		NULL,
		"",
		"TestSubcommand: Missing arguments" TAIL,
		1
	);

	//+=====================================================================================================+
	//| TestSubcommand Commit sd -.                                                                         |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " Commit sd -",
		NULL,
		"Commit: Argument [0]: 'sd'" TAIL
		"Commit: Argument [1]: '-'" TAIL,
		"",
		0
	);

	//+=====================================================================================================+
	//| TestSubcommand -- Commit sd -.                                                                      |
	//+=====================================================================================================+
	(void)BifrostExecTest(
		&Process,
		BIN " -- Commit sd -",
		NULL,
		"Commit: Argument [0]: 'sd'" TAIL
		"Commit: Argument [1]: '-'" TAIL,
		"",
		0
	);

	BifrostFree(Process.StdErr.Ptr, Process.StdErr.Cap, sizeof(*Process.StdErr.Ptr), BIFROST_MEM_ERASE);
	BifrostFree(Process.StdOut.Ptr, Process.StdOut.Cap, sizeof(*Process.StdOut.Ptr), BIFROST_MEM_ERASE);

	return EXIT_SUCCESS;
}
