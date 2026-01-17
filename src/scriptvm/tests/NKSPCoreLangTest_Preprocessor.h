/*
 * Copyright (c) 2019 - 2026 Christian Schoenebeck
 *
 * http://www.linuxsampler.org
 *
 * This file is part of LinuxSampler and released under the same terms.
 * See README file for details.
 */

// This file contains automated test cases against the preprocessor of the
// NKSP real-time instrument script engine.

#ifndef NKSP_CORE_LANG_TEST_PREPROCESSOR_H
#define NKSP_CORE_LANG_TEST_PREPROCESSOR_H

#include "NKSPTestSuite.h"

static void testPreproc() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: preprocessor statements\n";
    #endif

    runScript({
        .code = R"NKSP_CODE(
SET_CONDITION(foo)
SET_CONDITION(foo)

on init
end on
)NKSP_CODE",
        .expectParseWarning = true // redefinition of preprocessor condition
    });

    runScript({
        .code = R"NKSP_CODE(
SET_CONDITION(foo)

on init
  USE_CODE_IF(foo)
  exit(1)
  END_USE_CODE

  USE_CODE_IF_NOT(foo)
  exit(2)
  END_USE_CODE
end on
)NKSP_CODE",
        .expectIntExitResult = 1
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  USE_CODE_IF(foo)
  exit(1)
  END_USE_CODE

  USE_CODE_IF_NOT(foo)
  exit(2)
  END_USE_CODE
end on
)NKSP_CODE",
        .expectIntExitResult = 2
    });

    runScript({
        .code = R"NKSP_CODE(
SET_CONDITION(foo)

RESET_CONDITION(foo)

on init
  USE_CODE_IF(foo)
  exit(1)
  END_USE_CODE

  USE_CODE_IF_NOT(foo)
  exit(2)
  END_USE_CODE
end on
)NKSP_CODE",
        .expectIntExitResult = 2
    });

    // nested conditions ...

    runScript({
        .code = R"NKSP_CODE(
SET_CONDITION(foo)
SET_CONDITION(bar)

on init
  USE_CODE_IF(foo)
    USE_CODE_IF(bar)
      exit(1)
    END_USE_CODE
    USE_CODE_IF_NOT(bar)
      exit(2)
    END_USE_CODE
  END_USE_CODE
  exit(3)
end on
)NKSP_CODE",
        .expectIntExitResult = 1
    });

    runScript({
        .code = R"NKSP_CODE(
SET_CONDITION(foo)

on init
  USE_CODE_IF(foo)
    USE_CODE_IF(bar)
      exit(1)
    END_USE_CODE
    USE_CODE_IF_NOT(bar)
      exit(2)
    END_USE_CODE
  END_USE_CODE
  exit(3)
end on
)NKSP_CODE",
        .expectIntExitResult = 2
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  USE_CODE_IF(foo)
    USE_CODE_IF(bar)
      exit(1)
    END_USE_CODE
    USE_CODE_IF_NOT(bar)
      exit(2)
    END_USE_CODE
  END_USE_CODE
  exit(3)
end on
)NKSP_CODE",
        .expectIntExitResult = 3
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

#endif // NKSP_CORE_LANG_TEST_PREPROCESSOR_H
