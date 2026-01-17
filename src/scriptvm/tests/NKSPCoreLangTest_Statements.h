/*
 * Copyright (c) 2019 - 2026 Christian Schoenebeck
 *
 * http://www.linuxsampler.org
 *
 * This file is part of LinuxSampler and released under the same terms.
 * See README file for details.
 */

// This file contains automated test cases against statements of the core
// language of the NKSP real-time instrument script engine.

#ifndef NKSP_CORE_LANG_TEST_STATEMENTS_H
#define NKSP_CORE_LANG_TEST_STATEMENTS_H

#include "NKSPTestSuite.h"

static void testSelectCase() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: select-case branches\n";
    #endif

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $a := 0

  select $a
    case 10
      exit(1)
  end select

  exit(0)
end on
)NKSP_CODE",
        .expectIntExitResult = 0
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $a := 10

  select $a
    case 10
      exit(1)
  end select

  exit(0)
end on
)NKSP_CODE",
        .expectIntExitResult = 1
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $a := 1

  select $a
    case 0
      exit(1)
    case 1
      exit(2)
    case 2 to 12
      exit(3)
    case 13 to 20
      exit(4)
  end select

  exit(0)
end on
)NKSP_CODE",
        .expectIntExitResult = 2
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $a := 9

  select $a
    case 0
      exit(1)
    case 1
      exit(2)
    case 2 to 12
      exit(3)
    case 13 to 20
      exit(4)
  end select

  exit(0)
end on
)NKSP_CODE",
        .expectIntExitResult = 3
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $a := 13

  select $a
    case 0
      exit(1)
    case 1
      exit(2)
    case 2 to 12
      exit(3)
    case 13 to 20
      exit(4)
  end select

  exit(0)
end on
)NKSP_CODE",
        .expectIntExitResult = 4
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $a := 20

  select $a
    case 0
      exit(1)
    case 1
      exit(2)
    case 2 to 12
      exit(3)
    case 13 to 20
      exit(4)
  end select

  exit(0)
end on
)NKSP_CODE",
        .expectIntExitResult = 4
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

static void testIfStatement() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: if statement\n";
    #endif

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $foo := 1
  if ($foo)
    exit(42)
  end if
end on
)NKSP_CODE",
        .expectIntExitResult = 42
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $foo := 0
  if ($foo)
    exit(42)
  end if
  exit(3)
end on
)NKSP_CODE",
        .expectIntExitResult = 3
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $foo := 1
  if ($foo)
    exit(42)
  else
    exit(3)
  end if
end on
)NKSP_CODE",
        .expectIntExitResult = 42
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $foo := 0
  if ($foo)
    exit(42)
  else
    exit(3)
  end if
end on
)NKSP_CODE",
        .expectIntExitResult = 3
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

static void testWhileStatement() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: while statement\n";
    #endif

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $foo := 100
  declare $i := 50
  while ($i)
      $foo := $foo + 1
      $i := $i - 1
  end while
  exit($foo)
end on
)NKSP_CODE",
        .expectIntExitResult = 150
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

#endif // NKSP_CORE_LANG_TEST_STATEMENTS_H
