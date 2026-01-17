/*
 * Copyright (c) 2019 - 2026 Christian Schoenebeck
 *
 * http://www.linuxsampler.org
 *
 * This file is part of LinuxSampler and released under the same terms.
 * See README file for details.
 */

// This file contains automated test cases against variable declarations with
// the NKSP real-time instrument script engine.

#ifndef NKSP_CORE_LANG_TEST_VARIABLES_H
#define NKSP_CORE_LANG_TEST_VARIABLES_H

#include "NKSPTestSuite.h"

static void testIntVarDeclaration() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: int var declaration\n";
    #endif

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $a
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 0
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $a := 24
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 24
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $a := 24
  $a := 8
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 8
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $a
  declare $a
end on
)NKSP_CODE",
        .expectParseError = true // variable re-declaration
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const $a
end on
)NKSP_CODE",
        .expectParseError = true // const variable declaration without assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const $a := 24
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 24
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const $a := 24
  $a := 8
end on
)NKSP_CODE",
        .expectParseError = true // attempt to modify const variable
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const $a := 24
  declare const $b := $a
  exit($b)
end on
)NKSP_CODE",
        .expectIntExitResult = 24
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $a := 24
  declare const $b := $a
end on
)NKSP_CODE",
        .expectParseError = true // const variable defined with non-const assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare polyphonic $a
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 0
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const polyphonic $a
end on
)NKSP_CODE",
        .expectParseError = true // combination of qualifiers 'const' and 'polyphonic' is pointless
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare polyphonic const $a
end on
)NKSP_CODE",
        .expectParseError = true // combination of qualifiers 'const' and 'polyphonic' is pointless
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const polyphonic $a := 3
end on
)NKSP_CODE",
        .expectParseError = true // combination of qualifiers 'const' and 'polyphonic' is pointless
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare polyphonic const $a := 3
end on
)NKSP_CODE",
        .expectParseError = true // combination of qualifiers 'const' and 'polyphonic' is pointless
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ~a := 24
  exit(~a)
end on
)NKSP_CODE",
        .expectParseError = true // real type declaration vs. int value assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare %a := 24
  exit(%a)
end on
)NKSP_CODE",
        .expectParseError = true // int array type declaration vs. int scalar value assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const %a := 24
  exit(%a)
end on
)NKSP_CODE",
        .expectParseError = true // int array type declaration vs. int scalar value assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ?a := 24
  exit(?a)
end on
)NKSP_CODE",
        .expectParseError = true // real array type declaration vs. int scalar value assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const ?a := 24
  exit(?a)
end on
)NKSP_CODE",
        .expectParseError = true // real array type declaration vs. int scalar value assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare @a := 24
  exit(@a)
end on
)NKSP_CODE",
        .expectParseError = true // string type declaration vs. int scalar value assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const @a := 24
  exit(@a)
end on
)NKSP_CODE",
        .expectParseError = true // string type declaration vs. int scalar value assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $a := ( 0, 1, 2 )
end on
)NKSP_CODE",
        .expectParseError = true // int scalar type declaration vs. int array value assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const $a := ( 0, 1, 2 )
end on
)NKSP_CODE",
        .expectParseError = true // int scalar type declaration vs. int array value assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare a
end on
)NKSP_CODE",
        .expectParseError = true // missing type prefix character in variable name
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare a := 24
end on
)NKSP_CODE",
        .expectParseError = true // missing type prefix character in variable name
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const a := 24
end on
)NKSP_CODE",
        .expectParseError = true // missing type prefix character in variable name
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare polyphonic a
end on
)NKSP_CODE",
        .expectParseError = true // missing type prefix character in variable name
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $a := max(8,24)
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 24
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $a := abort($NI_CALLBACK_ID)
end on
)NKSP_CODE",
        .expectParseError = true // assigned expression does not result in a value
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const $a := abort($NI_CALLBACK_ID)
end on
)NKSP_CODE",
        .expectParseError = true // assigned expression does not result in a value
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

static void testIntArrayVarDeclaration() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: int array var declaration\n";
    #endif

    runScript({
        .code = R"NKSP_CODE(
on init
  declare %a[3]
  exit( %a[0] + %a[1] + %a[2] )
end on
)NKSP_CODE",
        .expectIntExitResult = 0
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare %a[0]
end on
)NKSP_CODE",
        .expectParseError = true // unusable array size
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare %a[-1]
end on
)NKSP_CODE",
        .expectParseError = true // illegal array size
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare %a[3] := ( 1, 2, 3 )
  exit( %a[0] + %a[1] + %a[2] )
end on
)NKSP_CODE",
        .expectIntExitResult = (1 + 2 + 3)
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare %a[4] := ( 1, 2, 3 )
  exit( %a[0] + %a[1] + %a[2] + %a[3] )
end on
)NKSP_CODE",
        .expectParseWarning = true, // less values assigned than array size declared
        .expectIntExitResult = (1 + 2 + 3 + 0)
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare %a[] := ( 1, 2, 3 )
  exit( %a[0] + %a[1] + %a[2] )
end on
)NKSP_CODE",
        .expectIntExitResult = (1 + 2 + 3)
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare %a[]
end on
)NKSP_CODE",
        .expectParseError = true // unusable array size (zero)
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const $sz := 3
  declare %a[$sz] := ( 1, 2, 3 )
  exit( %a[0] + %a[1] + %a[2] )
end on
)NKSP_CODE",
        .expectIntExitResult = (1 + 2 + 3)
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const $sz := 3
  declare const %a[$sz] := ( 1, 2, 3 )
  exit( %a[0] + %a[1] + %a[2] )
end on
)NKSP_CODE",
        .expectIntExitResult = (1 + 2 + 3)
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $sz := 3
  declare %a[$sz] := ( 1, 2, 3 )
end on
)NKSP_CODE",
        .expectParseError = true // array size must be constant expression
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $sz := 3
  declare const %a[$sz] := ( 1, 2, 3 )
end on
)NKSP_CODE",
        .expectParseError = true // array size must be constant expression
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const ~sz := 3.0
  declare const %a[~sz] := ( 1, 2, 3 )
end on
)NKSP_CODE",
        .expectParseError = true // array size must be integer type
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare %a[3s] := ( 1, 2, 3 )
end on
)NKSP_CODE",
        .expectParseError = true // units not allowed for array size
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare %a[3m] := ( 1, 2, 3 )
end on
)NKSP_CODE",
        .expectParseError = true // units not allowed for array size
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const %a[!3] := ( 1, 2, 3 )
  exit( %a[0] + %a[1] + %a[2] )
end on
)NKSP_CODE",
        .expectParseWarning = true, // 'final' operator is meaningless for array size
        .expectIntExitResult = (1 + 2 + 3),
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare %a[3] := ( 1, 2, 3 )
  %a[0] := 4
  %a[1] := 5
  %a[2] := 6
  exit( %a[0] + %a[1] + %a[2] )
end on
)NKSP_CODE",
        .expectIntExitResult = (4 + 5 + 6)
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare %a[3]
  declare %a[3]
end on
)NKSP_CODE",
        .expectParseError = true // variable re-declaration
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const %a[3]
end on
)NKSP_CODE",
        .expectParseError = true // const variable declaration without assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const %a[3] := ( 1, 2, 3 )
  exit( %a[0] + %a[1] + %a[2] )
end on
)NKSP_CODE",
        .expectIntExitResult = (1 + 2 + 3)
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const %a[3] := ( 1, 2, 3, 4 )
end on
)NKSP_CODE",
        .expectParseError = true // incompatible array sizes
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const %a[3] := ( 1, 2, 3 )
  %a[0] := 8
end on
)NKSP_CODE",
        .expectParseError = true // attempt to modify const variable
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const %a[3] := ( 1, 2, 3 )
  declare const %b[3] := ( %a[0], %a[1], %a[2] )
  exit( %b[0] + %b[1] + %b[2] )
end on
)NKSP_CODE",
        .expectIntExitResult = (1 + 2 + 3)
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare %a[3] := ( 1, 2, 3 )
  declare const %b[3] := ( %a[0], %a[1], %a[2] )
end on
)NKSP_CODE",
        .expectParseError = true // const array defined with non-const assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare polyphonic %a[3]
end on
)NKSP_CODE",
        .expectParseError = true // polyphonic not allowed for array types
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare polyphonic %a[3] := ( 1, 2, 3 )
end on
)NKSP_CODE",
        .expectParseError = true // polyphonic not allowed for array types
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const polyphonic %a[3]
end on
)NKSP_CODE",
        .expectParseError = true // polyphonic not allowed for array types
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const polyphonic %a[3] := ( 1, 2, 3 )
end on
)NKSP_CODE",
        .expectParseError = true // polyphonic not allowed for array types
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare polyphonic const %a[3]
end on
)NKSP_CODE",
        .expectParseError = true // polyphonic not allowed for array types
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare polyphonic const %a[3] := ( 1, 2, 3 )
end on
)NKSP_CODE",
        .expectParseError = true // polyphonic not allowed for array types
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare %a[3] := ( 1, max(8,24), 3 )
  exit( %a[0] + %a[1] + %a[2] )
end on
)NKSP_CODE",
        .expectIntExitResult = ( 1 + 24 + 3 )
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare %a[3] := ( 1, abort($NI_CALLBACK_ID), 3 )
end on
)NKSP_CODE",
        .expectParseError = true // assigned expression does not result in a value
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const %a[3] := ( 1, abort($NI_CALLBACK_ID), 3 )
end on
)NKSP_CODE",
        .expectParseError = true // assigned expression does not result in a value
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare %a[3] := ( 1.0, 2.0, 3.0 )
end on
)NKSP_CODE",
        .expectParseError = true // int array declaration vs. real array assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare %a[3] := ( 1, 2, 3.0 )
end on
)NKSP_CODE",
        .expectParseError = true // 3rd element not an integer
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare %a[3] := ( "x", "y", "z" )
end on
)NKSP_CODE",
        .expectParseError = true // int array declaration vs. string array assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare a[3] := ( 1, 2, 3 )
end on
)NKSP_CODE",
        .expectParseError = true // missing type prefix character in variable name
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare a[3]
end on
)NKSP_CODE",
        .expectParseError = true // missing type prefix character in variable name
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const %a[3] := ( 1, 2s, 3 )
end on
)NKSP_CODE",
        .expectParseError = true // unit types not allowed for arrays
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const %a[3] := ( 1, !2, 3 )
end on
)NKSP_CODE",
        .expectParseError = true // 'final' not allowed for arrays
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

static void testRealVarDeclaration() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: real var declaration\n";
    #endif

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ~a
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 0.0
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ~a := 24.8
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 24.8
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ~a := 8.24
  ~a := 24.8
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 24.8
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ~a
  declare ~a
end on
)NKSP_CODE",
        .expectParseError = true // variable re-declaration
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const ~a
end on
)NKSP_CODE",
        .expectParseError = true // const variable declaration without assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const ~a := 8.24
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 8.24
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const ~a := 28.0
  ~a := 8.0
end on
)NKSP_CODE",
        .expectParseError = true // attempt to modify const variable
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const ~a := 24.8
  declare const ~b := ~a
  exit(~b)
end on
)NKSP_CODE",
        .expectRealExitResult = 24.8
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ~a := 24.0
  declare const ~b := ~a
end on
)NKSP_CODE",
        .expectParseError = true // const variable defined with non-const assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare polyphonic ~a
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 0.0
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const polyphonic ~a
end on
)NKSP_CODE",
        .expectParseError = true // combination of qualifiers 'const' and 'polyphonic' is pointless
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare polyphonic const ~a
end on
)NKSP_CODE",
        .expectParseError = true // combination of qualifiers 'const' and 'polyphonic' is pointless
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const polyphonic ~a := 3.0
end on
)NKSP_CODE",
        .expectParseError = true // combination of qualifiers 'const' and 'polyphonic' is pointless
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare polyphonic const ~a := 3.0
end on
)NKSP_CODE",
        .expectParseError = true // combination of qualifiers 'const' and 'polyphonic' is pointless
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $a := 24.8
  exit($a)
end on
)NKSP_CODE",
        .expectParseError = true // int type declaration vs. real value assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare %a := 24.8
  exit(%a)
end on
)NKSP_CODE",
        .expectParseError = true // int array type declaration vs. real scalar value assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const %a := 24.8
  exit(%a)
end on
)NKSP_CODE",
        .expectParseError = true // int array type declaration vs. real scalar value assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ?a := 24.8
  exit(?a)
end on
)NKSP_CODE",
        .expectParseError = true // real array type declaration vs. real scalar value assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const ?a := 24.8
  exit(?a)
end on
)NKSP_CODE",
        .expectParseError = true // real array type declaration vs. real scalar value assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare @a := 24.8
  exit(@a)
end on
)NKSP_CODE",
        .expectParseError = true // string type declaration vs. real scalar value assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const @a := 24.8
  exit(@a)
end on
)NKSP_CODE",
        .expectParseError = true // string type declaration vs. real scalar value assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ~a := ( 0, 1, 2 )
end on
)NKSP_CODE",
        .expectParseError = true // real scalar type declaration vs. int array value assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const ~a := ( 0, 1, 2 )
end on
)NKSP_CODE",
        .expectParseError = true // real scalar type declaration vs. int array value assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare a := 24.8
end on
)NKSP_CODE",
        .expectParseError = true // missing type prefix character in variable name
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const a := 24.8
end on
)NKSP_CODE",
        .expectParseError = true // missing type prefix character in variable name
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ~a := max(8.1,24.2)
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 24.2
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ~a := abort($NI_CALLBACK_ID)
end on
)NKSP_CODE",
        .expectParseError = true // assigned expression does not result in a value
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const ~a := abort($NI_CALLBACK_ID)
end on
)NKSP_CODE",
        .expectParseError = true // assigned expression does not result in a value
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

static void testRealArrayVarDeclaration() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: real array var declaration\n";
    #endif

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ?a[3]
  exit( ?a[0] + ?a[1] + ?a[2] )
end on
)NKSP_CODE",
        .expectRealExitResult = 0.0
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ?a[0]
end on
)NKSP_CODE",
        .expectParseError = true // unusable array size
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ?a[-1]
end on
)NKSP_CODE",
        .expectParseError = true // illegal array size
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ?a[3] := ( 1.1, 2.2, 3.3 )
  exit( ?a[0] + ?a[1] + ?a[2] )
end on
)NKSP_CODE",
        .expectRealExitResult = (1.1 + 2.2 + 3.3)
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ?a[4] := ( 1.1, 2.2, 3.3 )
  exit( ?a[0] + ?a[1] + ?a[2] + ?a[3] )
end on
)NKSP_CODE",
        .expectParseWarning = true, // less values assigned than array size declared
        .expectRealExitResult = (1.1 + 2.2 + 3.3 + 0.0)
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ?a[] := ( 1.1, 2.2, 3.3 )
  exit( ?a[0] + ?a[1] + ?a[2] )
end on
)NKSP_CODE",
        .expectRealExitResult = (1.1 + 2.2 + 3.3)
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ?a[]
end on
)NKSP_CODE",
        .expectParseError = true // unusable array size (zero)
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const $sz := 3
  declare ?a[$sz] := ( 1.1, 2.2, 3.3 )
  exit( ?a[0] + ?a[1] + ?a[2] )
end on
)NKSP_CODE",
        .expectRealExitResult = (1.1 + 2.2 + 3.3)
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const $sz := 3
  declare const ?a[$sz] := ( 1.1, 2.2, 3.3 )
  exit( ?a[0] + ?a[1] + ?a[2] )
end on
)NKSP_CODE",
        .expectRealExitResult = (1.1 + 2.2 + 3.3)
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $sz := 3
  declare ?a[$sz] := ( 1.1, 2.2, 3.3 )
end on
)NKSP_CODE",
        .expectParseError = true // array size must be constant expression
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $sz := 3
  declare const ?a[$sz] := ( 1.1, 2.2, 3.3 )
end on
)NKSP_CODE",
        .expectParseError = true // array size must be constant expression
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const ~sz := 3.0
  declare const ?a[~sz] := ( 1.1, 2.2, 3.3 )
end on
)NKSP_CODE",
        .expectParseError = true // array size must be integer type
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ?a[3s] := ( 1.1, 2.2, 3.3 )
end on
)NKSP_CODE",
        .expectParseError = true // units not allowed for array size
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ?a[3m] := ( 1.1, 2.2, 3.3 )
end on
)NKSP_CODE",
        .expectParseError = true // units not allowed for array size
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const ?a[!3] := ( 1.1, 2.2, 3.3 )
  exit( ?a[0] + ?a[1] + ?a[2] )
end on
)NKSP_CODE",
        .expectParseWarning = true, // 'final' operator is meaningless for array size
        .expectRealExitResult = (1.1 + 2.2 + 3.3),
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ?a[3] := ( 1.0, 2.0, 3.0 )
  ?a[0] := 4.5
  ?a[1] := 5.5
  ?a[2] := 6.5
  exit( ?a[0] + ?a[1] + ?a[2] )
end on
)NKSP_CODE",
        .expectRealExitResult = (4.5 + 5.5 + 6.5)
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ?a[3]
  declare ?a[3]
end on
)NKSP_CODE",
        .expectParseError = true // variable re-declaration
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const ?a[3]
end on
)NKSP_CODE",
        .expectParseError = true // const variable declaration without assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const ?a[3] := ( 1.1, 2.2, 3.3 )
  exit( ?a[0] + ?a[1] + ?a[2] )
end on
)NKSP_CODE",
        .expectRealExitResult = (1.1 + 2.2 + 3.3)
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const ?a[3] := ( 1.1, 2.2, 3.3, 4.4 )
end on
)NKSP_CODE",
        .expectParseError = true // incompatible array sizes
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const ?a[3] := ( 1.0, 2.0, 3.0 )
  ?a[0] := 8.0
end on
)NKSP_CODE",
        .expectParseError = true // attempt to modify const variable
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const ?a[3] := ( 1.1, 2.2, 3.3 )
  declare const ?b[3] := ( ?a[0], ?a[1], ?a[2] )
  exit( ?b[0] + ?b[1] + ?b[2] )
end on
)NKSP_CODE",
        .expectRealExitResult = (1.1 + 2.2 + 3.3)
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ?a[3] := ( 1.1, 2.2, 3.3 )
  declare const ?b[3] := ( ?a[0], ?a[1], ?a[2] )
end on
)NKSP_CODE",
        .expectParseError = true // const array defined with non-const assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare polyphonic ?a[3]
end on
)NKSP_CODE",
        .expectParseError = true // polyphonic not allowed for array types
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare polyphonic ?a[3] := ( 1.0, 2.0, 3.0 )
end on
)NKSP_CODE",
        .expectParseError = true // polyphonic not allowed for array types
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const polyphonic ?a[3]
end on
)NKSP_CODE",
        .expectParseError = true // polyphonic not allowed for array types
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const polyphonic ?a[3] := ( 1.0, 2.0, 3.0 )
end on
)NKSP_CODE",
        .expectParseError = true // polyphonic not allowed for array types
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare polyphonic const ?a[3]
end on
)NKSP_CODE",
        .expectParseError = true // polyphonic not allowed for array types
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare polyphonic const ?a[3] := ( 1.0, 2.0, 3.0 )
end on
)NKSP_CODE",
        .expectParseError = true // polyphonic not allowed for array types
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ?a[3] := ( 1.0, max(8.3,24.6), 3.0 )
  exit( ?a[0] + ?a[1] + ?a[2] )
end on
)NKSP_CODE",
        .expectRealExitResult = ( 1.0 + 24.6 + 3.0 )
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ?a[3] := ( 1.0, abort($NI_CALLBACK_ID), 3.0 )
end on
)NKSP_CODE",
        .expectParseError = true // assigned expression does not result in a value
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const ?a[3] := ( 1.0, abort($NI_CALLBACK_ID), 3.0 )
end on
)NKSP_CODE",
        .expectParseError = true // assigned expression does not result in a value
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ?a[3] := ( 1, 2, 3 )
end on
)NKSP_CODE",
        .expectParseError = true // real array declaration vs. int array assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ?a[3] := ( 1.0, 2.0, 3 )
end on
)NKSP_CODE",
        .expectParseError = true // 3rd element not a real value
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ?a[3] := ( "x", "y", "z" )
end on
)NKSP_CODE",
        .expectParseError = true // real array declaration vs. string array assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare a[3] := ( 1.0, 2.0, 3.0 )
end on
)NKSP_CODE",
        .expectParseError = true // missing type prefix character in variable name
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const ?a[3] := ( 1.0, 2.0s, 3.0 )
end on
)NKSP_CODE",
        .expectParseError = true // unit types not allowed for arrays
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const ?a[3] := ( 1.0, !2.0, 3.0 )
end on
)NKSP_CODE",
        .expectParseError = true // 'final' not allowed for arrays
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

static void testStringVarDeclaration() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: string var declaration\n";
    #endif

    runScript({
        .code = R"NKSP_CODE(
on init
  declare @a
  exit(@a)
end on
)NKSP_CODE",
        .expectStringExitResult = ""
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare @a := "foo"
  exit(@a)
end on
)NKSP_CODE",
        .expectStringExitResult = "foo"
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare @a := "foo"
  @a := "bar"
  exit(@a)
end on
)NKSP_CODE",
        .expectStringExitResult = "bar"
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare @a
  declare @a
end on
)NKSP_CODE",
        .expectParseError = true // variable re-declaration
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const @a
end on
)NKSP_CODE",
        .expectParseError = true // const variable declaration without assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const @a := "foo"
  exit(@a)
end on
)NKSP_CODE",
        .expectStringExitResult = "foo"
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const @a := "foo"
  @a := "bar"
end on
)NKSP_CODE",
        .expectParseError = true // attempt to modify const variable
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const @a := "foo"
  declare const @b := @a
  exit(@b)
end on
)NKSP_CODE",
        .expectStringExitResult = "foo"
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare @a := "foo"
  declare const @b := @a
end on
)NKSP_CODE",
        .expectParseError = true // const variable defined with non-const assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare polyphonic @a
end on
)NKSP_CODE",
        .expectParseError = true // 'polyphonic' not allowed for string type
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const polyphonic @a
end on
)NKSP_CODE",
        .expectParseError = true // 'polyphonic' not allowed for string type
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare polyphonic const @a
end on
)NKSP_CODE",
        .expectParseError = true // 'polyphonic' not allowed for string type
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare polyphonic @a = "foo"
end on
)NKSP_CODE",
        .expectParseError = true // 'polyphonic' not allowed for string type
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare polyphonic const @a = "foo"
end on
)NKSP_CODE",
        .expectParseError = true // 'polyphonic' not allowed for string type
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const polyphonic @a = "foo"
end on
)NKSP_CODE",
        .expectParseError = true // 'polyphonic' not allowed for string type
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare $a := "foo"
  exit($a)
end on
)NKSP_CODE",
        .expectParseError = true // int type declaration vs. string assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare ~a := "foo"
  exit(~a)
end on
)NKSP_CODE",
        .expectParseError = true // real type declaration vs. string assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare %a := "foo"
  exit(%a)
end on
)NKSP_CODE",
        .expectParseError = true // int array type declaration vs. string assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const $a := "foo"
  exit($a)
end on
)NKSP_CODE",
        .expectParseError = true // int type declaration vs. string assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const ~a := "foo"
  exit(~a)
end on
)NKSP_CODE",
        .expectParseError = true // real type declaration vs. string assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const %a := "foo"
  exit(%a)
end on
)NKSP_CODE",
        .expectParseError = true // int array type declaration vs. string assignment
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare a := "foo"
end on
)NKSP_CODE",
        .expectParseError = true // missing type prefix character in variable name
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const a := "foo"
end on
)NKSP_CODE",
        .expectParseError = true // missing type prefix character in variable name
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare @a := abort($NI_CALLBACK_ID)
end on
)NKSP_CODE",
        .expectParseError = true // assigned expression does not result in a value
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const @a := abort($NI_CALLBACK_ID)
end on
)NKSP_CODE",
        .expectParseError = true // assigned expression does not result in a value
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

static void testLocalIntVarDeclaration() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: local int var declaration\n";
    #endif

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local $a
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 0
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local $a := 1
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 1
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local $a
  $a := 1
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 1
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local $a
  $a := $a + 1
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 1
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local $a
  declare local $a
  exit($a)
end on
)NKSP_CODE",
        .expectParseError = true // redeclaration of local variable
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare polyphonic local $a
  exit($a)
end on
)NKSP_CODE",
        .expectParseError = true // declaring polyphonic and local is pointless
    });

    runScript({
        .code = R"NKSP_CODE(
declare local $a

on init
  exit($a)
end on
)NKSP_CODE",
        .expectParseError = true // local variables cannot be declared in global scope
    });

    runScript({
        .code = R"NKSP_CODE(
declare $a := 1

on init
  declare local $a
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 0
    });

    runScript({
        .code = R"NKSP_CODE(
declare $a := 1

on init
  declare local $a := 2
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 2
    });

    runScript({
        .code = R"NKSP_CODE(
declare $a := 1

on init
  declare local $a
  $a := 2
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 2
    });

    runScript({
        .code = R"NKSP_CODE(
declare $a := 1

on init
  declare local $a
  $a := $a + 2
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 2
    });

    runScript({
        .code = R"NKSP_CODE(
declare $a := 1

function myFn
  declare local $a := 2
end function

on init
  call myFn
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 1
    });

    runScript({
        .code = R"NKSP_CODE(
declare $a := 1

function myFn
  declare local $a
  $a := 2
end function

on init
  call myFn
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 1
    });

    runScript({
        .code = R"NKSP_CODE(
declare $a

function myFn
  declare local $a := 2
end function

on init
  call myFn
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 0
    });

    runScript({
        .code = R"NKSP_CODE(
declare $a

function myFn
  declare local $a
  $a := 2
end function

on init
  call myFn
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 0
    });

    runScript({
        .code = R"NKSP_CODE(
declare $a
declare $b

function myFn
  declare local $a := 2
  $a := $a + 3
  $b := $a
end function

on init
  call myFn
  exit($b)
end on
)NKSP_CODE",
        .expectIntExitResult = 2 + 3
    });

    runScript({
        .code = R"NKSP_CODE(
declare $a := 1
declare $b

function myFn
  declare local $a
  $a := $a + 3
  $b := $a
end function

on init
  call myFn
  exit($b)
end on
)NKSP_CODE",
        .expectIntExitResult = 0 + 3
    });

    runScript({
        .code = R"NKSP_CODE(
declare $fnARes
declare $fnBRes
declare $fnCRes
declare $fnDRes

function fnA
  declare local $a
  declare local $b
  declare local $c
  declare local $d

  $a := $a + 1
  $b := $b + 2
  $c := $c + 3
  $d := $d + 4

  $fnARes := $a + $b + $c + $d
end function

function fnB
  declare local $a
  declare local $b
  declare local $c

  call fnA

  $a := $a + 5
  $b := $b + 6
  $c := $c + 7

  $fnBRes := $fnARes + $a + $b + $c
end function

function fnC
  declare local $a
  declare local $b

  $a := $a + 8
  $b := $b + 9

  call fnB

  $fnCRes := $fnBRes + $a + $b
end function

function fnD
  declare local $a

  call fnC

  $a := $a + 10

  $fnDRes := $fnCRes + $a
end function

on init
  declare local $a
  declare local $b
  declare local $c
  declare local $d

  $a := $a + 11

  call fnD

  $b := $b + 12
  $c := $c + 13
  $d := $d + $fnDRes + $a + $b + $c

  exit($d)
end on
)NKSP_CODE",
        .expectIntExitResult = 1 + 2 + 3 + 4 + 5 + 6 + 7 + 8 + 9 + 10 + 11 + 12 + 13
    });

    // const local int ...

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const local $a := 1
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 1
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local const $a := 1
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 1
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const local $a
  exit($a)
end on
)NKSP_CODE",
        .expectParseError = true // const variable without assignment
    });

    runScript({
        .code = R"NKSP_CODE(
declare $a := 1

function myFn
  declare const local $a := 2
end function

on init
  call myFn
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 1
    });

    runScript({
        .code = R"NKSP_CODE(
declare $a := 1
declare $myFnRes

function myFn
  declare const local $a := 2
  $myFnRes := $a
end function

on init
  call myFn
  exit($myFnRes)
end on
)NKSP_CODE",
        .expectIntExitResult = 2
    });

    runScript({
        .code = R"NKSP_CODE(
declare $fnARes
declare $fnBRes
declare $fnCRes
declare $fnDRes

function fnA
  declare const local $a := 1
  declare const local $b := 2
  declare const local $c := 3
  declare const local $d := 4

  $fnARes := $a + $b + $c + $d
end function

function fnB
  declare const local $a := 5
  declare const local $b := 6
  declare const local $c := 7

  call fnA

  $fnBRes := $fnARes + $a + $b + $c
end function

function fnC
  declare const local $a := 8
  declare const local $b := 9

  call fnB

  $fnCRes := $fnBRes + $a + $b
end function

function fnD
  declare const local $a := 10

  call fnC

  $fnDRes := $fnCRes + $a
end function

on init
  declare const local $a := 11
  declare const local $b := 12
  declare const local $c := 13
  declare local $d

  call fnD

  $d := $d + $fnDRes + $a + $b + $c

  exit($d)
end on
)NKSP_CODE",
        .expectIntExitResult = 1 + 2 + 3 + 4 + 5 + 6 + 7 + 8 + 9 + 10 + 11 + 12 + 13
    });

    runScript({
        .code = R"NKSP_CODE(
declare $fnARes
declare $fnBRes
declare $fnCRes
declare $fnDRes

function fnA
  declare local $a
  declare const local $b := 2
  declare const local $c := 3
  declare local $d

  $a := $a + 1
  $d := $d + 4

  $fnARes := $a + $b + $c + $d
end function

function fnB
  declare const local $a := 5
  declare local $b
  declare const local $c := 7

  $b := $b + 6

  call fnA

  $fnBRes := $fnARes + $a + $b + $c
end function

function fnC
  declare const local $a := 8
  declare local $b

  $b := $b + 9

  call fnB

  $fnCRes := $fnBRes + $a + $b
end function

function fnD
  declare const local $a := 10

  call fnC

  $fnDRes := $fnCRes + $a
end function

on init
  declare const local $a := 11
  declare const local $b := 12
  declare local $c
  declare local $d

  $c := $c + 13

  call fnD

  $d := $d + $fnDRes + $a + $b + $c

  exit($d)
end on
)NKSP_CODE",
        .expectIntExitResult = 1 + 2 + 3 + 4 + 5 + 6 + 7 + 8 + 9 + 10 + 11 + 12 + 13
    });

    // std measurement units ...

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local $a := 100
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 100,
        .expectExitResultUnitPrefix = { VM_NO_PREFIX },
        .expectExitResultUnit = VM_NO_UNIT
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const local $a := 101
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 101,
        .expectExitResultUnitPrefix = { VM_NO_PREFIX },
        .expectExitResultUnit = VM_NO_UNIT
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local $a := 102k
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 102,
        .expectExitResultUnitPrefix = { VM_KILO },
        .expectExitResultUnit = VM_NO_UNIT
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const local $a := 103k
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 103,
        .expectExitResultUnitPrefix = { VM_KILO },
        .expectExitResultUnit = VM_NO_UNIT
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local $a := 104kHz
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 104,
        .expectExitResultUnitPrefix = { VM_KILO },
        .expectExitResultUnit = VM_HERTZ
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const local $a := 105kHz
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 105,
        .expectExitResultUnitPrefix = { VM_KILO },
        .expectExitResultUnit = VM_HERTZ
    });

    // 'final' ('!') operator tests ...

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local $a := 150
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 150,
        .expectExitResultFinal = false
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const local $a := 151
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 151,
        .expectExitResultFinal = false
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local $a := !152
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 152,
        .expectExitResultFinal = true
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const local $a := !153
  exit($a)
end on
)NKSP_CODE",
        .expectIntExitResult = 153,
        .expectExitResultFinal = true
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

static void testLocalIntArrayVarDeclaration() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: local int-array var declaration\n";
    #endif

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local %a[1]
  exit(%a[0])
end on
)NKSP_CODE",
        .expectIntExitResult = 0
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local %a[3]
  exit(%a[0] + %a[1] + %a[2])
end on
)NKSP_CODE",
        .expectIntExitResult = 0
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local %a[3]
  %a[0] := %a[0] + 1
  %a[1] := %a[1] + 2
  %a[2] := %a[2] + 3
  exit(%a[0] + %a[1] + %a[2])
end on
)NKSP_CODE",
        .expectIntExitResult = 1 + 2 + 3
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local %a[3]
  %a[0] := %a[0] + 1
  %a[1] := %a[1] + 2
  %a[2] := %a[2] + 3
  exit(%a[0] & %a[1] & %a[2])
end on
)NKSP_CODE",
        .expectStringExitResult = "123"
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local %a[3] := ( 1, 2, 3 )
  exit(%a[0] + %a[1] + %a[2])
end on
)NKSP_CODE",
        .expectIntExitResult = 1 + 2 + 3
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local %a[3] := ( 1, 2, 3 )
  %a[0] := %a[0] + 10
  %a[1] := %a[1] + 11
  %a[2] := %a[2] + 12
  exit(%a[0] + %a[1] + %a[2])
end on
)NKSP_CODE",
        .expectIntExitResult = 1 + 2 + 3 + 10 + 11 + 12
    });

    runScript({
        .code = R"NKSP_CODE(
declare %a[3] := ( 1, 2, 3 )

on init
  declare local %a[3] := ( 4, 5, 6 )
  exit(%a[0] + %a[1] + %a[2])
end on
)NKSP_CODE",
        .expectIntExitResult = 4 + 5 + 6
    });

    runScript({
        .code = R"NKSP_CODE(
declare %a[3] := ( 1, 2, 3 )

on init
  declare local %a[3] := ( 4, 5, 6 )
  exit(%a[0] & %a[1] & %a[2])
end on
)NKSP_CODE",
        .expectStringExitResult = "456"
    });

    runScript({
        .code = R"NKSP_CODE(
declare %a[3] := ( 1, 2, 3 )

function myFn
  declare local %a[3] := ( 4, 5, 6 )
end function

on init
  call myFn
  exit(%a[0] + %a[1] + %a[2])
end on
)NKSP_CODE",
        .expectIntExitResult = 1 + 2 + 3
    });

    runScript({
        .code = R"NKSP_CODE(
declare %a[3] := ( 1, 2, 3 )

function myFn
  declare local %a[3] := ( 4, 5, 6 )
end function

on init
  call myFn
  exit(%a[0] & %a[1] & %a[2])
end on
)NKSP_CODE",
        .expectStringExitResult = "123"
    });

    runScript({
        .code = R"NKSP_CODE(
declare @fnARes

function fnA
  declare local %a[3] := ( 1, 2, 3 )
  declare local %b[3] := ( 4, 5, 6 )
  declare local %c[3]

  %c[0] := %a[0] + %b[0]
  %c[1] := %a[1] + %b[1]
  %c[2] := %a[2] + %b[2]

  @fnARes := @fnARes & %c[0] & "-" & %c[1] & "-" & %c[2]
end function

on init
  call fnA
  exit(@fnARes)
end on
)NKSP_CODE",
        .expectStringExitResult = "5-7-9"
    });

    runScript({
        .code = R"NKSP_CODE(
declare %fnARes[3]
declare %fnBRes[3]

function fnA
  declare local %a[3] := ( 1, 2, 3 )
  declare local %b[3] := ( 4, 5, 6 )

  %fnARes[0] := %fnARes[0] + %a[0] + %b[0]
  %fnARes[1] := %fnARes[1] + %a[1] + %b[1]
  %fnARes[2] := %fnARes[2] + %a[2] + %b[2]
end function

function fnB
  declare local %a[3] := ( 7, 8, 9 )
  declare local %b[3] := ( 10, 11, 12 )
  declare local %c[3]

  %c[0] := %c[0] + %a[0] + %b[0]
  %c[1] := %c[1] + %a[1] + %b[1]
  %c[2] := %c[2] + %a[2] + %b[2]

  call fnA

  %fnBRes[0] := %fnBRes[0] + %c[0]
  %fnBRes[1] := %fnBRes[1] + %c[1]
  %fnBRes[2] := %fnBRes[2] + %c[2]
end function

on init
  declare local %a[2]
  declare local @res

  %a[0] := 13
  %a[1] := 14

  call fnB

  @res := @res & %fnARes[0] & "-" & %fnARes[1] & "-" & %fnARes[2] & ","
               & %fnBRes[0] & "-" & %fnBRes[1] & "-" & %fnBRes[2] & ","
               & %a[0] & "-" & %a[1]

  exit(@res)
end on
)NKSP_CODE",
        .expectStringExitResult = "5-7-9,17-19-21,13-14"
    });

    // const local int array ...

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const local %a[1] := ( 30 )
  exit(%a[0])
end on
)NKSP_CODE",
        .expectIntExitResult = 30
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local const %a[1] := ( 31 )
  exit(%a[0])
end on
)NKSP_CODE",
        .expectIntExitResult = 31
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local const %a[1]
  exit(%a[0])
end on
)NKSP_CODE",
        .expectParseError = true // const local without assignment
    });

    runScript({
        .code = R"NKSP_CODE(
declare %a[3] := ( 1, 2, 3 )

function myFn
  declare const local %a[3] := ( 4, 5, 6 )
end function

on init
  call myFn
  exit(%a[0] + %a[1] + %a[2])
end on
)NKSP_CODE",
        .expectIntExitResult = 1 + 2 + 3
    });

    runScript({
        .code = R"NKSP_CODE(
declare @fnARes

function fnA
  declare const local %a[3] := ( 1, 2, 3 )
  declare const local %b[3] := ( 4, 5, 6 )
  declare local %c[3]

  %c[0] := %a[0] + %b[0]
  %c[1] := %a[1] + %b[1]
  %c[2] := %a[2] + %b[2]

  @fnARes := @fnARes & %c[0] & "-" & %c[1] & "-" & %c[2]
end function

on init
  call fnA
  exit(@fnARes)
end on
)NKSP_CODE",
        .expectStringExitResult = "5-7-9"
    });

    // std measurement units ...

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local %a[3] := ( 1, 2, 3 )
  exit(%a[0] + %a[1] + %a[2])
end on
)NKSP_CODE",
        .expectIntExitResult = 1 + 2 + 3,
        .expectExitResultUnitPrefix = { VM_NO_PREFIX },
        .expectExitResultUnit = VM_NO_UNIT
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const local %a[3] := ( 1, 2, 3 )
  exit(%a[0] + %a[1] + %a[2])
end on
)NKSP_CODE",
        .expectIntExitResult = 1 + 2 + 3,
        .expectExitResultUnitPrefix = { VM_NO_PREFIX },
        .expectExitResultUnit = VM_NO_UNIT
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local %a[3] := ( 1m, 2m, 3m )
  exit(%a[0] + %a[1] + %a[2])
end on
)NKSP_CODE",
        .expectIntExitResult = 1 + 2 + 3,
        .expectExitResultUnitPrefix = { VM_MILLI },
        .expectExitResultUnit = VM_NO_UNIT
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const local %a[3] := ( 1m, 2m, 3m )
  exit(%a[0] + %a[1] + %a[2])
end on
)NKSP_CODE",
        .expectIntExitResult = 1 + 2 + 3,
        .expectExitResultUnitPrefix = { VM_MILLI },
        .expectExitResultUnit = VM_NO_UNIT
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

static void testLocalRealVarDeclaration() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: local real var declaration\n";
    #endif

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local ~a
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 0.0
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local ~a := 1.2
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 1.2
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local ~a
  ~a := 1.2
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 1.2
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local ~a
  ~a := ~a + 1.2
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 1.2
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local ~a
  declare local ~a
  exit(~a)
end on
)NKSP_CODE",
        .expectParseError = true // redeclaration of local variable
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare polyphonic local ~a
  exit(~a)
end on
)NKSP_CODE",
        .expectParseError = true // declaring polyphonic and local is pointless
    });

    runScript({
        .code = R"NKSP_CODE(
declare local ~a

on init
  exit(~a)
end on
)NKSP_CODE",
        .expectParseError = true // local variables cannot be declared in global scope
    });

    runScript({
        .code = R"NKSP_CODE(
declare ~a := 1.2

on init
  declare local ~a
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 0.0
    });

    runScript({
        .code = R"NKSP_CODE(
declare ~a := 1.2

on init
  declare local ~a := 2.1
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 2.1
    });

    runScript({
        .code = R"NKSP_CODE(
declare ~a := 1.2

on init
  declare local ~a
  ~a := 2.1
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 2.1
    });

    runScript({
        .code = R"NKSP_CODE(
declare ~a := 1.2

on init
  declare local ~a
  ~a := ~a + 2.1
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 2.1
    });

    runScript({
        .code = R"NKSP_CODE(
declare ~a := 1.2

function myFn
  declare local ~a := 2.1
end function

on init
  call myFn
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 1.2
    });

    runScript({
        .code = R"NKSP_CODE(
declare ~a := 1.2

function myFn
  declare local ~a
  ~a := 2.1
end function

on init
  call myFn
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 1.2
    });

    runScript({
        .code = R"NKSP_CODE(
declare ~a

function myFn
  declare local ~a := 2.1
end function

on init
  call myFn
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 0.0
    });

    runScript({
        .code = R"NKSP_CODE(
declare ~a

function myFn
  declare local ~a
  ~a := 2.1
end function

on init
  call myFn
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 0.0
    });

    runScript({
        .code = R"NKSP_CODE(
declare ~a
declare ~b

function myFn
  declare local ~a := 2.1
  ~a := ~a + 3.4
  ~b := ~a
end function

on init
  call myFn
  exit(~b)
end on
)NKSP_CODE",
        .expectRealExitResult = 2.1 + 3.4
    });

    runScript({
        .code = R"NKSP_CODE(
declare ~a := 1.2
declare ~b

function myFn
  declare local ~a
  ~a := ~a + 3.4
  ~b := ~a
end function

on init
  call myFn
  exit(~b)
end on
)NKSP_CODE",
        .expectRealExitResult = 0.0 + 3.4
    });

    runScript({
        .code = R"NKSP_CODE(
declare ~fnARes
declare ~fnBRes
declare ~fnCRes
declare ~fnDRes

function fnA
  declare local ~a
  declare local ~b
  declare local ~c
  declare local ~d

  ~a := ~a + 1.0
  ~b := ~b + 2.1
  ~c := ~c + 3.2
  ~d := ~d + 4.3

  ~fnARes := ~a + ~b + ~c + ~d
end function

function fnB
  declare local ~a
  declare local ~b
  declare local ~c

  call fnA

  ~a := ~a + 5.4
  ~b := ~b + 6.5
  ~c := ~c + 7.6

  ~fnBRes := ~fnARes + ~a + ~b + ~c
end function

function fnC
  declare local ~a
  declare local ~b

  ~a := ~a + 8.7
  ~b := ~b + 9.8

  call fnB

  ~fnCRes := ~fnBRes + ~a + ~b
end function

function fnD
  declare local ~a

  call fnC

  ~a := ~a + 10.9

  ~fnDRes := ~fnCRes + ~a
end function

on init
  declare local ~a
  declare local ~b
  declare local ~c
  declare local ~d

  ~a := ~a + 11.01

  call fnD

  ~b := ~b + 12.02
  ~c := ~c + 13.03
  ~d := ~d + ~fnDRes + ~a + ~b + ~c

  exit(~d)
end on
)NKSP_CODE",
        .expectRealExitResult = 1.0 + 2.1 + 3.2 + 4.3 + 5.4 + 6.5 + 7.6 + 8.7 + 9.8 + 10.9 + 11.01 + 12.02 + 13.03
    });

    // const local real ...

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const local ~a := 1.2
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 1.2
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local const ~a := 1.2
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 1.2
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const local ~a
  exit(~a)
end on
)NKSP_CODE",
        .expectParseError = true // const local without assignment
    });

    runScript({
        .code = R"NKSP_CODE(
declare ~a := 1.2

function myFn
  declare const local ~a := 2.1
end function

on init
  call myFn
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 1.2
    });

    runScript({
        .code = R"NKSP_CODE(
declare ~a := 1.2
declare ~myFnRes

function myFn
  declare const local ~a := 2.1
  ~myFnRes := ~a
end function

on init
  call myFn
  exit(~myFnRes)
end on
)NKSP_CODE",
        .expectRealExitResult = 2.1
    });

    runScript({
        .code = R"NKSP_CODE(
declare ~fnARes
declare ~fnBRes
declare ~fnCRes
declare ~fnDRes

function fnA
  declare const local ~a := 1.0
  declare const local ~b := 2.1
  declare const local ~c := 3.2
  declare const local ~d := 4.3

  ~fnARes := ~a + ~b + ~c + ~d
end function

function fnB
  declare const local ~a := 5.4
  declare const local ~b := 6.5
  declare const local ~c := 7.6

  call fnA

  ~fnBRes := ~fnARes + ~a + ~b + ~c
end function

function fnC
  declare const local ~a := 8.7
  declare const local ~b := 9.8

  call fnB

  ~fnCRes := ~fnBRes + ~a + ~b
end function

function fnD
  declare const local ~a := 10.9

  call fnC

  ~fnDRes := ~fnCRes + ~a
end function

on init
  declare const local ~a := 11.01
  declare const local ~b := 12.02
  declare const local ~c := 13.03
  declare local ~d

  call fnD

  ~d := ~d + ~fnDRes + ~a + ~b + ~c

  exit(~d)
end on
)NKSP_CODE",
        .expectRealExitResult = 1.0 + 2.1 + 3.2 + 4.3 + 5.4 + 6.5 + 7.6 + 8.7 + 9.8 + 10.9 + 11.01 + 12.02 + 13.03
    });

    runScript({
        .code = R"NKSP_CODE(
declare ~fnARes
declare ~fnBRes
declare ~fnCRes
declare ~fnDRes

function fnA
  declare const local ~a := 1.0
  declare local ~b
  declare const local ~c := 3.2
  declare local ~d

  ~b := ~b + 2.1
  ~d := ~d + 4.3

  ~fnARes := ~a + ~b + ~c + ~d
end function

function fnB
  declare const local ~a := 5.4
  declare local ~b
  declare const local ~c := 7.6

  ~b := ~b + 6.5

  call fnA

  ~fnBRes := ~fnARes + ~a + ~b + ~c
end function

function fnC
  declare const local ~a := 8.7
  declare local ~b

  ~b := ~b + 9.8

  call fnB

  ~fnCRes := ~fnBRes + ~a + ~b
end function

function fnD
  declare const local ~a := 10.9

  call fnC

  ~fnDRes := ~fnCRes + ~a
end function

on init
  declare local ~a
  declare const local ~b := 12.02
  declare const local ~c := 13.03
  declare local ~d

  ~a := ~a + 11.01

  call fnD

  ~d := ~d + ~fnDRes + ~a + ~b + ~c

  exit(~d)
end on
)NKSP_CODE",
        .expectRealExitResult = 1.0 + 2.1 + 3.2 + 4.3 + 5.4 + 6.5 + 7.6 + 8.7 + 9.8 + 10.9 + 11.01 + 12.02 + 13.03
    });

    // std measurement units ...

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local ~a := 100.1
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 100.1,
        .expectExitResultUnitPrefix = { VM_NO_PREFIX },
        .expectExitResultUnit = VM_NO_UNIT
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const local ~a := 100.2
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 100.2,
        .expectExitResultUnitPrefix = { VM_NO_PREFIX },
        .expectExitResultUnit = VM_NO_UNIT
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local ~a := 100.3u
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 100.3,
        .expectExitResultUnitPrefix = { VM_MICRO },
        .expectExitResultUnit = VM_NO_UNIT
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const local ~a := 100.4u
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 100.4,
        .expectExitResultUnitPrefix = { VM_MICRO },
        .expectExitResultUnit = VM_NO_UNIT
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local ~a := 100.5us
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 100.5,
        .expectExitResultUnitPrefix = { VM_MICRO },
        .expectExitResultUnit = VM_SECOND
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const local ~a := 100.6us
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 100.6,
        .expectExitResultUnitPrefix = { VM_MICRO },
        .expectExitResultUnit = VM_SECOND
    });

    // 'final' ('!') operator tests ...

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local ~a := 150.1
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 150.1,
        .expectExitResultFinal = false
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const local ~a := 150.2
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 150.2,
        .expectExitResultFinal = false
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local ~a := !150.3
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 150.3,
        .expectExitResultFinal = true
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const local ~a := !150.4
  exit(~a)
end on
)NKSP_CODE",
        .expectRealExitResult = 150.4,
        .expectExitResultFinal = true
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

static void testLocalRealArrayVarDeclaration() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: local real-array var declaration\n";
    #endif

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local ?a[1]
  exit(?a[0])
end on
)NKSP_CODE",
        .expectRealExitResult = 0
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local ?a[3]
  exit(?a[0] + ?a[1] + ?a[2])
end on
)NKSP_CODE",
        .expectRealExitResult = 0
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local ?a[3]
  ?a[0] := ?a[0] + 1.2
  ?a[1] := ?a[1] + 2.3
  ?a[2] := ?a[2] + 3.4
  exit(?a[0] + ?a[1] + ?a[2])
end on
)NKSP_CODE",
        .expectRealExitResult = 1.2 + 2.3 + 3.4
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local ?a[3]
  ?a[0] := ?a[0] + 1.2
  ?a[1] := ?a[1] + 2.3
  ?a[2] := ?a[2] + 3.4
  exit(?a[0] & " " & ?a[1] & " " & ?a[2])
end on
)NKSP_CODE",
        .expectStringExitResult = "1.2 2.3 3.4"
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local ?a[3] := ( 1.2, 2.3, 3.4 )
  exit(?a[0] + ?a[1] + ?a[2])
end on
)NKSP_CODE",
        .expectRealExitResult = 1.2 + 2.3 + 3.4
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local ?a[3] := ( 1.2, 2.3, 3.4 )
  ?a[0] := ?a[0] + 10.1
  ?a[1] := ?a[1] + 11.2
  ?a[2] := ?a[2] + 12.3
  exit(?a[0] + ?a[1] + ?a[2])
end on
)NKSP_CODE",
        .expectRealExitResult = 1.2 + 2.3 + 3.4 + 10.1 + 11.2 + 12.3
    });

    runScript({
        .code = R"NKSP_CODE(
declare ?a[3] := ( 1.2, 2.3, 3.4 )

on init
  declare local ?a[3] := ( 4.5, 5.6, 6.7 )
  exit(?a[0] + ?a[1] + ?a[2])
end on
)NKSP_CODE",
        .expectRealExitResult = 4.5 + 5.6 + 6.7
    });

    runScript({
        .code = R"NKSP_CODE(
declare ?a[3] := ( 1.2, 2.3, 3.4 )

on init
  declare local ?a[3] := ( 4.5, 5.6, 6.7 )
  exit(?a[0] & " " & ?a[1] & " " & ?a[2])
end on
)NKSP_CODE",
        .expectStringExitResult = "4.5 5.6 6.7"
    });

    runScript({
        .code = R"NKSP_CODE(
declare ?a[3] := ( 1.2, 2.3, 3.4 )

function myFn
  declare local ?a[3] := ( 4.5, 5.6, 6.7 )
end function

on init
  call myFn
  exit(?a[0] + ?a[1] + ?a[2])
end on
)NKSP_CODE",
        .expectRealExitResult = 1.2 + 2.3 + 3.4
    });

    runScript({
        .code = R"NKSP_CODE(
declare ?a[3] := ( 1.2, 2.3, 3.4 )

function myFn
  declare local ?a[3] := ( 4.5, 5.6, 6.7 )
end function

on init
  call myFn
  exit(?a[0] & " " & ?a[1] & " " & ?a[2])
end on
)NKSP_CODE",
        .expectStringExitResult = "1.2 2.3 3.4"
    });

    runScript({
        .code = R"NKSP_CODE(
declare @fnARes

function fnA
  declare local ?a[3] := ( 1.0, 2.1, 3.2 )
  declare local ?b[3] := ( 4.3, 5.4, 6.5 )
  declare local ?c[3]

  ?c[0] := ?a[0] + ?b[0]
  ?c[1] := ?a[1] + ?b[1]
  ?c[2] := ?a[2] + ?b[2]

  @fnARes := @fnARes & ?c[0] & "-" & ?c[1] & "-" & ?c[2]
end function

on init
  call fnA
  exit(@fnARes)
end on
)NKSP_CODE",
        .expectStringExitResult = "5.3-7.5-9.7"
    });

    runScript({
        .code = R"NKSP_CODE(
declare ?fnARes[3]
declare ?fnBRes[3]

function fnA
  declare local ?a[3] := ( 1.0, 2.1, 3.2 )
  declare local ?b[3] := ( 4.3, 5.4, 6.5 )

  ?fnARes[0] := ?fnARes[0] + ?a[0] + ?b[0]
  ?fnARes[1] := ?fnARes[1] + ?a[1] + ?b[1]
  ?fnARes[2] := ?fnARes[2] + ?a[2] + ?b[2]
end function

function fnB
  declare local ?a[3] := ( 7.6, 8.7, 9.8 )
  declare local ?b[3] := ( 10.9, 11.01, 12.02 )
  declare local ?c[3]

  ?c[0] := ?c[0] + ?a[0] + ?b[0]
  ?c[1] := ?c[1] + ?a[1] + ?b[1]
  ?c[2] := ?c[2] + ?a[2] + ?b[2]

  call fnA

  ?fnBRes[0] := ?fnBRes[0] + ?c[0]
  ?fnBRes[1] := ?fnBRes[1] + ?c[1]
  ?fnBRes[2] := ?fnBRes[2] + ?c[2]
end function

on init
  declare local ?a[2]
  declare local @res

  ?a[0] := 13.03
  ?a[1] := 14.04

  call fnB

  @res := @res & ?fnARes[0] & "-" & ?fnARes[1] & "-" & ?fnARes[2] & ","
               & ?fnBRes[0] & "-" & ?fnBRes[1] & "-" & ?fnBRes[2] & ","
               & ?a[0] & "-" & ?a[1]

  exit(@res)
end on
)NKSP_CODE",
        .expectStringExitResult = "5.3-7.5-9.7,18.5-19.71-21.82,13.03-14.04"
    });

    // const local real array ...

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const local ?a[1] := ( 30.1 )
  exit(?a[0])
end on
)NKSP_CODE",
        .expectRealExitResult = 30.1
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local const ?a[1] := ( 30.2 )
  exit(?a[0])
end on
)NKSP_CODE",
        .expectRealExitResult = 30.2
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local const ?a[1]
  exit(?a[0])
end on
)NKSP_CODE",
        .expectParseError = true // const local without assignment
    });

    runScript({
        .code = R"NKSP_CODE(
declare ?a[3] := ( 1.2, 2.3, 3.4 )

function myFn
  declare const local ?a[3] := ( 4.5, 5.6, 6.7 )
end function

on init
  call myFn
  exit(?a[0] + ?a[1] + ?a[2])
end on
)NKSP_CODE",
        .expectRealExitResult = 1.2 + 2.3 + 3.4
    });

    runScript({
        .code = R"NKSP_CODE(
declare @fnARes

function fnA
  declare const local ?a[3] := ( 1.0, 2.1, 3.2 )
  declare const local ?b[3] := ( 4.3, 5.4, 6.5 )
  declare local ?c[3]

  ?c[0] := ?a[0] + ?b[0]
  ?c[1] := ?a[1] + ?b[1]
  ?c[2] := ?a[2] + ?b[2]

  @fnARes := @fnARes & ?c[0] & "-" & ?c[1] & "-" & ?c[2]
end function

on init
  call fnA
  exit(@fnARes)
end on
)NKSP_CODE",
        .expectStringExitResult = "5.3-7.5-9.7"
    });

    // std measurement units ...

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local ?a[3] := ( 1.2, 2.3, 3.4 )
  exit(?a[0] + ?a[1] + ?a[2])
end on
)NKSP_CODE",
        .expectRealExitResult = 1.2 + 2.3 + 3.4,
        .expectExitResultUnitPrefix = { VM_NO_PREFIX },
        .expectExitResultUnit = VM_NO_UNIT
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const local ?a[3] := ( 1.2, 2.3, 3.4 )
  exit(?a[0] + ?a[1] + ?a[2])
end on
)NKSP_CODE",
        .expectRealExitResult = 1.2 + 2.3 + 3.4,
        .expectExitResultUnitPrefix = { VM_NO_PREFIX },
        .expectExitResultUnit = VM_NO_UNIT
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local ?a[3] := ( 1.2mc, 2.3mc, 3.4mc )
  exit(?a[0] + ?a[1] + ?a[2])
end on
)NKSP_CODE",
        .expectRealExitResult = 1.2 + 2.3 + 3.4,
        .expectExitResultUnitPrefix = { VM_MILLI, VM_CENTI },
        .expectExitResultUnit = VM_NO_UNIT
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const local ?a[3] := ( 1.2mc, 2.3mc, 3.4mc )
  exit(?a[0] + ?a[1] + ?a[2])
end on
)NKSP_CODE",
        .expectRealExitResult = 1.2 + 2.3 + 3.4,
        .expectExitResultUnitPrefix = { VM_MILLI, VM_CENTI },
        .expectExitResultUnit = VM_NO_UNIT
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

static void testLocalStringVarDeclaration() {
    #if !SILENT_TEST
    std::cout << "UNIT TEST: local string var declaration\n";
    #endif

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local @a
  exit(@a)
end on
)NKSP_CODE",
        .expectStringExitResult = ""
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local @a := "hello"
  exit(@a)
end on
)NKSP_CODE",
        .expectStringExitResult = "hello"
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local @a
  @a := "hello"
  exit(@a)
end on
)NKSP_CODE",
        .expectStringExitResult = "hello"
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local @a
  @a := @a & "hello"
  exit(@a)
end on
)NKSP_CODE",
        .expectStringExitResult = "hello"
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local @a
  declare local @a
  exit(@a)
end on
)NKSP_CODE",
        .expectParseError = true // redeclaration of local variable
    });

    runScript({
        .code = R"NKSP_CODE(
declare local @a

on init
  exit(@a)
end on
)NKSP_CODE",
        .expectParseError = true // local variables cannot be declared in global scope
    });

    runScript({
        .code = R"NKSP_CODE(
declare @a := "foo"

on init
  declare local @a
  exit(@a)
end on
)NKSP_CODE",
        .expectStringExitResult = ""
    });

    runScript({
        .code = R"NKSP_CODE(
declare @a := "foo"

on init
  declare local @a := "bar"
  exit(@a)
end on
)NKSP_CODE",
        .expectStringExitResult = "bar"
    });

    runScript({
        .code = R"NKSP_CODE(
declare @a := "foo"

on init
  declare local @a
  @a := "bar"
  exit(@a)
end on
)NKSP_CODE",
        .expectStringExitResult = "bar"
    });

    runScript({
        .code = R"NKSP_CODE(
declare @a := "foo"

on init
  declare local @a
  @a := @a & "bar"
  exit(@a)
end on
)NKSP_CODE",
        .expectStringExitResult = "bar"
    });

    runScript({
        .code = R"NKSP_CODE(
declare @a := "foo"

function myFn
  declare local @a := "bar"
end function

on init
  call myFn
  exit(@a)
end on
)NKSP_CODE",
        .expectStringExitResult = "foo"
    });

    runScript({
        .code = R"NKSP_CODE(
declare @a := "foo"

function myFn
  declare local @a
  @a := "bar"
end function

on init
  call myFn
  exit(@a)
end on
)NKSP_CODE",
        .expectStringExitResult = "foo"
    });

    runScript({
        .code = R"NKSP_CODE(
declare @a

function myFn
  declare local @a := "bar"
end function

on init
  call myFn
  exit(@a)
end on
)NKSP_CODE",
        .expectStringExitResult = ""
    });

    runScript({
        .code = R"NKSP_CODE(
declare @a

function myFn
  declare local @a
  @a := "bar"
end function

on init
  call myFn
  exit(@a)
end on
)NKSP_CODE",
        .expectStringExitResult = ""
    });

    runScript({
        .code = R"NKSP_CODE(
declare @a
declare @b

function myFn
  declare local @a := "foo"
  @a := @a & "bar"
  @b := @a
end function

on init
  call myFn
  exit(@b)
end on
)NKSP_CODE",
        .expectStringExitResult = "foobar"
    });

    runScript({
        .code = R"NKSP_CODE(
declare @a := "bla"
declare @b

function myFn
  declare local @a
  @a := @a & "foo"
  @b := @a
end function

on init
  call myFn
  exit(@b)
end on
)NKSP_CODE",
        .expectStringExitResult = "foo"
    });

    runScript({
        .code = R"NKSP_CODE(
declare @fnARes
declare @fnBRes
declare @fnCRes
declare @fnDRes

function fnA
  declare local @a
  declare local @b
  declare local @c
  declare local @d

  @a := @a & "one"
  @b := @b & "two"
  @c := @c & "three"
  @d := @d & "four"

  @fnARes := @a & @b & @c & @d
end function

function fnB
  declare local @a
  declare local @b
  declare local @c

  call fnA

  @a := @a & "five"
  @b := @b & "six"
  @c := @c & "seven"

  @fnBRes := @fnARes & @a & @b & @c
end function

function fnC
  declare local @a
  declare local @b

  @a := @a & "eight"
  @b := @b & "nine"

  call fnB

  @fnCRes := @fnBRes & @a & @b
end function

function fnD
  declare local @a

  call fnC

  @a := @a & "ten"

  @fnDRes := @fnCRes & @a
end function

on init
  declare local @a
  declare local @b
  declare local @c
  declare local @d

  @a := @a & "eleven"

  call fnD

  @b := @b & "twelve"
  @c := @c & "thirteen"
  @d := @d & @fnDRes & @a & @b & @c

  exit(@d)
end on
)NKSP_CODE",
        .expectStringExitResult = "onetwothreefourfivesixseveneightnineteneleventwelvethirteen"
    });

    // const local string ...

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const local @a := "hello"
  exit(@a)
end on
)NKSP_CODE",
        .expectStringExitResult = "hello"
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare local const @a := "hello"
  exit(@a)
end on
)NKSP_CODE",
        .expectStringExitResult = "hello"
    });

    runScript({
        .code = R"NKSP_CODE(
on init
  declare const local @a
  exit(@a)
end on
)NKSP_CODE",
        .expectParseError = true // const local without assignment
    });

    runScript({
        .code = R"NKSP_CODE(
declare @a := "bla"
declare @b

function myFn
  declare const local @a := "foo"
  @b := @a
end function

on init
  call myFn
  exit(@a)
end on
)NKSP_CODE",
        .expectStringExitResult = "bla"
    });
    
    runScript({
        .code = R"NKSP_CODE(
declare @a := "bla"
declare @b

function myFn
  declare const local @a := "foo"
  @b := @a
end function

on init
  call myFn
  exit(@b)
end on
)NKSP_CODE",
        .expectStringExitResult = "foo"
    });

    runScript({
        .code = R"NKSP_CODE(
declare @fnARes
declare @fnBRes
declare @fnCRes
declare @fnDRes

function fnA
  declare local @a
  declare const local @b := "two"
  declare local @c
  declare const local @d := "four"

  @a := @a & "one"
  @c := @c & "three"

  @fnARes := @a & @b & @c & @d
end function

function fnB
  declare local @a
  declare local @b := "six"
  declare local @c

  call fnA

  @a := @a & "five"
  @c := @c & "seven"

  @fnBRes := @fnARes & @a & @b & @c
end function

function fnC
  declare const local @a := "eight"
  declare local @b

  @b := @b & "nine"

  call fnB

  @fnCRes := @fnBRes & @a & @b
end function

function fnD
  declare local @a := "ten"

  call fnC

  @fnDRes := @fnCRes & @a
end function

on init
  declare local @a
  declare const local @b := "twelve"
  declare local @c
  declare local @d

  @a := @a & "eleven"

  call fnD

  @c := @c & "thirteen"
  @d := @d & @fnDRes & @a & @b & @c

  exit(@d)
end on
)NKSP_CODE",
        .expectStringExitResult = "onetwothreefourfivesixseveneightnineteneleventwelvethirteen"
    });

    #if !SILENT_TEST
    std::cout << std::endl;
    #endif
}

#endif // NKSP_CORE_LANG_TEST_VARIABLES_H
