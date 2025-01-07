#!/bin/sh
#
# Generates the NKSP instrument script parser's C++ source files
# (parser.tab.h, parser.tab.cpp and scanner.cpp in and src/scriptvm/) according to the
# NKSP instrument script (BNF) grammar definition given by src/scriptvm/parser.y and
# the terminal symbol scanner/lexer defintion given by src/scriptvm/scanner.l

SCRIPTS_DIR=`dirname $0`
PARSER_SRC_DIR="$SCRIPTS_DIR/../src/scriptvm"

echo -n "Searching for lexer and parser generator..."

LEX_CMD=NONE
if which "flex" > /dev/null; then
    LEX_CMD=`which flex`
elif which "lex" > /dev/null; then
    LEX_CMD=`which lex`
else
    echo "Error: You need lex (or flex) to generate the NKSP instrument script parser !"
    exit -1
fi

BISON_CMD=NONE
if which "bison" > /dev/null; then
    bison_version=`bison --version | head -n 1 | sed -e 's/[^0-9.]*\([-0-9.]\+\)$/\1/'`
    bison_version_major=`echo $bison_version | cut -d. -f1`
    bison_version_minor=`echo $bison_version | cut -d. -f2`
    if [ "$bison_version_major" -gt "2" ]; then
        # Keep backward compatibility to Bison 2, therefore silence
        # Bison 3 warnings about deprecated features.
        # Treat all grammar conflicts as error.
        BISON_CMD="`which bison` -Wno-deprecated -Werror=conflicts-sr -Werror=conflicts-rr"
    else
        BISON_CMD=`which bison`
    fi
else
    echo "Error: You need GNU Bison to generate the NKSP instrument script parser !"
    exit -1
fi

echo "OK ($LEX_CMD, $BISON_CMD)"

echo -n "Generating NKSP instrument script parser ... "
(
    cd $PARSER_SRC_DIR

    $LEX_CMD scanner.l
    #mv -f lex.yy.c scanner.cpp
    mv -f lex.InstrScript_.c scanner.cpp 2>/dev/null

    $BISON_CMD -o parser.tab.cpp --defines=parser.tab.h parser.y
)
echo "Done"
