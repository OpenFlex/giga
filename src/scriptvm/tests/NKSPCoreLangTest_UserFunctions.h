/*
 * Copyright (c) 2019 - 2026 Christian Schoenebeck
 *
 * http://www.linuxsampler.org
 *
 * This file is part of LinuxSampler and released under the same terms.
 * See README file for details.
 */

// This file contains automated test cases against user functions with the
// NKSP real-time instrument script engine.

#ifndef NKSP_CORE_LANG_TEST_USER_FUNCTIONS_H
#define NKSP_CORE_LANG_TEST_USER_FUNCTIONS_H

#include "NKSPTestSuite.h"

static void testUserFunctionsBasics() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: user functions basics\n";
    #endif

    // very simple user functions (without return value or arguments) ...

    runScript({
        .code = R"NKSP_CODE(
declare $foo

function doFoo
  $foo := 8
end function

on init
  call doFoo
  exit($foo)
end on
)NKSP_CODE",
        .expectIntExitResult = 8
    });

    runScript({
        .code = R"NKSP_CODE(
function doFoo
    call doFoo
end function

on init
  call doFoo
end on
)NKSP_CODE",
        .expectParseError = true // we don't allow any recursion of user defined functions (intentional by design)
    });

    runScript({
        .code = R"NKSP_CODE(
function doBar
    call doFoo
end function

function doFoo
    call doBar
end function

on init
  call doFoo
end on
)NKSP_CODE",
        .expectParseError = true // we don't allow any recursion of user defined functions (intentional by design)
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

static void testUserFunctionsIntReturnValue() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: user functions Int return value\n";
    #endif

    // user-functions with int return value ...

    runScript({
        .code = R"NKSP_CODE(
function myFn -> $res
  $res := 9
end function

on init
  exit(call myFn)
end on
)NKSP_CODE",
        .expectIntExitResult = 9
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn -> $res
end function

on init
  exit(call myFn)
end on
)NKSP_CODE",
        .expectIntExitResult = 0
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn -> $res
  $res := call myFn
end function

on init
  exit(call myFn)
end on
)NKSP_CODE",
        .expectParseError = true // we don't allow any recursion of user defined functions (intentional by design)
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn -> $res
  $res := 10
end function

on init
  declare $foo := call myFn
  exit($foo)
end on
)NKSP_CODE",
        .expectIntExitResult = 10
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res
  $res := 11
end function

function fnB -> $res
  $res := call fnA
end function

on init
  exit(call fnB)
end on
)NKSP_CODE",
        .expectIntExitResult = 11
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res
  $res := call fnB
end function

function fnB -> $res
  $res := call fnA
end function

on init
  exit(call fnB)
end on
)NKSP_CODE",
        .expectParseError = true // we don't allow any recursion of user defined functions (intentional by design)
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res
  $res := 12
end function

function fnB -> $res
  $res := call fnA
end function

function fnC -> $res
  $res := call fnB
end function

on init
  exit(call fnC)
end on
)NKSP_CODE",
        .expectIntExitResult = 12
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res
  $res := 13
end function

on init
  exit(call fnA + call fnA)
end on
)NKSP_CODE",
        .expectIntExitResult = 26
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res
  $res := 14
end function

on init
  declare $foo
  $foo := call fnA
  $foo := $foo + call fnA
  exit($foo)
end on
)NKSP_CODE",
        .expectIntExitResult = 28
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res
  $res := 15
end function

on init
  declare $foo
  $foo := call fnA
  inc($foo)
  $foo := $foo + call fnA
  exit($foo)
end on
)NKSP_CODE",
        .expectIntExitResult = 31
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res
  $res := 15
end function

on init
  declare $foo
  $foo := call fnA
  inc($foo)
  $foo := $foo + call fnA
  inc($foo)
  exit($foo)
end on
)NKSP_CODE",
        .expectIntExitResult = 32
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res
  $res := 16
end function

function fnB -> $res
  $res := call fnA
  inc($res)
  $res := $res + call fnA
end function

on init
  exit(call fnB)
end on
)NKSP_CODE",
        .expectIntExitResult = 33
    });

    runScript({
        .code = R"NKSP_CODE(
declare $i

function fnA -> $res
  inc($i)
  $res := $i
end function

function fnB -> $res
  $res := call fnA
  $res := $res + call fnA
end function

on init
  exit(call fnB)
end on
)NKSP_CODE",
        .expectIntExitResult = 3
    });

    runScript({
        .code = R"NKSP_CODE(
declare $i := 10

function fnA -> $res
  inc($i)
  $res := $i
end function

function fnB -> $res
  $res := call fnA
  $res := $res + call fnA
end function

on init
  exit(call fnB)
end on
)NKSP_CODE",
        .expectIntExitResult = 11 + 12
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res
  $res := 1
end function

on init
  call fnA := 2
end on
)NKSP_CODE",
        .expectParseError = true // illegal assignment to function call
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res
  $res := 2
end function

on init
  (call fnA) := 3
end on
)NKSP_CODE",
        .expectParseError = true // illegal assignment to function call
    });

    // while() loop evaluation on int return value ...

    runScript({
        .code = R"NKSP_CODE(
declare $i

function nonIdempotentFn -> $res
  inc($i)
  $res := $i < 10
end function

on init
  while (call nonIdempotentFn)
  end while
  exit($i)
end on
)NKSP_CODE",
        .expectIntExitResult = 10
    });

    // operator tests on int return value ...

    runScript({
        .code = R"NKSP_CODE(
function getEleven -> $res
  $res := 11
end function

on init
  exit(-call getEleven)
end on
)NKSP_CODE",
        .expectIntExitResult = -11
    });

    runScript({
        .code = R"NKSP_CODE(
function getMinusTwelve -> $res
  $res := -12
end function

on init
  exit(-call getMinusTwelve)
end on
)NKSP_CODE",
        .expectIntExitResult = 12
    });

    runScript({
        .code = R"NKSP_CODE(
function smallNumFn -> $res
  $res := 1
end function

function bigNumFn -> $res
  $res := 2
end function

on init
  exit(call smallNumFn < call bigNumFn)
end on
)NKSP_CODE",
        .expectBoolExitResult = true
    });

    runScript({
        .code = R"NKSP_CODE(
function smallNumFn -> $res
  $res := 1
end function

function bigNumFn -> $res
  $res := 2
end function

on init
  exit(call smallNumFn > call bigNumFn)
end on
)NKSP_CODE",
        .expectBoolExitResult = false
    });

    runScript({
        .code = R"NKSP_CODE(
function smallNumFn -> $res
  $res := 1
end function

function bigNumFn -> $res
  $res := 2
end function

on init
  exit(call smallNumFn = call bigNumFn)
end on
)NKSP_CODE",
        .expectBoolExitResult = false
    });

    runScript({
        .code = R"NKSP_CODE(
function smallNumFn -> $res
  $res := 1
end function

function bigNumFn -> $res
  $res := 2
end function

on init
  exit(call smallNumFn # call bigNumFn)
end on
)NKSP_CODE",
        .expectBoolExitResult = true
    });

    runScript({
        .code = R"NKSP_CODE(
function someNumFn -> $res
  $res := 2
end function

on init
  exit(!call someNumFn)
end on
)NKSP_CODE",
        .expectIntExitResult = 2,
        .expectExitResultFinal = true
    });

    runScript({
        .code = R"NKSP_CODE(
function someBoolFn -> $res
  $res := 0
end function

on init
  exit(not call someBoolFn)
end on
)NKSP_CODE",
        .expectBoolExitResult = true
    });

    runScript({
        .code = R"NKSP_CODE(
function someBoolFn -> $res
  $res := 1
end function

on init
  exit(not call someBoolFn)
end on
)NKSP_CODE",
        .expectBoolExitResult = false
    });

    runScript({
        .code = R"NKSP_CODE(
function someVal -> $res
  $res := -1
end function

on init
  exit(.not. call someVal)
end on
)NKSP_CODE",
        .expectIntExitResult = 0
    });

    runScript({
        .code = R"NKSP_CODE(
function someVal -> $res
  $res := 0
end function

on init
  exit(.not. call someVal)
end on
)NKSP_CODE",
        .expectIntExitResult = -1
    });

    runScript({
        .code = R"NKSP_CODE(
function someVal -> $res
  $res := 3
end function

on init
  exit(.not. call someVal)
end on
)NKSP_CODE",
        .expectIntExitResult = ssize_t(size_t(-1) << 2)
    });

    // initialization of int return value ...

    runScript({
        .code = R"NKSP_CODE(
function fooFn -> $res := 4
end function

on init
  exit(call fooFn)
end on
)NKSP_CODE",
        .expectIntExitResult = 4
    });

    runScript({
        .code = R"NKSP_CODE(
function fooFn -> $res := ( 4, 5 )
end function

on init
  exit(call fooFn)
end on
)NKSP_CODE",
        .expectParseError = true // attempted array-values assignment
    });

    runScript({
        .code = R"NKSP_CODE(
function fooFn -> $res := 5
  $res := 6
end function

on init
  exit(call fooFn)
end on
)NKSP_CODE",
        .expectIntExitResult = 6
    });

    // nested function calls ...

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res := 6
end function

function fnB -> $res := call fnA
end function

on init
  exit(call fnB)
end on
)NKSP_CODE",
        .expectIntExitResult = 6
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res := 7
end function

function fnB -> $res := call fnA
end function

function fnC -> $res := call fnB
end function

on init
  exit(call fnC)
end on
)NKSP_CODE",
        .expectIntExitResult = 7
    });

    // std unit tests ...

    runScript({
        .code = R"NKSP_CODE(
function fooFn -> $res := 7ms
end function

on init
  exit(call fooFn)
end on
)NKSP_CODE",
        .expectIntExitResult = 7,
        .expectExitResultUnitPrefix = { VM_MILLI },
        .expectExitResultUnit = VM_SECOND
    });

    runScript({
        .code = R"NKSP_CODE(
function fooFn -> $res := 8kHz
  $res := $res + 1kHz
end function

on init
  exit(call fooFn)
end on
)NKSP_CODE",
        .expectIntExitResult = 9,
        .expectExitResultUnitPrefix = { VM_KILO },
        .expectExitResultUnit = VM_HERTZ
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res := 9kHz
  $res := $res + 2kHz
end function

function fnB -> $res := call fnA
end function

on init
  exit(call fnB)
end on
)NKSP_CODE",
        .expectIntExitResult = 9 + 2,
        .expectExitResultUnitPrefix = { VM_KILO },
        .expectExitResultUnit = VM_HERTZ
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res := 12dB
  $res := $res + 3dB
end function

function fnB -> $res := call fnA
  $res := $res + 5dB
end function

function fnC -> $res := call fnB
  $res := $res + 9dB
end function

on init
  exit(call fnC)
end on
)NKSP_CODE",
        .expectIntExitResult = 12 + 3 + 5 + 9,
        .expectExitResultUnitPrefix = { VM_DECI },
        .expectExitResultUnit = VM_BEL
    });

    // returning 'final' int value ...

    runScript({
        .code = R"NKSP_CODE(
function fooFn -> $res := 21
end function

on init
  exit(call fooFn)
end on
)NKSP_CODE",
        .expectIntExitResult = 21,
        .expectExitResultFinal = false
    });

    runScript({
        .code = R"NKSP_CODE(
function fooFn -> $res := !22
end function

on init
  exit(call fooFn)
end on
)NKSP_CODE",
        .expectIntExitResult = 22,
        .expectExitResultFinal = true
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res := 23
end function

function fnB -> $res := call fnA
end function

function fnC -> $res := call fnB
end function

on init
  exit(call fnC)
end on
)NKSP_CODE",
        .expectIntExitResult = 23,
        .expectExitResultFinal = false
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res := !24
end function

function fnB -> $res := call fnA
end function

function fnC -> $res := call fnB
end function

on init
  exit(call fnC)
end on
)NKSP_CODE",
        .expectIntExitResult = 24,
        .expectExitResultFinal = true
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

static void testUserFunctionsRealReturnValue() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: user functions Real return value\n";
    #endif

    // user-functions with real return value ...

    runScript({
        .code = R"NKSP_CODE(
function myFn -> ~res
  ~res := 1.2
end function

on init
  exit(call myFn)
end on
)NKSP_CODE",
        .expectRealExitResult = 1.2
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn -> ~res
end function

on init
  exit(call myFn)
end on
)NKSP_CODE",
        .expectRealExitResult = 0.0
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ~res
  ~res := 1.3
end function

function fnB -> ~res
  ~res := call fnA
end function

on init
  exit(call fnB)
end on
)NKSP_CODE",
        .expectRealExitResult = 1.3
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ~res
  ~res := 1.4
end function

function fnB -> ~res
  ~res := call fnA
end function

function fnC -> ~res
  ~res := call fnB
end function

on init
  exit(call fnC)
end on
)NKSP_CODE",
        .expectRealExitResult = 1.4
    });

    runScript({
        .code = R"NKSP_CODE(
declare ~a

function fnA -> ~res
  ~a := ~a + 1.3
  ~res := ~a
end function

on init
  call fnA
  exit(call fnA)
end on
)NKSP_CODE",
        .expectRealExitResult = 2.6
    });

    runScript({
        .code = R"NKSP_CODE(
declare ~a

function fnA -> ~res
  ~a := ~a + 1.3
  ~res := ~a
end function

function fnB -> ~res
  ~res := call fnA
end function

on init
  call fnB
  exit(call fnB)
end on
)NKSP_CODE",
        .expectRealExitResult = 2.6
    });

    runScript({
        .code = R"NKSP_CODE(
declare ~a

function fnA -> ~res
  ~a := ~a + 1.3
  ~res := ~a
end function

function fnB -> ~res
  ~res := call fnA
  ~res := ~res + call fnA
end function

on init
  exit(call fnB)
end on
)NKSP_CODE",
        .expectRealExitResult = 3.9
    });

    runScript({
        .code = R"NKSP_CODE(
declare ~a

function fnA -> ~res
  ~a := ~a + 1.3
  ~res := ~a
end function

function fnB -> ~res
  ~res := call fnA
  ~res := ~res + 1.0
  ~res := ~res + call fnA
end function

on init
  exit(call fnB)
end on
)NKSP_CODE",
        .expectRealExitResult = 3.9 + 1.0
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ~res
  ~res := 1.0
end function

on init
  call fnA := 2.0
end on
)NKSP_CODE",
        .expectParseError = true // illegal assignment to function call
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ~res
  ~res := 1.1
end function

on init
  (call fnA) := 2.1
end on
)NKSP_CODE",
        .expectParseError = true // illegal assignment to function call
    });

    // nested function calls ...

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ~res := 4.1
end function

function fnB -> ~res := call fnA
end function

on init
  exit(call fnB)
end on
)NKSP_CODE",
        .expectRealExitResult = 4.1
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ~res := 4.2
end function

function fnB -> ~res := call fnA
end function

function fnC -> ~res := call fnB
end function

on init
  exit(call fnC)
end on
)NKSP_CODE",
        .expectRealExitResult = 4.2
    });

    // operator tests on real return value ...

    runScript({
        .code = R"NKSP_CODE(
function getSomeRealNum -> ~res
  ~res := 13.1
end function

on init
  exit(-call getSomeRealNum)
end on
)NKSP_CODE",
        .expectRealExitResult = -13.1
    });

    runScript({
        .code = R"NKSP_CODE(
function getSomeRealNum -> ~res
  ~res := -13.2
end function

on init
  exit(-call getSomeRealNum)
end on
)NKSP_CODE",
        .expectRealExitResult = 13.2
    });

    runScript({
        .code = R"NKSP_CODE(
function someNumFn -> ~res
  ~res := 3.1
end function

on init
  exit(!call someNumFn)
end on
)NKSP_CODE",
        .expectRealExitResult = 3.1,
        .expectExitResultFinal = true
    });

    // initialization of real return value ...

    runScript({
        .code = R"NKSP_CODE(
function fooFn -> ~res := 4.1
end function

on init
  exit(call fooFn)
end on
)NKSP_CODE",
        .expectRealExitResult = 4.1
    });

    runScript({
        .code = R"NKSP_CODE(
function fooFn -> ~res := ( 4.1, 2.0 )
end function

on init
  exit(call fooFn)
end on
)NKSP_CODE",
        .expectParseError = true // attempted array assignment
    });

    runScript({
        .code = R"NKSP_CODE(
function fooFn -> ~res := 5.2
  ~res := 6.1
end function

on init
  exit(call fooFn)
end on
)NKSP_CODE",
        .expectRealExitResult = 6.1
    });

    // std unit tests ...

    runScript({
        .code = R"NKSP_CODE(
function fooFn -> ~res := 7.5ms
end function

on init
  exit(call fooFn)
end on
)NKSP_CODE",
        .expectRealExitResult = 7.5,
        .expectExitResultUnitPrefix = { VM_MILLI },
        .expectExitResultUnit = VM_SECOND
    });

    runScript({
        .code = R"NKSP_CODE(
function fooFn -> ~res := 8.6kHz
  ~res := ~res + 1.2kHz
end function

on init
  exit(call fooFn)
end on
)NKSP_CODE",
        .expectRealExitResult = 8.6 + 1.2,
        .expectExitResultUnitPrefix = { VM_KILO },
        .expectExitResultUnit = VM_HERTZ
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ~res := 9.1kHz
  ~res := ~res + 2.5kHz
end function

function fnB -> ~res := call fnA
end function

on init
  exit(call fnB)
end on
)NKSP_CODE",
        .expectRealExitResult = 9.1 + 2.5,
        .expectExitResultUnitPrefix = { VM_KILO },
        .expectExitResultUnit = VM_HERTZ
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ~res := 12.8dB
  ~res := ~res + 3.2dB
end function

function fnB -> ~res := call fnA
  ~res := ~res + 5.24dB
end function

function fnC -> ~res := call fnB
  ~res := ~res + 9.6dB
end function

on init
  exit(call fnC)
end on
)NKSP_CODE",
        .expectRealExitResult = 12.8 + 3.2 + 5.24 + 9.6,
        .expectExitResultUnitPrefix = { VM_DECI },
        .expectExitResultUnit = VM_BEL
    });

    // returning 'final' real value ...

    runScript({
        .code = R"NKSP_CODE(
function fooFn -> ~res := 21.1
end function

on init
  exit(call fooFn)
end on
)NKSP_CODE",
        .expectRealExitResult = 21.1,
        .expectExitResultFinal = false
    });

    runScript({
        .code = R"NKSP_CODE(
function fooFn -> ~res := !21.2
end function

on init
  exit(call fooFn)
end on
)NKSP_CODE",
        .expectRealExitResult = 21.2,
        .expectExitResultFinal = true
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ~res := 23.1
end function

function fnB -> ~res := call fnA
end function

function fnC -> ~res := call fnB
end function

on init
  exit(call fnC)
end on
)NKSP_CODE",
        .expectRealExitResult = 23.1,
        .expectExitResultFinal = false
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ~res := !24.1
end function

function fnB -> ~res := call fnA
end function

function fnC -> ~res := call fnB
end function

on init
  exit(call fnC)
end on
)NKSP_CODE",
        .expectRealExitResult = 24.1,
        .expectExitResultFinal = true
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

static void testUserFunctionsIntArrayReturnValue() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: user functions int array return value\n";
    #endif

    // user-functions with int array return value ...

    runScript({
        .code = R"NKSP_CODE(
function myFn
end function

on init
  exit(call myFn[0])
end on
)NKSP_CODE",
        .expectParseError = true // function does not return an array
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn -> %res[1]
  %res[0] := 21
end function

on init
  exit(call myFn[1.0])
end on
)NKSP_CODE",
        .expectParseError = true // array index must be integer
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn -> %res[1]
  %res[0] := 21
end function

on init
  exit(call myFn[0s])
end on
)NKSP_CODE",
        .expectParseError = true // units not allowed as array index
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn -> %res[1]
  %res[0] := 21
end function

on init
  exit(call myFn[0])
end on
)NKSP_CODE",
        .expectIntExitResult = 21
    });

    runScript({
        .code = R"NKSP_CODE(
declare const ~sz := 1.0

function myFn -> %res[~sz]
  %res[0] := 21
end function

on init
  exit(call myFn[0])
end on
)NKSP_CODE",
        .expectParseError = true // array size must be int expression
    });

    runScript({
        .code = R"NKSP_CODE(
declare $sz := 1

function myFn -> %res[$sz]
  %res[0] := 21
end function

on init
  exit(call myFn[0])
end on
)NKSP_CODE",
            .expectParseError = true // array size must be const expression
    });

    runScript({
        .code = R"NKSP_CODE(
declare const $sz := 1

function myFn -> %res[$sz]
  %res[0] := 21
end function

on init
  exit(call myFn[0])
end on
)NKSP_CODE",
        .expectIntExitResult = 21
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn -> %res[2]
  %res[0] := 21
  %res[1] := 22
end function

on init
  exit(call myFn[0] + call myFn[1])
end on
)NKSP_CODE",
        .expectIntExitResult = 21 + 22
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn -> %res[3]
  %res[0] := 21
  %res[1] := 22
  %res[2] := 23
end function

on init
  exit(call myFn[0] + call myFn[1] + call myFn[2])
end on
)NKSP_CODE",
        .expectIntExitResult = 21 + 22 + 23
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> %res[1]
  %res[0] := 21
end function

function fnB -> %res[1]
  %res[0] := call fnA[0]
end function

on init
  exit(call fnB[0])
end on
)NKSP_CODE",
        .expectIntExitResult = 21
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> %res[2]
  %res[0] := 21
  %res[1] := 22
end function

function fnB -> %res[2]
  %res[0] := call fnA[0]
  %res[1] := call fnA[1]
end function

on init
  exit(call fnB[0] + call fnB[1])
end on
)NKSP_CODE",
        .expectIntExitResult = 21 + 22
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> %res[3]
  %res[0] := 21
  %res[1] := 22
  %res[2] := 23
end function

function fnB -> %res[3]
  %res[0] := call fnA[0]
  %res[1] := call fnA[1]
  %res[2] := call fnA[2]
end function

on init
  exit(call fnB[0] + call fnB[1] + call fnB[2])
end on
)NKSP_CODE",
        .expectIntExitResult = 21 + 22 + 23
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> %res[1]
  %res[0] := 25
end function

on init
  call fnA[0] := 1
end on
)NKSP_CODE",
        .expectParseError = true // illegal assignment to function call
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> %res[1]
  %res[0] := 26
end function

on init
  call fnA := 2
end on
)NKSP_CODE",
        .expectParseError = true // illegal assignment to function call
    });

    // initialization of int-array return value(s) ...

    runScript({
        .code = R"NKSP_CODE(
function fnA -> %res[1] := ( 3 )
end function

on init
  exit(call fnA[0])
end on
)NKSP_CODE",
        .expectIntExitResult = 3
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> %res[1] := ( 5, 6 )
end function

on init
  exit(call fnA[0])
end on
)NKSP_CODE",
        .expectParseError = true // assigned values count not matching array size
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> %res[3] := ( 1, 2, 3 )
end function

on init
  exit(call fnA[0] + call fnA[1] + call fnA[2])
end on
)NKSP_CODE",
        .expectIntExitResult = 1 + 2 + 3
    });

    // std unit tests (metric prefixes only supported for arrays) ...

    runScript({
        .code = R"NKSP_CODE(
function fnA -> %res[1] := ( 2mc )
end function

on init
  exit(call fnA[0])
end on
)NKSP_CODE",
        .expectIntExitResult = 2,
        .expectExitResultUnitPrefix = { VM_MILLI, VM_CENTI },
        .expectExitResultUnit = VM_NO_UNIT
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> %res[3] := ( 2mc, 5mc, 8mc )
end function

on init
  exit(call fnA[0] + call fnA[1] + call fnA[2])
end on
)NKSP_CODE",
        .expectIntExitResult = 2 + 5 + 8,
        .expectExitResultUnitPrefix = { VM_MILLI, VM_CENTI },
        .expectExitResultUnit = VM_NO_UNIT
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

static void testUserFunctionsRealArrayReturnValue() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: user functions real array return value\n";
    #endif

    // user-functions with real array return value ...

    runScript({
        .code = R"NKSP_CODE(
function myFn -> ?res[1]
  ?res[0] := 24.1
end function

on init
  exit(call myFn[0])
end on
)NKSP_CODE",
        .expectRealExitResult = 24.1
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn -> ?res[2]
  ?res[0] := 24.1
  ?res[1] := 24.2
end function

on init
  exit(call myFn[0] + call myFn[1])
end on
)NKSP_CODE",
        .expectRealExitResult = 24.1 + 24.2
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn -> ?res[3]
  ?res[0] := 24.1
  ?res[1] := 24.2
  ?res[2] := 24.3
end function

on init
  exit(call myFn[0] + call myFn[1] + call myFn[2])
end on
)NKSP_CODE",
        .expectRealExitResult = 24.1 + 24.2 + 24.3
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ?res[1]
  ?res[0] := 1.1
end function

function fnB -> ?res[1]
  ?res[0] := call fnA[0]
end function

on init
  exit(call fnB[0])
end on
)NKSP_CODE",
        .expectRealExitResult = 1.1
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ?res[2]
  ?res[0] := 1.1
  ?res[1] := 1.2
end function

function fnB -> ?res[2]
  ?res[0] := call fnA[0]
  ?res[1] := call fnA[1]
end function

on init
  exit(call fnB[0] + call fnB[1])
end on
)NKSP_CODE",
        .expectRealExitResult = 1.1 + 1.2
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ?res[3]
  ?res[0] := 1.1
  ?res[1] := 1.2
  ?res[2] := 1.3
end function

function fnB -> ?res[3]
  ?res[0] := call fnA[0]
  ?res[1] := call fnA[1]
  ?res[2] := call fnA[2]
end function

on init
  exit(call fnB[0] + call fnB[1] + call fnB[2])
end on
)NKSP_CODE",
        .expectRealExitResult = 1.1 + 1.2 + 1.3
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ?res[1]
  ?res[0] := 25.1
end function

on init
  call fnA[0] := 1.0
end on
)NKSP_CODE",
        .expectParseError = true // illegal assignment to function call
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ?res[1]
  ?res[0] := 25.2
end function

on init
  call fnA := 1.1
end on
)NKSP_CODE",
        .expectParseError = true // illegal assignment to function call
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

static void testUserFunctionsMetricUnitPrefixReturnValue() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: user functions metric unit prefix return value\n";
    #endif

    // functions returning metric unit prefix (without std unit type though) ...

    runScript({
        .code = R"NKSP_CODE(
function myFn -> $res
  $res := 50m
end function

on init
  exit(call myFn)
end on
)NKSP_CODE",
        .expectIntExitResult = 50,
        .expectExitResultUnitPrefix = { VM_MILLI },
        .expectExitResultUnit = VM_NO_UNIT,
    });

    runScript({
        .code = R"NKSP_CODE(
function intResFn -> $res
  $res := 501m
end function

on init
  exit("-> " & call intResFn)
end on
)NKSP_CODE",
        .expectStringExitResult = "-> 501m",
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn -> $res
  $res := 51mc
end function

on init
  exit(call myFn)
end on
)NKSP_CODE",
        .expectIntExitResult = 51,
        .expectExitResultUnitPrefix = { VM_MILLI, VM_CENTI },
        .expectExitResultUnit = VM_NO_UNIT,
    });

    runScript({
        .code = R"NKSP_CODE(
function intResFn -> $res
  $res := 502mc
end function

on init
  exit("-> " & call intResFn)
end on
)NKSP_CODE",
        .expectStringExitResult = "-> 502mc",
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res
  $res := 52m
end function

function fnB -> $res
  $res := call fnA
end function

on init
  exit(call fnB)
end on
)NKSP_CODE",
        .expectIntExitResult = 52,
        .expectExitResultUnitPrefix = { VM_MILLI },
        .expectExitResultUnit = VM_NO_UNIT,
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res
  $res := 53mc
end function

function fnB -> $res
  $res := call fnA
end function

on init
  exit(call fnB)
end on
)NKSP_CODE",
        .expectIntExitResult = 53,
        .expectExitResultUnitPrefix = { VM_MILLI, VM_CENTI },
        .expectExitResultUnit = VM_NO_UNIT,
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res
  $res := 54m
end function

function fnB -> $res
  $res := call fnA
end function

function fnC -> $res
  $res := call fnB
end function

on init
  exit(call fnC)
end on
)NKSP_CODE",
        .expectIntExitResult = 54,
        .expectExitResultUnitPrefix = { VM_MILLI },
        .expectExitResultUnit = VM_NO_UNIT,
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res
  $res := 55mc
end function

function fnB -> $res
  $res := call fnA
end function

function fnC -> $res
  $res := call fnB
end function

on init
  exit(call fnC)
end on
)NKSP_CODE",
        .expectIntExitResult = 55,
        .expectExitResultUnitPrefix = { VM_MILLI, VM_CENTI },
        .expectExitResultUnit = VM_NO_UNIT,
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res
end function

function fnB -> $res
  $res := call fnA
end function

function fnC -> $res
  $res := call fnB
end function

on init
  exit(call fnC)
end on
)NKSP_CODE",
        .expectIntExitResult = 0,
        .expectExitResultUnitPrefix = { VM_NO_PREFIX },
        .expectExitResultUnit = VM_NO_UNIT,
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res
end function

function fnB -> $res
  $res := call fnA
end function

function fnC -> $res
  $res := call fnB
end function

on init
  exit(call fnC + 1)
end on
)NKSP_CODE",
        .expectIntExitResult = 1,
        .expectExitResultUnitPrefix = { VM_NO_PREFIX },
        .expectExitResultUnit = VM_NO_UNIT,
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res
end function

function fnB -> $res
  $res := call fnA
end function

function fnC -> $res
  $res := call fnB
end function

on init
  exit("result -> " & call fnC + 1)
end on
)NKSP_CODE",
        .expectStringExitResult = "result -> 1",
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ~res
  ~res := 56.1m
end function

function fnB -> ~res
  ~res := call fnA
end function

function fnC -> ~res
  ~res := call fnB
end function

on init
  exit(call fnC)
end on
)NKSP_CODE",
        .expectRealExitResult = 56.1,
        .expectExitResultUnitPrefix = { VM_MILLI },
        .expectExitResultUnit = VM_NO_UNIT,
    });

    runScript({
        .code = R"NKSP_CODE(
function realResFn -> ~res
  ~res := 560.1m
end function

on init
  exit("-> " & call realResFn)
end on
)NKSP_CODE",
        .expectStringExitResult = "-> 560.1m",
    });

    runScript({
        .code = R"NKSP_CODE(
function realResFn -> ~res
  ~res := 560.2mc
end function

on init
  exit("-> " & call realResFn)
end on
)NKSP_CODE",
        .expectStringExitResult = "-> 560.2mc",
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ~res
  ~res := 56.2mc
end function

function fnB -> ~res
  ~res := call fnA
end function

function fnC -> ~res
  ~res := call fnB
end function

on init
  exit(call fnC)
end on
)NKSP_CODE",
        .expectRealExitResult = 56.2,
        .expectExitResultUnitPrefix = { VM_MILLI, VM_CENTI },
        .expectExitResultUnit = VM_NO_UNIT,
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ~res
end function

function fnB -> ~res
  ~res := call fnA
end function

function fnC -> ~res
  ~res := call fnB
end function

on init
  exit(call fnC)
end on
)NKSP_CODE",
        .expectRealExitResult = 0.0,
        .expectExitResultUnitPrefix = { VM_NO_PREFIX },
        .expectExitResultUnit = VM_NO_UNIT,
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ~res
end function

function fnB -> ~res
  ~res := call fnA
end function

function fnC -> ~res
  ~res := call fnB
end function

on init
  exit(call fnC + 1.0)
end on
)NKSP_CODE",
        .expectRealExitResult = 1.0,
        .expectExitResultUnitPrefix = { VM_NO_PREFIX },
        .expectExitResultUnit = VM_NO_UNIT,
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ~res
end function

function fnB -> ~res
  ~res := call fnA
end function

function fnC -> ~res
  ~res := call fnB
end function

on init
  exit("result -> " & call fnC + 1.2)
end on
)NKSP_CODE",
        .expectStringExitResult = "result -> 1.2",
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> %res[1]
  %res[0] := 57m
end function

on init
  exit(call fnA[0])
end on
)NKSP_CODE",
        .expectIntExitResult = 57,
        .expectExitResultUnitPrefix = { VM_MILLI },
        .expectExitResultUnit = VM_NO_UNIT,
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> %res[1]
  %res[0] := 58m
end function

function fnB -> %res[1]
  %res[0] := call fnA[0]
end function

on init
  exit(call fnB[0])
end on
)NKSP_CODE",
        .expectIntExitResult = 58,
        .expectExitResultUnitPrefix = { VM_MILLI },
        .expectExitResultUnit = VM_NO_UNIT,
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> %res[1]
  %res[0] := 59m
end function

function fnB -> %res[1]
  %res[0] := call fnA[0]
end function

function fnC -> %res[1]
  %res[0] := call fnB[0]
end function

on init
  exit(call fnC[0])
end on
)NKSP_CODE",
        .expectIntExitResult = 59,
        .expectExitResultUnitPrefix = { VM_MILLI },
        .expectExitResultUnit = VM_NO_UNIT,
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> %res[1]
  %res[0] := 60mc
end function

function fnB -> %res[1]
  %res[0] := call fnA[0]
end function

function fnC -> %res[1]
  %res[0] := call fnB[0]
end function

on init
  exit(call fnC[0])
end on
)NKSP_CODE",
        .expectIntExitResult = 60,
        .expectExitResultUnitPrefix = { VM_MILLI, VM_CENTI },
        .expectExitResultUnit = VM_NO_UNIT,
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ?res[1]
  ?res[0] := 61.1mc
end function

function fnB -> ?res[1]
  ?res[0] := call fnA[0]
end function

function fnC -> ?res[1]
  ?res[0] := call fnB[0]
end function

on init
  exit(call fnC[0])
end on
)NKSP_CODE",
        .expectRealExitResult = 61.1,
        .expectExitResultUnitPrefix = { VM_MILLI, VM_CENTI },
        .expectExitResultUnit = VM_NO_UNIT,
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> %res[3]
  %res[0] := 62mc
  %res[1] := 63mc
  %res[2] := 64mc
end function

function fnB -> %res[3]
  %res[0] := call fnA[0]
  %res[1] := call fnA[1]
  %res[2] := call fnA[2]
end function

function fnC -> %res[3]
  %res[0] := call fnA[0]
  %res[1] := call fnA[1]
  %res[2] := call fnA[2]
end function

on init
  exit(call fnC[0] + call fnC[1] + call fnC[2])
end on
)NKSP_CODE",
        .expectIntExitResult = 62 + 63 + 64,
        .expectExitResultUnitPrefix = { VM_MILLI, VM_CENTI },
        .expectExitResultUnit = VM_NO_UNIT,
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> %res[3]
  %res[0] := 65mc
  %res[1] := 66mc
  %res[2] := 67mc
end function

on init
  exit("-> " & call fnA[0] & " " & call fnA[1] & " " & call fnA[2])
end on
)NKSP_CODE",
        .expectStringExitResult = "-> 65mc 66mc 67mc"
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> %res[1]
end function

on init
  exit(call fnA[0])
end on
)NKSP_CODE",
        .expectIntExitResult = 0,
        .expectExitResultUnitPrefix = { VM_NO_PREFIX },
        .expectExitResultUnit = VM_NO_UNIT,
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> %res[3]
end function

on init
  exit(call fnA[0] + call fnA[1] + call fnA[2])
end on
)NKSP_CODE",
        .expectIntExitResult = 0,
        .expectExitResultUnitPrefix = { VM_NO_PREFIX },
        .expectExitResultUnit = VM_NO_UNIT,
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> %res[3]
end function

on init
  exit("-> " & call fnA[0] + call fnA[1] + call fnA[2] + 1)
end on
)NKSP_CODE",
        .expectStringExitResult = "-> 1",
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ?res[3]
  ?res[0] := 63.1mc
  ?res[1] := 64.2mc
  ?res[2] := 65.3mc
end function

function fnB -> ?res[3]
  ?res[0] := call fnA[0]
  ?res[1] := call fnA[1]
  ?res[2] := call fnA[2]
end function

function fnC -> ?res[3]
  ?res[0] := call fnA[0]
  ?res[1] := call fnA[1]
  ?res[2] := call fnA[2]
end function

on init
  exit(call fnC[0] + call fnC[1] + call fnC[2])
end on
)NKSP_CODE",
        .expectRealExitResult = 63.1 + 64.2 + 65.3,
        .expectExitResultUnitPrefix = { VM_MILLI, VM_CENTI },
        .expectExitResultUnit = VM_NO_UNIT,
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ?res[3]
  ?res[0] := 67.1mc
  ?res[1] := 67.2mc
  ?res[2] := 67.3mc
end function

on init
  exit("-> " & call fnA[0] & " " & call fnA[1] & " " & call fnA[2])
end on
)NKSP_CODE",
        .expectStringExitResult = "-> 67.1mc 67.2mc 67.3mc"
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ?res[1]
end function

on init
  exit(call fnA[0])
end on
)NKSP_CODE",
        .expectRealExitResult = 0.0,
        .expectExitResultUnitPrefix = { VM_NO_PREFIX },
        .expectExitResultUnit = VM_NO_UNIT,
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ?res[3]
end function

on init
  exit(call fnA[0] + call fnA[1] + call fnA[2])
end on
)NKSP_CODE",
        .expectRealExitResult = 0.0,
        .expectExitResultUnitPrefix = { VM_NO_PREFIX },
        .expectExitResultUnit = VM_NO_UNIT,
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ?res[3]
end function

on init
  exit("-> " & call fnA[0] + call fnA[1] + call fnA[2] + 1.7)
end on
)NKSP_CODE",
        .expectStringExitResult = "-> 1.7",
    });

    // initialization of real-array return value(s) ...

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ?res[1] := ( 4.2 )
end function

on init
  exit(call fnA[0])
end on
)NKSP_CODE",
        .expectRealExitResult = 4.2
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ?res[1] := ( 4.2, 8.2 )
end function

on init
  exit(call fnA[0])
end on
)NKSP_CODE",
        .expectParseError = true // assigned values count not matching array size
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ?res[3] := ( 1.23, 2.5, 3.94 )
end function

on init
  exit(call fnA[0] + call fnA[1] + call fnA[2])
end on
)NKSP_CODE",
        .expectRealExitResult = 1.23 + 2.5 + 3.94
    });

    // std unit tests (metric prefixes only supported for arrays) ...

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ?res[1] := ( 3.42mc )
end function

on init
  exit(call fnA[0])
end on
)NKSP_CODE",
        .expectRealExitResult = 3.42,
        .expectExitResultUnitPrefix = { VM_MILLI, VM_CENTI },
        .expectExitResultUnit = VM_NO_UNIT
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> ?res[3] := ( 2.1mc, 5.48mc, 8.6mc )
end function

on init
  exit(call fnA[0] + call fnA[1] + call fnA[2])
end on
)NKSP_CODE",
        .expectRealExitResult = 2.1 + 5.48 + 8.6,
        .expectExitResultUnitPrefix = { VM_MILLI, VM_CENTI },
        .expectExitResultUnit = VM_NO_UNIT
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

static void testUserFunctionsStringReturnValue() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: user functions String return value\n";
    #endif

    // functions returning String ...

    runScript({
        .code = R"NKSP_CODE(
function strFn -> @res
  @res := "foo"
end function

on init
  exit(call strFn)
end on
)NKSP_CODE",
        .expectStringExitResult = "foo",
    });

    runScript({
        .code = R"NKSP_CODE(
function strFnA -> @res
  @res := "foo2"
end function

function strFnB -> @res
  @res := call strFnA
end function

on init
  exit(call strFnB)
end on
)NKSP_CODE",
        .expectStringExitResult = "foo2",
    });

    runScript({
        .code = R"NKSP_CODE(
function strFnA -> @res
  @res := "foo3"
end function

function strFnB -> @res
  @res := call strFnA
end function

function strFnC -> @res
  @res := call strFnB
end function

on init
  exit(call strFnC)
end on
)NKSP_CODE",
        .expectStringExitResult = "foo3",
    });

    runScript({
        .code = R"NKSP_CODE(
function strFn -> @res
end function

on init
  exit(call strFn)
end on
)NKSP_CODE",
        .expectStringExitResult = "",
    });

    runScript({
        .code = R"NKSP_CODE(
function strFn -> @res
end function

on init
  exit("bar" & call strFn)
end on
)NKSP_CODE",
        .expectStringExitResult = "bar",
    });

    runScript({
        .code = R"NKSP_CODE(
function strFnA -> @res
end function

function strFnB -> @res
  @res := call strFnA
end function

on init
  exit("some" & call strFnB)
end on
)NKSP_CODE",
        .expectStringExitResult = "some",
    });

    runScript({
        .code = R"NKSP_CODE(
function strFnA -> @res
end function

function strFnB -> @res
  @res := call strFnA
end function

function strFnC -> @res
  @res := call strFnB
end function

on init
  exit("bla" & call strFnC)
end on
)NKSP_CODE",
        .expectStringExitResult = "bla",
    });

    runScript({
        .code = R"NKSP_CODE(
function strFn -> @res
  @res := "one"
  exit
  @res := "two"
end function

on init
  exit(call strFn)
end on
)NKSP_CODE",
        .expectStringExitResult = "one",
    });

    runScript({
        .code = R"NKSP_CODE(
function strFn -> @res
  @res := "num"
end function

on init
  exit(call strFn & "ber")
end on
)NKSP_CODE",
        .expectStringExitResult = "number",
    });

    runScript({
        .code = R"NKSP_CODE(
declare $i

function strFn -> @res
  inc($i)
  @res := "num" & $i
end function

on init
  exit(call strFn & " " & call strFn & " " & call strFn)
end on
)NKSP_CODE",
        .expectStringExitResult = "num1 num2 num3",
    });

    runScript({
        .code = R"NKSP_CODE(
declare $i

function strFnA -> @res
  inc($i)
  @res := "num" & $i
end function

function strFnB -> @res
  @res := call strFnA
end function

function strFnC -> @res
  @res := call strFnB
end function

on init
  exit(call strFnC & " " & call strFnC & " " & call strFnC)
end on
)NKSP_CODE",
        .expectStringExitResult = "num1 num2 num3",
    });

    // initialization of string return value ...

    runScript({
        .code = R"NKSP_CODE(
function strFn -> @res := "bar"
end function

on init
  exit(call strFn)
end on
)NKSP_CODE",
        .expectStringExitResult = "bar",
    });

    runScript({
        .code = R"NKSP_CODE(
function strFn -> @res := ( "bar", "bla" )
end function

on init
  exit(call strFn)
end on
)NKSP_CODE",
        .expectParseError = true // attempted array assignment
    });

    runScript({
        .code = R"NKSP_CODE(
function strFn -> @res := "one"
  @res := @res & ",two"
end function

on init
  exit(call strFn)
end on
)NKSP_CODE",
        .expectStringExitResult = "one,two",
    });

    runScript({
        .code = R"NKSP_CODE(
function strFnA -> @res := "one"
  @res := @res & ",two"
end function

function strFnB -> @res := call strFnA
  @res := @res & ",three"
end function

on init
  exit(call strFnB)
end on
)NKSP_CODE",
        .expectStringExitResult = "one,two,three",
    });

    runScript({
        .code = R"NKSP_CODE(
function strFnA -> @res := "one"
  @res := @res & ",two"
end function

function strFnB -> @res := call strFnA
  @res := @res & ",three"
end function

function strFnC -> @res := call strFnB
  @res := @res & ",four"
end function

on init
  exit(call strFnC)
end on
)NKSP_CODE",
        .expectStringExitResult = "one,two,three,four",
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

static void testUserFunctionsArgsBasic() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: user functions arguments basics\n";
    #endif

    runScript({
        .code = R"NKSP_CODE(
declare $res

function fooFn()
  $res := 100
end function

on init
  call fooFn()
  exit($res)
end on
)NKSP_CODE",
        .expectIntExitResult = 100
    });

    // integer arguments ...

    runScript({
        .code = R"NKSP_CODE(
declare $res

function fooFn($i)
  $res := $i
end function

on init
  call fooFn(101)
  exit($res)
end on
)NKSP_CODE",
        .expectIntExitResult = 101
    });

    runScript({
        .code = R"NKSP_CODE(
function fooFn($i) -> $res
  $res := $i
end function

on init
  exit(call fooFn(102))
end on
)NKSP_CODE",
        .expectIntExitResult = 102
    });

    runScript({
        .code = R"NKSP_CODE(
function fooFn($i, $i) -> $res
end function

on init
  exit(call fooFn(103, 104))
end on
)NKSP_CODE",
        .expectParseError = true // redeclaration of function parameter
    });

    runScript({
        .code = R"NKSP_CODE(
function fooFn($i) -> $i
end function

on init
  exit(call fooFn(104))
end on
)NKSP_CODE",
        .expectParseError = true // redeclaration of function parameter
    });

    runScript({
        .code = R"NKSP_CODE(
function fooFn($a, $b) -> $res
  $res := $a + $b
end function

on init
  exit(call fooFn(104, 105))
end on
)NKSP_CODE",
        .expectIntExitResult = 104 + 105
    });

    runScript({
        .code = R"NKSP_CODE(
function fooFn($a, $b, $c) -> $res
  $res := $a + $b + $c
end function

on init
  exit(call fooFn(106, 107, 108))
end on
)NKSP_CODE",
        .expectIntExitResult = 106 + 107 + 108
    });

    runScript({
        .code = R"NKSP_CODE(
function fooFn($a, $b, $c) -> $res
end function

on init
  exit(call fooFn(109))
end on
)NKSP_CODE",
        .expectParseError = true // too few arguments provided
    });

    runScript({
        .code = R"NKSP_CODE(
function fooFn($a, $b, $c) -> $res
end function

on init
  exit(call fooFn(109, 110))
end on
)NKSP_CODE",
        .expectParseError = true // too few arguments provided
    });

    runScript({
        .code = R"NKSP_CODE(
function fooFn($a, $b, $c) -> $res
end function

on init
  exit(call fooFn(109, 110, 111, 112))
end on
)NKSP_CODE",
        .expectParseError = true // too many arguments provided
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res
  $res := 103
end function

function fnB($i) -> $res
  $res := $i
end function

on init
  exit( call fnB( call fnA ) )
end on
)NKSP_CODE",
        .expectIntExitResult = 103
    });

    // expected function call times ...

    runScript({
        .code = R"NKSP_CODE(
declare $fnACalls

function fnA -> $res
  inc($fnACalls)
end function

function fnB($i) -> $res
  $res := $i
end function

on init
  exit( $fnACalls + call fnB( call fnA ) )
end on
)NKSP_CODE",
        .expectIntExitResult = 1
    });

    runScript({
        .code = R"NKSP_CODE(
declare $fnACalls

function fnA -> $res
  inc($fnACalls)
end function

function fnB($a, $b) -> $res
  $res := $a + $b
end function

on init
  exit( $fnACalls + call fnB( call fnA, call fnA ) )
end on
)NKSP_CODE",
        .expectIntExitResult = 2
    });

    runScript({
        .code = R"NKSP_CODE(
declare $fnACalls

function fnA -> $res
  inc($fnACalls)
end function

function fnB($i) -> $res
  $res := $i
end function

on init
  exit( $fnACalls + call fnB( call fnB( call fnA ) ) )
end on
)NKSP_CODE",
        .expectIntExitResult = 1
    });

    runScript({
        .code = R"NKSP_CODE(
declare $fnACalls

function fnA -> $res
  inc($fnACalls)
end function

function fnB($a, $b) -> $res
  $res := $a + $b
end function

function fnC($i) -> $res
  $res := $i
end function

on init
  exit( $fnACalls + call fnC( call fnB( call fnA, call fnA ) ) )
end on
)NKSP_CODE",
        .expectIntExitResult = 2
    });

    runScript({
        .code = R"NKSP_CODE(
declare $fnACalls

function fnA -> $res
  inc($fnACalls)
end function

function fnB($a, $b, $c) -> $res
  $res := $a + $b + $c
end function

function fnC($i) -> $res
  $res := $i
end function

on init
  exit( $fnACalls + call fnC( call fnB( call fnA, call fnA, call fnA ) ) )
end on
)NKSP_CODE",
        .expectIntExitResult = 3
    });

    runScript({
        .code = R"NKSP_CODE(
declare $fnACalls

function fnA -> $res
  inc($fnACalls)
end function

function fnB($a, $b, $c) -> $res
  $res := $a + $b + $c
end function

on init
  exit( $fnACalls + call fnB( call fnA, call fnA, call fnA ) )
end on
)NKSP_CODE",
        .expectIntExitResult = 3
    });

    // real number arguments ...

    runScript({
        .code = R"NKSP_CODE(
declare ~res

function fooFn(~f)
  ~res := ~f
end function

on init
  call fooFn(201.2)
  exit(~res)
end on
)NKSP_CODE",
        .expectRealExitResult = 201.2
    });

    runScript({
        .code = R"NKSP_CODE(
function fooFn(~f) -> ~res
  ~res := ~f
end function

on init
  exit( call fooFn(201.3) )
end on
)NKSP_CODE",
        .expectRealExitResult = 201.3
    });

    runScript({
        .code = R"NKSP_CODE(
function fooFn(~f, ~f) -> ~res
end function

on init
  exit( call fooFn(201.4, 201.5) )
end on
)NKSP_CODE",
        .expectParseError = true // redeclaration of function argument
    });

    runScript({
        .code = R"NKSP_CODE(
function fooFn(~res) -> ~res
end function

on init
  exit( call fooFn(201.6) )
end on
)NKSP_CODE",
        .expectParseError = true // redeclaration of function argument
    });

    runScript({
        .code = R"NKSP_CODE(
function fooFn(~a, ~b) -> ~res
  ~res := ~a + ~b
end function

on init
  exit(call fooFn(202.1, 202.2))
end on
)NKSP_CODE",
        .expectRealExitResult = 202.1 + 202.2
    });

    runScript({
        .code = R"NKSP_CODE(
function fooFn(~a, ~b, ~c) -> ~res
  ~res := ~a + ~b + ~c
end function

on init
  exit( call fooFn(203.1, 204.2, 205.3) )
end on
)NKSP_CODE",
        .expectRealExitResult = 203.1 + 204.2 + 205.3
    });

    runScript({
        .code = R"NKSP_CODE(
function fooFn(~a, ~b) -> ~res
end function

on init
  exit( call fooFn(203.0) )
end on
)NKSP_CODE",
        .expectParseError = true // too few arguments provided
    });

    runScript({
        .code = R"NKSP_CODE(
function fooFn(~a, ~b) -> ~res
end function

on init
  exit( call fooFn(203.0, 204.0, 205.0) )
end on
)NKSP_CODE",
        .expectParseError = true // too many arguments provided
    });

    // string arguments ...

    runScript({
        .code = R"NKSP_CODE(
declare @res

function strFn(@s)
  @res := @s
end function

on init
  call strFn("foo")
  exit(@res)
end on
)NKSP_CODE",
        .expectStringExitResult = "foo"
    });

    runScript({
        .code = R"NKSP_CODE(
function strFn(@s) -> @res
  @res := @s
end function

on init
  exit( call strFn("bar") )
end on
)NKSP_CODE",
        .expectStringExitResult = "bar"
    });

    runScript({
        .code = R"NKSP_CODE(
function strFn(@a, @b) -> @res
  @res := @a & " and " & @b
end function

on init
  exit( call strFn("one", "two") )
end on
)NKSP_CODE",
        .expectStringExitResult = "one and two"
    });

    runScript({
        .code = R"NKSP_CODE(
function strFn(@a, @b, @c) -> @res
  @res := @a & " and " & @b & " and " & @c
end function

on init
  exit( call strFn("one", "two", "three") )
end on
)NKSP_CODE",
        .expectStringExitResult = "one and two and three"
    });

    // mixed argument types ...

    runScript({
        .code = R"NKSP_CODE(
function mixedFn($a, @b, ~c) -> @res
  @res := $a & " " & @b & " " & ~c
end function

on init
  exit( call mixedFn(45, "bla", 78.1) )
end on
)NKSP_CODE",
        .expectStringExitResult = "45 bla 78.1"
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

static void testUserFunctionsArgsInit() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: user functions arguments initialization\n";
    #endif

    // integer arguments ...

    runScript({
        .code = R"NKSP_CODE(
function myFn($i := 301) -> $res
  $res := $i
end function

on init
  exit(call myFn())
end on
)NKSP_CODE",
        .expectIntExitResult = 301
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($i := 302) -> $res
  $res := $i
end function

on init
  exit(call myFn(303))
end on
)NKSP_CODE",
        .expectIntExitResult = 303
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 1, $b) -> $res
end function

on init
  exit(call myFn(1, 2))
end on
)NKSP_CODE",
        .expectParseError = true // missing default value for function argument
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 1, $b := 2, $c) -> $res
end function

on init
  exit(call myFn(1, 2, 3))
end on
)NKSP_CODE",
        .expectParseError = true // missing default value for function argument
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a, $b := 2, $c) -> $res
end function

on init
  exit(call myFn(1, 2, 3))
end on
)NKSP_CODE",
        .expectParseError = true // missing default value for function argument
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a, $b := 2, $c := 3) -> $res
end function

on init
  exit(call myFn(1, 2, 3))
end on
)NKSP_CODE",
        .expectParseError = false // OK: optional arguments are defined last in the argument list
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a, $b, $c := 3) -> $res
end function

on init
  exit(call myFn(1, 2, 3))
end on
)NKSP_CODE",
        .expectParseError = false // OK: optional argument defined last in the argument list
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 1, $b, $c := 3) -> $res
end function

on init
  exit(call myFn(1, 2, 3))
end on
)NKSP_CODE",
        .expectParseError = true // missing default value for function argument
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 305, $b := 306) -> $res := 1
  $res := $res + $a + $b
end function

on init
  exit(call myFn)
end on
)NKSP_CODE",
        .expectIntExitResult = 1 + 305 + 306
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 305, $b := 306) -> $res
  $res := $res + $a + $b
end function

on init
  exit(call myFn)
end on
)NKSP_CODE",
        .expectIntExitResult = 0 + 305 + 306
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 307, $b := 308) -> $res := 2
  $res := $res + $a + $b
end function

on init
  exit(call myFn(309))
end on
)NKSP_CODE",
        .expectIntExitResult = 2 + 309 + 308
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 307, $b := 308) -> $res
  $res := $res + $a + $b
end function

on init
  exit(call myFn(309))
end on
)NKSP_CODE",
        .expectIntExitResult = 0 + 309 + 308
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 310, $b := 311) -> $res := 3
  $res := $res + $a + $b
end function

on init
  exit(call myFn(312, 313))
end on
)NKSP_CODE",
        .expectIntExitResult = 3 + 312 + 313
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 310, $b := 311) -> $res
  $res := $res + $a + $b
end function

on init
  exit(call myFn(312, 313))
end on
)NKSP_CODE",
        .expectIntExitResult = 0 + 312 + 313
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 314, $b := 315, $c := 316) -> $res := 4
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn())
end on
)NKSP_CODE",
        .expectIntExitResult = 4 + 314 + 315 + 316
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 314, $b := 315, $c := 316) -> $res
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn())
end on
)NKSP_CODE",
        .expectIntExitResult = 0 + 314 + 315 + 316
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 314, $b := 315, $c := 316) -> $res := 5
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn(317))
end on
)NKSP_CODE",
        .expectIntExitResult = 5 + 317 + 315 + 316
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 314, $b := 315, $c := 316) -> $res
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn(317))
end on
)NKSP_CODE",
        .expectIntExitResult = 0 + 317 + 315 + 316
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 314, $b := 315, $c := 316) -> $res := 6
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn(317, 318))
end on
)NKSP_CODE",
        .expectIntExitResult = 6 + 317 + 318 + 316
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 314, $b := 315, $c := 316) -> $res
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn(317, 318))
end on
)NKSP_CODE",
        .expectIntExitResult = 0 + 317 + 318 + 316
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 314, $b := 315, $c := 316) -> $res := 7
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn(317, 318, 319))
end on
)NKSP_CODE",
        .expectIntExitResult = 7 + 317 + 318 + 319
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 314, $b := 315, $c := 316) -> $res
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn(317, 318, 319))
end on
)NKSP_CODE",
        .expectIntExitResult = 0 + 317 + 318 + 319
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a, $b := 315, $c := 316) -> $res
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn(501))
end on
)NKSP_CODE",
        .expectIntExitResult = 0 + 501 + 315 + 316
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a, $b := 315, $c := 316) -> $res := 8
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn(501))
end on
)NKSP_CODE",
        .expectIntExitResult = 8 + 501 + 315 + 316
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a, $b := 315, $c := 316) -> $res
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn(501, 502))
end on
)NKSP_CODE",
        .expectIntExitResult = 0 + 501 + 502 + 316
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a, $b := 315, $c := 316) -> $res := 9
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn(501, 502))
end on
)NKSP_CODE",
        .expectIntExitResult = 9 + 501 + 502 + 316
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a, $b := 315, $c := 316) -> $res
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn(501, 502, 503))
end on
)NKSP_CODE",
        .expectIntExitResult = 0 + 501 + 502 + 503
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a, $b := 315, $c := 316) -> $res := 10
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn(501, 502, 503))
end on
)NKSP_CODE",
        .expectIntExitResult = 10 + 501 + 502 + 503
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a, $b, $c := 316) -> $res
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn(501, 502))
end on
)NKSP_CODE",
        .expectIntExitResult = 0 + 501 + 502 + 316
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a, $b, $c := 316) -> $res := 11
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn(501, 502))
end on
)NKSP_CODE",
        .expectIntExitResult = 11 + 501 + 502 + 316
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a, $b, $c := 316) -> $res
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn(501, 502, 503))
end on
)NKSP_CODE",
        .expectIntExitResult = 0 + 501 + 502 + 503
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a, $b, $c := 316) -> $res := 12
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn(501, 502, 503))
end on
)NKSP_CODE",
        .expectIntExitResult = 12 + 501 + 502 + 503
    });

    // nested function calls ...

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res := 20
end function

function fnB($i := call fnA) -> $res
  $res := $i
end function

on init
  exit(call fnB())
end on
)NKSP_CODE",
        .expectIntExitResult = 20
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res := 20
end function

function fnB($i := call fnA) -> $res
  $res := $i
end function

on init
  exit(call fnB(100))
end on
)NKSP_CODE",
        .expectIntExitResult = 100
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res := 21
end function

function fnB($i := call fnA) -> $res
  $res := $i
end function

function fnC($i := call fnB) -> $res
  $res := $i
end function

on init
  exit(call fnC())
end on
)NKSP_CODE",
        .expectIntExitResult = 21
    });

    runScript({
        .code = R"NKSP_CODE(
function fnA -> $res := 21
end function

function fnB($i := call fnA) -> $res
  $res := $i
end function

function fnC($i := call fnB) -> $res
  $res := $i
end function

on init
  exit(call fnC(101))
end on
)NKSP_CODE",
        .expectIntExitResult = 101
    });

    // real numbers arguments ...

    runScript({
        .code = R"NKSP_CODE(
function myFn(~a := 1.1) -> ~res
  ~res := ~res + ~a
end function

on init
  exit(call myFn)
end on
)NKSP_CODE",
        .expectRealExitResult = 0.0 + 1.1
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn(~a := 1.1) -> ~res := 10.1
  ~res := ~res + ~a
end function

on init
  exit(call myFn)
end on
)NKSP_CODE",
        .expectRealExitResult = 10.1 + 1.1
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn(~a := 1.1) -> ~res
  ~res := ~res + ~a
end function

on init
  exit(call myFn(2.1))
end on
)NKSP_CODE",
        .expectRealExitResult = 0.0 + 2.1
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn(~a := 1.1) -> ~res := 10.2
  ~res := ~res + ~a
end function

on init
  exit(call myFn(2.1))
end on
)NKSP_CODE",
        .expectRealExitResult = 10.2 + 2.1
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn(~a := 1.1, ~b := 2.1, ~c := 3.1) -> ~res
  ~res := ~res + ~a + ~b + ~c
end function

on init
  exit(call myFn())
end on
)NKSP_CODE",
        .expectRealExitResult = 0.0 + 1.1 + 2.1 + 3.1
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn(~a := 1.1, ~b := 2.1, ~c := 3.1) -> ~res := 10.1
  ~res := ~res + ~a + ~b + ~c
end function

on init
  exit(call myFn())
end on
)NKSP_CODE",
        .expectRealExitResult = 10.1 + 1.1 + 2.1 + 3.1
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn(~a := 1.1, ~b := 2.1, ~c := 3.1) -> ~res
  ~res := ~res + ~a + ~b + ~c
end function

on init
  exit(call myFn(20.4))
end on
)NKSP_CODE",
        .expectRealExitResult = 0.0 + 20.4 + 2.1 + 3.1
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn(~a := 1.1, ~b := 2.1, ~c := 3.1) -> ~res := 10.2
  ~res := ~res + ~a + ~b + ~c
end function

on init
  exit(call myFn(20.4))
end on
)NKSP_CODE",
        .expectRealExitResult = 10.2 + 20.4 + 2.1 + 3.1
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn(~a := 1.1, ~b := 2.1, ~c := 3.1) -> ~res
  ~res := ~res + ~a + ~b + ~c
end function

on init
  exit(call myFn(20.4, 21.5))
end on
)NKSP_CODE",
        .expectRealExitResult = 0.0 + 20.4 + 21.5 + 3.1
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn(~a := 1.1, ~b := 2.1, ~c := 3.1) -> ~res := 10.3
  ~res := ~res + ~a + ~b + ~c
end function

on init
  exit(call myFn(20.4, 21.5))
end on
)NKSP_CODE",
        .expectRealExitResult = 10.3 + 20.4 + 21.5 + 3.1
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn(~a := 1.1, ~b := 2.1, ~c := 3.1) -> ~res
  ~res := ~res + ~a + ~b + ~c
end function

on init
  exit(call myFn(20.4, 21.5, 22.6))
end on
)NKSP_CODE",
        .expectRealExitResult = 0.0 + 20.4 + 21.5 + 22.6
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn(~a := 1.1, ~b := 2.1, ~c := 3.1) -> ~res := 10.4
  ~res := ~res + ~a + ~b + ~c
end function

on init
  exit(call myFn(20.4, 21.5, 22.6))
end on
)NKSP_CODE",
        .expectRealExitResult = 10.4 + 20.4 + 21.5 + 22.6
    });

    // string arguments ...

    runScript({
        .code = R"NKSP_CODE(
function myFn(@a := "aa") -> @res
  @res := @res & "," & @a
end function

on init
  exit(call myFn)
end on
)NKSP_CODE",
        .expectStringExitResult = ",aa"
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn(@a := "aa") -> @res := "xx"
  @res := @res & "," & @a
end function

on init
  exit(call myFn)
end on
)NKSP_CODE",
        .expectStringExitResult = "xx,aa"
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn(@a := "aa") -> @res
  @res := @res & "," & @a
end function

on init
  exit(call myFn("foo"))
end on
)NKSP_CODE",
        .expectStringExitResult = ",foo"
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn(@a := "aa") -> @res := "xx"
  @res := @res & "," & @a
end function

on init
  exit(call myFn("foo"))
end on
)NKSP_CODE",
        .expectStringExitResult = "xx,foo"
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn(@a := "aa", @b := "bbb", @c := "ccc") -> @res
  @res := @res & "," & @a & "," & @b & "," & @c
end function

on init
  exit(call myFn())
end on
)NKSP_CODE",
        .expectStringExitResult = ",aa,bbb,ccc"
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn(@a := "aa", @b := "bbb", @c := "ccc") -> @res := "xxx"
  @res := @res & "," & @a & "," & @b & "," & @c
end function

on init
  exit(call myFn())
end on
)NKSP_CODE",
        .expectStringExitResult = "xxx,aa,bbb,ccc"
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn(@a := "aa", @b := "bbb", @c := "ccc") -> @res
  @res := @res & "," & @a & "," & @b & "," & @c
end function

on init
  exit(call myFn("foo"))
end on
)NKSP_CODE",
        .expectStringExitResult = ",foo,bbb,ccc"
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn(@a := "aa", @b := "bbb", @c := "ccc") -> @res := "xxx"
  @res := @res & "," & @a & "," & @b & "," & @c
end function

on init
  exit(call myFn("foo"))
end on
)NKSP_CODE",
        .expectStringExitResult = "xxx,foo,bbb,ccc"
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn(@a := "aa", @b := "bbb", @c := "ccc") -> @res
  @res := @res & "," & @a & "," & @b & "," & @c
end function

on init
  exit(call myFn("foo", "bar"))
end on
)NKSP_CODE",
        .expectStringExitResult = ",foo,bar,ccc"
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn(@a := "aa", @b := "bbb", @c := "ccc") -> @res := "xxx"
  @res := @res & "," & @a & "," & @b & "," & @c
end function

on init
  exit(call myFn("foo", "bar"))
end on
)NKSP_CODE",
        .expectStringExitResult = "xxx,foo,bar,ccc"
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn(@a := "aa", @b := "bbb", @c := "ccc") -> @res
  @res := @res & "," & @a & "," & @b & "," & @c
end function

on init
  exit(call myFn("foo", "bar", "thing"))
end on
)NKSP_CODE",
        .expectStringExitResult = ",foo,bar,thing"
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn(@a := "aa", @b := "bbb", @c := "ccc") -> @res := "xxx"
  @res := @res & "," & @a & "," & @b & "," & @c
end function

on init
  exit(call myFn("foo", "bar", "thing"))
end on
)NKSP_CODE",
        .expectStringExitResult = "xxx,foo,bar,thing"
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

static void testUserFunctionsArgsStdUnits() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: user functions arguments std units\n";
    #endif

    // integer arguments ...

    runScript({
        .code = R"NKSP_CODE(
function myFn($i := 401us) -> $res
  $res := $i
end function

on init
  exit(call myFn)
end on
)NKSP_CODE",
        .expectParseError = true // attempted std unit assignment to $res which does not have a unit
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($i := 401us) -> $res
  $res := $res + $i
end function

on init
  exit(call myFn)
end on
)NKSP_CODE",
        .expectParseError = true // attempted std unit addition to $res which does not have a unit
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($i := 401) -> $res := 1ms
  $res := $i
end function

on init
  exit(call myFn)
end on
)NKSP_CODE",
        .expectParseError = true // attempted assignment without std unit to $res which does have a std unit
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($i := 401) -> $res := 1ms
  $res := $res + $i
end function

on init
  exit(call myFn)
end on
)NKSP_CODE",
        .expectParseError = true // attempted addition without std unit to $res which does have a std unit
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($i := 401us) -> $res := 0s
  $res := $res + $i
end function

on init
  exit(call myFn)
end on
)NKSP_CODE",
        .expectIntExitResult = 0 + 401,
        .expectExitResultUnitPrefix = { VM_MICRO },
        .expectExitResultUnit = VM_SECOND
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($i := 401us) -> $res := 1ms
  $res := $res + $i
end function

on init
  exit(call myFn)
end on
)NKSP_CODE",
        .expectIntExitResult = 1401,
        .expectExitResultUnitPrefix = { VM_MICRO },
        .expectExitResultUnit = VM_SECOND
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($i := 401us) -> $res := 0s
  $res := $res + $i
end function

on init
  exit(call myFn(21ms))
end on
)NKSP_CODE",
        .expectIntExitResult = 0 + 21,
        .expectExitResultUnitPrefix = { VM_MILLI },
        .expectExitResultUnit = VM_SECOND
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($i := 401us) -> $res := 0s
end function

on init
  exit(call myFn(21))
end on
)NKSP_CODE",
        .expectParseError = true // attempt to pass argument without std unit to argument expecting std unit
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($i) -> $res
end function

on init
  exit(call myFn(21s))
end on
)NKSP_CODE",
        .expectParseError = true // attempt to pass argument with std unit to argument not expecting any std unit
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($i := 401) -> $res
end function

on init
  exit(call myFn(21s))
end on
)NKSP_CODE",
        .expectParseError = true // attempt to pass argument with std unit to argument not expecting any std unit
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($i := 401us) -> $res := 1ms
  $res := $res + $i
end function

on init
  exit(call myFn(21ms))
end on
)NKSP_CODE",
        .expectIntExitResult = 1 + 21,
        .expectExitResultUnitPrefix = { VM_MILLI },
        .expectExitResultUnit = VM_SECOND
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 101us, $b := 102us, $c := 103us) -> $res := 0s
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn)
end on
)NKSP_CODE",
        .expectIntExitResult = 0 + 101 + 102 + 103,
        .expectExitResultUnitPrefix = { VM_MICRO },
        .expectExitResultUnit = VM_SECOND
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 101us, $b := 102us, $c := 103us) -> $res := 0s
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn(200us))
end on
)NKSP_CODE",
        .expectIntExitResult = 0 + 200 + 102 + 103,
        .expectExitResultUnitPrefix = { VM_MICRO },
        .expectExitResultUnit = VM_SECOND
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 101us, $b := 102us, $c := 103us) -> $res := 1ms
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn(200us))
end on
)NKSP_CODE",
        .expectIntExitResult = 1000 + 200 + 102 + 103,
        .expectExitResultUnitPrefix = { VM_MICRO },
        .expectExitResultUnit = VM_SECOND
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 101us, $b := 102us, $c := 103us) -> $res := 0s
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn(200us, 201us))
end on
)NKSP_CODE",
        .expectIntExitResult = 0 + 200 + 201 + 103,
        .expectExitResultUnitPrefix = { VM_MICRO },
        .expectExitResultUnit = VM_SECOND
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 101us, $b := 102us, $c := 103us) -> $res := 1ms
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn(200us, 201us))
end on
)NKSP_CODE",
        .expectIntExitResult = 1000 + 200 + 201 + 103,
        .expectExitResultUnitPrefix = { VM_MICRO },
        .expectExitResultUnit = VM_SECOND
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 101us, $b := 102us, $c := 103us) -> $res := 0s
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn(200us, 201us, 202us))
end on
)NKSP_CODE",
        .expectIntExitResult = 0 + 200 + 201 + 202,
        .expectExitResultUnitPrefix = { VM_MICRO },
        .expectExitResultUnit = VM_SECOND
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := 101us, $b := 102us, $c := 103us) -> $res := 1ms
  $res := $res + $a + $b + $c
end function

on init
  exit(call myFn(200us, 201us, 202us))
end on
)NKSP_CODE",
        .expectIntExitResult = 1000 + 200 + 201 + 202,
        .expectExitResultUnitPrefix = { VM_MICRO },
        .expectExitResultUnit = VM_SECOND
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

static void testUserFunctionsArgsFinalness() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: user functions arguments finalness\n";
    #endif

    // 'final' ('!') operator on integer arguments ...

    runScript({
        .code = R"NKSP_CODE(
function myFn -> $res
end function

on init
  exit(call myFn)
end on
)NKSP_CODE",
        .expectIntExitResult = 0,
        .expectExitResultFinal = false
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a) -> $res
  $res := $a
end function

on init
  exit(call myFn(400))
end on
)NKSP_CODE",
        .expectIntExitResult = 400,
        .expectExitResultFinal = false
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := !100) -> $res := !0
  $res := $a
end function

on init
  exit(call myFn)
end on
)NKSP_CODE",
        .expectIntExitResult = 100,
        .expectExitResultFinal = true
    });

    runScript({
        .code = R"NKSP_CODE(
function myFn($a := !100) -> $res := !0
  $res := $a
end function

on init
  exit(call myFn(!401))
end on
)NKSP_CODE",
        .expectIntExitResult = 401,
        .expectExitResultFinal = true
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

#endif // NKSP_CORE_LANG_TEST_USER_FUNCTIONS_H
