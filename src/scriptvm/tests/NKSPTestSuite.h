/*
 * Copyright (c) 2019 - 2026 Christian Schoenebeck
 *
 * http://www.linuxsampler.org
 *
 * This file is part of LinuxSampler and released under the same terms.
 * See README file for details.
 */

// This file contains the shared test environment for all automated test cases
// against the NKSP real-time instrument script engine.

#ifndef NKSP_TEST_SUITE_H
#define NKSP_TEST_SUITE_H

#include "../../common/global.h"
#include "../../common/optional.h"
#include "../../common/RTMath.h"
#include "../ScriptVM.h"
#include "../common.h"
#include <sstream>
#include <stdlib.h>
#include <time.h>
#include <assert.h>
#include <functional>
#include <memory>

#ifndef TEST_ASSERT
# define TEST_ASSERT assert
#endif

#define TEST_VERIFY(...) \
    if (!(__VA_ARGS__)) { \
        fprintf(stderr, "\n[ERROR]: The following NKSP test has failed:\n%s\n", \
               opt.code.c_str()); \
        fprintf(stderr, "Violated expectation for this failure was:\n\n  " #__VA_ARGS__ "\n\n"); \
        if (execCtx) \
            fprintf(stderr, "Actual exit() result was: %s\n\n", exitResAsStr(&*execCtx, result).c_str()); \
        fprintf(stderr, "The overall expectations for this failed NKSP test were:\n\n"); \
        printExpectations(opt); \
        fprintf(stderr, "\n"); \
    } \
    TEST_ASSERT(__VA_ARGS__); \

#define TEST_PRINT_BOOL_EXPECTATION(e) \
    printf(#e ": %s\n", (opt.e) ? "Yes" : "No"); \

#define TEST_PRINT_BOOL_EXPECTATION_OR(e,alt) \
    printf(#e ": %s", (opt.e || opt.alt) ? "Yes" : "No"); \
    if (!opt.e && opt.alt) { \
        printf(" (implied by " #alt ")"); \
    } \
    printf("\n"); \

#define TEST_PRINT_BOOL_EXPECTATION_OR2(e,alt1,alt2) \
    printf(#e ": %s", (opt.e || opt.alt1 || opt.alt2) ? "Yes" : "No"); \
    if (!opt.e) { \
        if (opt.alt1 && opt.alt2) { \
            printf(" (implied by " #alt1 " and " #alt2 ")"); \
        } else if (opt.alt1) { \
            printf(" (implied by " #alt1 ")"); \
        } else if (opt.alt2) { \
            printf(" (implied by " #alt2 ")"); \
        } \
    } \
    printf("\n"); \

#define TEST_PRINT_OPTIONAL_EXPECTATION_CONV(e,conv) \
    printf(#e ": %s\n", \
           (opt.e) ? conv(*opt.e).c_str() : "Not expected"); \

#define TEST_PRINT_OPTIONAL_EXPECTATION(e) \
    TEST_PRINT_OPTIONAL_EXPECTATION_CONV(e, std::to_string)

#define TEST_PRINT_OPTIONAL_BOOL_EXPECTATION(e) \
    TEST_PRINT_OPTIONAL_EXPECTATION_CONV(e, _boolToTrueFalseStr)

#define TEST_PRINT_OPTIONAL_STRING_EXPECTATION(e) \
    printf(#e ": %s\n", \
           (opt.e) ? ("\"" + *opt.e + "\"").c_str() : "Not expected"); \

#define TEST_PRINT_VECTOR_EXPECTATION_CONV(e,conv) \
    if (opt.e.empty()) { \
        printf(#e ": Not expected\n"); \
    } else { \
        printf(#e ": "); \
        for (size_t i = 0; i < opt.e.size(); ++i) { \
            printf("%s", conv(opt.e[i]).c_str()); \
            if (i < opt.e.size() - 1) printf(", "); \
        } \
        printf("\n"); \
    } \

#define TEST_PRINT_VECTOR_EXPECTATION(e) \
    TEST_PRINT_VECTOR_EXPECTATION_CONV(e, std::to_string)

using namespace LinuxSampler;
using namespace std;

struct RunScriptOpt {
    String code;
    bool expectParseError;
    bool expectParseWarning;
    bool expectRuntimeError;
    bool expectNoExitResult;
    bool expectExitResultIsInt;
    bool expectExitResultIsReal;
    bool prohibitExitFunctionArguments;
    optional<vmint> expectIntExitResult;
    optional<bool> expectBoolExitResult;
    optional<vmfloat> expectRealExitResult;
    optional<String> expectStringExitResult;
    vector<MetricPrefix_t> expectExitResultUnitPrefix;
    optional<StdUnit_t> expectExitResultUnit;
    optional<bool> expectExitResultFinal;
};

static std::string _boolToTrueFalseStr(bool b) {
    return b ? "to be 'true'" : "to be 'false'";
}

static void printExpectations(RunScriptOpt opt) {
    TEST_PRINT_BOOL_EXPECTATION(expectParseError);
    TEST_PRINT_BOOL_EXPECTATION(expectParseWarning);
    TEST_PRINT_BOOL_EXPECTATION(expectRuntimeError);
    TEST_PRINT_BOOL_EXPECTATION(expectNoExitResult);
    TEST_PRINT_BOOL_EXPECTATION_OR2(expectExitResultIsInt, /* Or: */ expectIntExitResult, expectBoolExitResult);
    TEST_PRINT_BOOL_EXPECTATION_OR(expectExitResultIsReal, /* Or: */ expectRealExitResult);
    TEST_PRINT_BOOL_EXPECTATION(prohibitExitFunctionArguments);
    TEST_PRINT_OPTIONAL_EXPECTATION(expectIntExitResult);
    TEST_PRINT_OPTIONAL_BOOL_EXPECTATION(expectBoolExitResult);
    TEST_PRINT_OPTIONAL_EXPECTATION(expectRealExitResult);
    TEST_PRINT_OPTIONAL_STRING_EXPECTATION(expectStringExitResult);
    TEST_PRINT_VECTOR_EXPECTATION_CONV(expectExitResultUnitPrefix, metricPrefixStr);
    TEST_PRINT_OPTIONAL_EXPECTATION_CONV(expectExitResultUnit, unitTypeStr);
    TEST_PRINT_OPTIONAL_EXPECTATION(expectExitResultFinal);
}

static String _appendStrBySep(const String& s1, const char* separator, const String& s2) {
    return s1.empty() ? s2 : s1 + separator + s2;
}

static String exitResAsStr(VMExecContext* execCtx, VMExecStatus_t execStatus) {
    if (execStatus != VM_EXEC_NOT_RUNNING) {
        String s;
        if (execStatus & VM_EXEC_RUNNING)
            s = "VM_EXEC_RUNNING";
        if (execStatus & VM_EXEC_SUSPENDED)
            s = _appendStrBySep(s, " | ", "VM_EXEC_SUSPENDED");
        if (execStatus & VM_EXEC_ERROR)
            s = _appendStrBySep(s, " | ", "VM_EXEC_ERROR");
        return s.empty() ? ToString(execStatus) : s;
    }
    VMExpr* resExpr = execCtx->exitResult();
    if (!resExpr) return "NULL";
    if (resExpr->exprType() == EMPTY_EXPR) return "(EMPTY_EXPR)";
    if (resExpr->exprType() == STRING_EXPR)
        return "\"" + resExpr->asString()->evalStr() + "\" (string)";
    return resExpr->evalCastToStr() + " (" + typeStr(resExpr->exprType()) + ")";
}

static void runScript(const RunScriptOpt& opt) {
    ScriptVM vm;
    vm.setDeploymentCase(VM_AUTOMATED_TESTS);
    vm.setAutoSuspendEnabled(false);
    if (!opt.prohibitExitFunctionArguments)
        vm.setExitResultEnabled(true);
    unique_ptr<VMParserContext> parserCtx(
        vm.loadScript(opt.code)
    );
    shared_ptr<VMExecContext> execCtx;
    vector<ParserIssue> errors = parserCtx->errors();
    vector<ParserIssue> warnings = parserCtx->warnings();
    VMExecStatus_t result = VM_EXEC_NOT_RUNNING;
    if (opt.expectParseError) {
        TEST_VERIFY(!errors.empty());
        return;
    } else {
        for (ParserIssue& err : errors) {
            err.dump();
        }
        TEST_VERIFY(errors.empty());
    }
    if (opt.expectParseWarning) {
        TEST_VERIFY(!warnings.empty());
    } else {
        for (ParserIssue& wrn : warnings) {
            wrn.dump();
        }
    }
    TEST_VERIFY(parserCtx->eventHandler(0));
    execCtx = shared_ptr<VMExecContext>(
        vm.createExecContext(&*parserCtx)
    );
    for (int i = 0; parserCtx->eventHandler(i); ++i) {
        VMEventHandler* handler = parserCtx->eventHandler(i);
        result = vm.exec(&*parserCtx, &*execCtx, handler);
        if (opt.expectRuntimeError) {
            TEST_VERIFY(result & VM_EXEC_ERROR);
        } else {
            TEST_VERIFY(!(result & VM_EXEC_ERROR));
        }
        if (opt.expectNoExitResult) {
            VMExpr* resExpr = execCtx->exitResult();
            TEST_VERIFY(!resExpr);
        }
        if (opt.expectExitResultIsInt) {
            VMExpr* resExpr = execCtx->exitResult();
            TEST_VERIFY(resExpr);
            TEST_VERIFY(resExpr->exprType() == INT_EXPR);
        }
        if (opt.expectExitResultIsReal) {
            VMExpr* resExpr = execCtx->exitResult();
            TEST_VERIFY(resExpr);
            TEST_VERIFY(resExpr->exprType() == REAL_EXPR);
        }
        if (opt.expectIntExitResult) {
            VMExpr* resExpr = execCtx->exitResult();
            TEST_VERIFY(resExpr);
            TEST_VERIFY(resExpr->exprType() == INT_EXPR);
            TEST_VERIFY(resExpr->asInt()->evalInt() == *opt.expectIntExitResult);
        }
        if (opt.expectRealExitResult) {
            VMExpr* resExpr = execCtx->exitResult();
            TEST_VERIFY(resExpr);
            TEST_VERIFY(resExpr->exprType() == REAL_EXPR);
            if (sizeof(vmfloat) == sizeof(float)) {
                TEST_VERIFY(RTMath::fEqual32(resExpr->asReal()->evalReal(), *opt.expectRealExitResult));
            } else {
                TEST_VERIFY(RTMath::fEqual64(resExpr->asReal()->evalReal(), *opt.expectRealExitResult));
            }
        }
        if (opt.expectBoolExitResult) {
            VMExpr* resExpr = execCtx->exitResult();
            TEST_VERIFY(resExpr);
            TEST_VERIFY(resExpr->exprType() == INT_EXPR);
            TEST_VERIFY(bool(resExpr->asInt()->evalInt()) == *opt.expectBoolExitResult);
        }
        if (opt.expectStringExitResult) {
            VMExpr* resExpr = execCtx->exitResult();
            TEST_VERIFY(resExpr);
            TEST_VERIFY(resExpr->exprType() == STRING_EXPR);
            TEST_VERIFY(resExpr->asString()->evalStr() == *opt.expectStringExitResult);
        }
        if (opt.expectExitResultUnit) {
            VMExpr* resExpr = execCtx->exitResult();
            TEST_VERIFY(resExpr);
            VMNumberExpr* numberExpr = resExpr->asNumber();
            TEST_VERIFY(numberExpr);
            TEST_VERIFY(numberExpr->unitType() == *opt.expectExitResultUnit);
        }
        if (!opt.expectExitResultUnitPrefix.empty()) {
            VMExpr* resExpr = execCtx->exitResult();
            TEST_VERIFY(resExpr);
            VMNumberExpr* numberExpr = resExpr->asNumber();
            TEST_VERIFY(numberExpr);
            auto prefixes = opt.expectExitResultUnitPrefix;
            if (*prefixes.rbegin() != VM_NO_PREFIX)
                prefixes.push_back(VM_NO_PREFIX); // VM_NO_PREFIX termination required by unitFactr() call
            vmfloat expectedFactor = VMUnit::unitFactor(&prefixes[0]);
            vmfloat actualFactor = numberExpr->unitFactor();
            if (sizeof(vmfloat) == sizeof(float)) {
                TEST_VERIFY(RTMath::fEqual32(expectedFactor, actualFactor));
            } else {
                TEST_VERIFY(RTMath::fEqual64(expectedFactor, actualFactor));
            }
        }
        if (opt.expectExitResultFinal) {
            VMExpr* resExpr = execCtx->exitResult();
            TEST_VERIFY(resExpr);
            VMNumberExpr* numberExpr = resExpr->asNumber();
            TEST_VERIFY(numberExpr);
            TEST_VERIFY(numberExpr->isFinal() == *opt.expectExitResultFinal);
        }
    }
}

#endif // NKSP_TEST_SUITE_H
