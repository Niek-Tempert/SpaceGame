#ifndef COMMON_ANSI_H
#define COMMON_ANSI_H

#include "helpers.h"

#define GET_MACRO(_1, _2, _3, _4, _5, _6, NAME, ...) NAME

#define ANSI_JOIN_1(a)                a
#define ANSI_JOIN_2(a, b)             a ";" b
#define ANSI_JOIN_3(a, b, c)          a ";" b ";" c
#define ANSI_JOIN_4(a, b, c, d)       a ";" b ";" c ";" d
#define ANSI_JOIN_5(a, b, c, d, e)    a ";" b ";" c ";" d ";" e
#define ANSI_JOIN_6(a, b, c, d, e, f) a ";" b ";" c ";" d ";" e ";" f

#define GET_ANSI_JOIN(...) GET_MACRO(__VA_ARGS__, \
    ANSI_JOIN_6, \
    ANSI_JOIN_5, \
    ANSI_JOIN_4, \
    ANSI_JOIN_3, \
    ANSI_JOIN_2, \
    ANSI_JOIN_1  \
)(__VA_ARGS__)

#define ANSI_ESC        "\x1b["
#define ANSI_JOIN(...)  GET_ANSI_JOIN(__VA_ARGS__)
#define ANSI_SGR(...)   ANSI_ESC ANSI_JOIN(__VA_ARGS__) "m"

#define SGR_RESET                   STR(0)

#define SGR_BOLD                    STR(1)
#define SGR_DIM                     STR(2)
#define SGR_ITALIC                  STR(3)
#define SGR_BLINK                   STR(5)
#define SGR_BLINK_RAPID             STR(6)
#define SGR_REVERSE                 STR(7)
#define SGR_HIDDEN                  STR(8)
#define SGR_STRIKE_THROUGH          STR(9)

#define SGR_UNDERLINE               STR(4)
#define SGR_DOUBLE_UNDERLINE        STR(21)
#define SGR_SQUIGGLY_UNDERLINE      "4:3"
#define SGR_DOTTED_UNDERLINE        "4:4"
#define SGR_DASHED_UNDERLINE        "4:5"
#define SGR_OVERLINE                STR(53)

#define SGR_NORMAL                  STR(22)
#define SGR_NO_ITALIC               STR(23)
#define SGR_NO_UNDERLINE            STR(24)
#define SGR_NO_BLINK                STR(25)
#define SGR_NO_REVERSE              STR(27)
#define SGR_SHOW                    STR(28)
#define SGR_NO_STRIKE_THROUGH       STR(29)

#define SGR_BLACK                   STR(30)
#define SGR_RED                     STR(31)
#define SGR_GREEN                   STR(32)
#define SGR_YELLOW                  STR(33)
#define SGR_BLUE                    STR(34)
#define SGR_PURPLE                  STR(35)
#define SGR_CYAN                    STR(36)
#define SGR_WHITE                   STR(37)

#define SGR_BRIGHT_BLACK            STR(90)
#define SGR_BRIGHT_RED              STR(91)
#define SGR_BRIGHT_GREEN            STR(92)
#define SGR_BRIGHT_YELLOW           STR(93)
#define SGR_BRIGHT_BLUE             STR(94)
#define SGR_BRIGHT_PURPLE           STR(95)
#define SGR_BRIGHT_CYAN             STR(96)
#define SGR_BRIGHT_WHITE            STR(97)

#define SGR_BG_BLACK                STR(40)
#define SGR_BG_RED                  STR(41)
#define SGR_BG_GREEN                STR(42)
#define SGR_BG_YELLOW               STR(43)
#define SGR_BG_BLUE                 STR(44)
#define SGR_BG_PURPLE               STR(45)
#define SGR_BG_CYAN                 STR(46)
#define SGR_BG_WHITE                STR(47)

#define SGR_BG_BRIGHT_BLACK         STR(100)
#define SGR_BG_BRIGHT_RED           STR(101)
#define SGR_BG_BRIGHT_GREEN         STR(102)
#define SGR_BG_BRIGHT_YELLOW        STR(103)
#define SGR_BG_BRIGHT_BLUE          STR(104)
#define SGR_BG_BRIGHT_PURPLE        STR(105)
#define SGR_BG_BRIGHT_CYAN          STR(106)
#define SGR_BG_BRIGHT_WHITE         STR(107)

#define SGR_RGB(r, g, b)            ANSI_JOIN(STR(38), STR(2), STR(r), STR(g), STR(b))
#define SGR_BG_RGB(r, g, b)         ANSI_JOIN(STR(48), STR(2), STR(r), STR(g), STR(b))
#define SGR_UNDERLINE_RGB(r, g, b)  ANSI_JOIN(STR(58), STR(2), STR(r), STR(g), STR(b))

#define SGR_COL_ID(id)              ANSI_JOIN(STR(38), STR(5), STR(id))
#define SGR_BG_COL_ID(id)           ANSI_JOIN(STR(48), STR(5), STR(id))
#define SGR_UNDERLINE_ID(id)        ANSI_JOIN(STR(58), STR(5), STR(id))

#define SGR_COL_RESET               STR(39)
#define SGR_BG_COL_RESET            STR(49)
#define SGR_UNDERLINE_COL_RESET     STR(59)

#define ANSI_RESET                  ANSI_SGR(SGR_RESET)

#define ANSI_CLEAR                  ANSI_ESC "2J"
#define ANSI_CLEAR_LINE             ANSI_ESC "2K"
#define ANSI_CLEAR_CUR_END          ANSI_ESC "0K"

#define ANSI_CUR_HOME               ANSI_ESC "H"
#define ANSI_CUR_MOVE(r, c)         ANSI_ESC ANSI_JOIN(STR(r), STR(c)) "H"
#define ANSI_CUR_UP(n)              ANSI_ESC STR(n) "A"
#define ANSI_CUR_DOWN(n)            ANSI_ESC STR(n) "B"
#define ANSI_CUR_FWD(n)             ANSI_ESC STR(n) "C"
#define ANSI_CUR_BACK(n)            ANSI_ESC STR(n) "D"

#define ANSI_CUR_NEXT_LINE(n)       ANSI_ESC STR(n) "E"
#define ANSI_CUR_PREV_LINE(n)       ANSI_ESC STR(n) "F"
#define ANSI_CUR_COL(n)             ANSI_ESC STR(n) "G"
#define ANSI_CUR_ROW(n)             ANSI_ESC STR(n) "d"

#define ANSI_CUR_HIDE               ANSI_ESC "?25l"
#define ANSI_CUR_SHOW               ANSI_ESC "?25h"
#define ANSI_CUR_SAVE               ANSI_ESC "s"
#define ANSI_CUR_RESTORE            ANSI_ESC "u"
#define ANSI_CUR_POS_REQUEST        ANSI_ESC "6n"
#define ANSI_CUR_BLINK              ANSI_ESC "?12h"
#define ANSI_CUR_STEADY             ANSI_ESC "?12l"
#define ANSI_CUR_BLOCK_BLINK        ANSI_ESC "1 q"
#define ANSI_CUR_BLOCK_STEADY       ANSI_ESC "2 q"
#define ANSI_CUR_UNDERLINE_BLINK    ANSI_ESC "3 q"
#define ANSI_CUR_UNDERLINE_STEADY   ANSI_ESC "4 q"
#define ANSI_CUR_BAR_BLINK          ANSI_ESC "5 q"
#define ANSI_CUR_BAR_STEADY         ANSI_ESC "6 q"
#define ANSI_CUR_DEFAULT            ANSI_ESC "0 q"

#endif
