/*---------------------------------------------------------*\
| RGBController_MountainKeyboard.cpp                        |
|                                                           |
|   RGBController for Mountain keyboard                     |
|                                                           |
|   Soufian Batta                                  Jan 2023 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include "RGBControllerKeyNames.h"
#include "RGBController_Mountain60Keyboard.h"
<<<<<<< HEAD
#include "KeyboardLayoutManager.h"
#include "RGBControllerKeyNames.h"

using namespace std::chrono_literals;
=======
>>>>>>> 6273a68394045beae7cd4566be57e5f640218ebf

static const unsigned char mountain60_speed_values   [MOUNTAIN60_KEYBOARD_SPEED_MAX+1] = { 0x00,  0x19,  0x32,  0x4b,  0x64};

//0xFFFFFFFF indicates an unused entry in matrix
#define NA  0xFFFFFFFF

#define KEYBOARD_MATRIX_TKL_HEIGHT            5
#define KEYBOARD_MATRIX_TKL_WIDTH            15
#define KEYBOARD_MATRIX_TKL_KEYS_NO          64

#define KEYBOARD_MATRIX_NUM_HEIGHT            5
#define KEYBOARD_MATRIX_NUM_WIDTH             4
#define KEYBOARD_MATRIX_NUM_KEYS_NO          17

#define KEYBOARD_MATRIX_EDGE_TKL_HEIGHT       8
#define KEYBOARD_MATRIX_EDGE_TKL_WIDTH       18
#define KEYBOARD_MATRIX_EDGE_TKL_KEYS_NO     44

#define KEYBOARD_MATRIX_EDGE_NUMPAD_HEIGHT    8
#define KEYBOARD_MATRIX_EDGE_NUMPAD_WIDTH     7
#define KEYBOARD_MATRIX_EDGE_NUMPAD_KEYS_NO  22

#define KEYBOARD_MATRIX_KEYS_NO              (KEYBOARD_MATRIX_TKL_KEYS_NO + KEYBOARD_MATRIX_NUM_KEYS_NO)
#define KEYBOARD_MATRIX_EDGE_KEYS_NO         (KEYBOARD_MATRIX_EDGE_TKL_KEYS_NO + KEYBOARD_MATRIX_EDGE_NUMPAD_KEYS_NO)

<<<<<<< HEAD
#define KEYBOARD_KEY_INDEX_MAX_VALUE        191

=======
>>>>>>> 6273a68394045beae7cd4566be57e5f640218ebf
/*-------------------------------*\
| TODO: Detect detached keypad    |
\*-------------------------------*/

<<<<<<< HEAD
std::vector<unsigned int> mountain60_keyboard_key_id_values =
{
    /*  ESC    1     2     3     4     5     6     7     8     9     0     -    =   BSPC    */
        0,    22,   23,   24,   25,   26,   27,   28,   29,   30,   31,   32,   33,   34,
    /*  TAB    Q     W     E     R     T     Y     U     I     O     P     [     ]     \    */
        42,   43,   44,   45,   46,   47,   48,   49,   50,   51,   52,   53,   53,   55,
    /* CPLK    A     S     D     F     G     H     J     K     L     ;     "         ENTR   */
        63,   64,   65,   66,   67,   68,   69,   70,   71,   72,   73,   74,         76,
    /* LSFT    Z     X     C     V     B     N     M     ,     .     /   RSFT  ARWU   DEL   */
        84,   85,   86,   87,   88,   89,   90,   91,   92,   93,   2,   97,   94,   56,
    /* LCTL  LWIN  LALT               SPC              RALT  RFNC  FNC   ARWL  ARWD  ARWR   */
        105,  106,  107,                110,                  113,  115,  119,  120,  121,
};

layout_values mountain60_layout =
{
    mountain60_keyboard_key_id_values,
    {
        /*------------------------------------------*\
        |   No regional layout fix for the moment   |
        \*------------------------------------------*/
    },
};

keyboard_keymap_overlay_values  mountain60_keyboard_overlay =
    {
    KEYBOARD_SIZE::KEYBOARD_SIZE_SIXTY,
    mountain60_layout,
    {
        /*-------------------------------------------------------------------------------------------------------------*\
        | Edit Keys                                                                                                     |
        |   Zone,   Row,    Column,     Value,      Key,                        OpCode,                                 |
        \*-------------------------------------------------------------------------------------------------------------*/
        {   0,      4,      14,         121,        KEY_EN_RIGHT_ARROW,         KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      4,      13,         120,        KEY_EN_DOWN_ARROW,          KEYBOARD_OPCODE_SWAP_ONLY,              },
        {   0,      4,      12,         119,        KEY_EN_LEFT_ARROW,          KEYBOARD_OPCODE_SWAP_ONLY,              },
        {   0,      3,      13,          99,        KEY_EN_UP_ARROW,            KEYBOARD_OPCODE_SWAP_ONLY,              },
        {   0,      3,      12,          97,        KEY_EN_RIGHT_SHIFT,         KEYBOARD_OPCODE_SWAP_ONLY,              },
        {   0,      2,      13,          76,        KEY_EN_ANSI_ENTER,          KEYBOARD_OPCODE_SWAP_ONLY,              },
        {   0,      3,       0,          84,        KEY_EN_LEFT_SHIFT,          KEYBOARD_OPCODE_SWAP_ONLY,              },
        //upper edge
        {   0,      0,      0,          126,        "Edge 1",                   KEYBOARD_OPCODE_INSERT_ROW,             },
        {   0,      0,      1,          127,        "Edge 2",                   KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      0,      2,          128,        "Edge 3",                   KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      0,      3,          129,        "Edge 4",                   KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      0,      4,          130,        "Edge 5",                   KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      0,      5,          131,        "Edge 6",                   KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      0,      6,          132,        "Edge 7",                   KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      0,      7,          133,        "Edge 8",                   KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      0,      8,          134,        "Edge 9",                   KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      0,      9,          135,        "Edge 10",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      0,      10,         136,        "Edge 11",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      0,      11,         137,        "Edge 12",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      0,      12,         138,        "Edge 13",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      0,      13,         139,        "Edge 14",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      0,      14,         140,        "Edge 15",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      0,      15,         141,        "Edge 16",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        //down edge
        {   0,      6,      1,          163,        "Edge 38",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      6,      2,          162,        "Edge 37",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      6,      3,          161,        "Edge 36",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      6,      4,          160,        "Edge 35",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      6,      5,          159,        "Edge 34",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      6,      6,          158,        "Edge 33",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      6,      7,          157,        "Edge 32",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      6,      8,          156,        "Edge 31",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      6,      9,          155,        "Edge 30",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      6,      10,         154,        "Edge 29",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      6,      11,         153,        "Edge 28",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      6,      12,         152,        "Edge 27",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      6,      13,         151,        "Edge 26",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      6,      14,         150,        "Edge 25",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      6,      15,         149,        "Edge 24",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      6,      16,         148,        "Edge 23",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        //left edge
        {   0,      1,      0,          169,        "Edge 44",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      2,      0,          168,        "Edge 43",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      3,      0,          167,        "Edge 42",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      4,      0,          166,        "Edge 41",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      5,      0,          165,        "Edge 40",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      6,      0,          164,        "Edge 39",                  KEYBOARD_OPCODE_SWAP_ONLY,              },
        //right edge
        {   0,      0,      16,         142,        "Edge 17",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      1,      16,         143,        "Edge 18",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      2,      16,         144,        "Edge 19",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      3,      16,         145,        "Edge 20",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      4,      16,         146,        "Edge 21",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        {   0,      5,      16,         147,        "Edge 22",                  KEYBOARD_OPCODE_INSERT_SHIFT_RIGHT,     },
        //fix some layout that got shifted due to OPCODES
        {   0,      4,       3,          85,         KEY_EN_Z,                  KEYBOARD_OPCODE_SWAP_ONLY,              },
        {   0,      4,       4,          86,         KEY_EN_X,                  KEYBOARD_OPCODE_SWAP_ONLY,              },
        {   0,      4,       5,          87,         KEY_EN_C,                  KEYBOARD_OPCODE_SWAP_ONLY,              },
        {   0,      4,       6,          88,         KEY_EN_V,                  KEYBOARD_OPCODE_SWAP_ONLY,              },
        {   0,      4,       7,          89,         KEY_EN_B,                  KEYBOARD_OPCODE_SWAP_ONLY,              },
        {   0,      4,       8,          90,         KEY_EN_N,                  KEYBOARD_OPCODE_SWAP_ONLY,              },
        {   0,      4,       9,          91,         KEY_EN_M,                  KEYBOARD_OPCODE_SWAP_ONLY,              },
        {   0,      4,      10,          92,         KEY_EN_COMMA,              KEYBOARD_OPCODE_SWAP_ONLY,              },
        {   0,      4,      11,          93,         KEY_EN_PERIOD,             KEYBOARD_OPCODE_SWAP_ONLY,              },
        {   0,      2,      13,          54,         KEY_EN_RIGHT_BRACKET,      KEYBOARD_OPCODE_SWAP_ONLY,              },
        {   0,      4,      15,          56,         KEY_EN_DELETE,             KEYBOARD_OPCODE_SWAP_ONLY,              },
    }
};

=======
enum
{
    IDX_KEY_EN_ESCAPE       = 0,
    IDX_KEY_EN_UNUSED_1,
    IDX_KEY_EN_UNUSED_2,
    IDX_KEY_EN_UNUSED_3,
    IDX_KEY_EN_UNUSED_4,
    IDX_KEY_EN_UNUSED_5,
    IDX_KEY_EN_UNUSED_6,
    IDX_KEY_EN_UNUSED_7,
    IDX_KEY_EN_UNUSED_8,
    IDX_KEY_EN_UNUSED_9,
    IDX_KEY_EN_UNUSED_10,
    IDX_KEY_EN_UNUSED_11,
    IDX_KEY_EN_UNUSED_12,
    IDX_KEY_EN_UNUSED_13,
    IDX_KEY_EN_UNUSED_14,
    IDX_KEY_EN_UNUSED_15,
    IDX_KEY_EN_UNUSED_16,
    IDX_KEY_EN_UNUSED_17,
    IDX_KEY_EN_UNUSED_18,
    IDX_KEY_EN_UNUSED_19,
    IDX_KEY_EN_UNUSED_20,
    IDX_KEY_EN_UNUSED_21,
    IDX_KEY_EN_1,
    IDX_KEY_EN_2,
    IDX_KEY_EN_3,
    IDX_KEY_EN_4,
    IDX_KEY_EN_5,
    IDX_KEY_EN_6,
    IDX_KEY_EN_7,
    IDX_KEY_EN_8,
    IDX_KEY_EN_9,
    IDX_KEY_EN_0,
    IDX_KEY_EN_MINUS,
    IDX_KEY_EN_EQUALS,
    IDX_KEY_EN_BACKSPACE,
    IDX_KEY_EN_UNUSED_35,
    IDX_KEY_EN_UNUSED_36,
    IDX_KEY_EN_UNUSED_37,
    IDX_KEY_EN_NUMPAD_NUM_LOCK,
    IDX_KEY_EN_NUMPAD_SLASH,
    IDX_KEY_EN_NUMPAD_TIMES,
    IDX_KEY_EN_NUMPAD_MINUS,
    IDX_KEY_EN_TAB,
    IDX_KEY_EN_Q,
    IDX_KEY_EN_W,
    IDX_KEY_EN_E,
    IDX_KEY_EN_R,
    IDX_KEY_EN_T,
    IDX_KEY_EN_Y,
    IDX_KEY_EN_U,
    IDX_KEY_EN_I,
    IDX_KEY_EN_O,
    IDX_KEY_EN_P,
    IDX_KEY_EN_LEFT_BRACKET,
    IDX_KEY_EN_RIGHT_BRACKET,
    IDX_KEY_EN_ANSI_BACK_SLASH,
    IDX_KEY_EN_DELETE,
    IDX_KEY_EN_UNUSED_57,
    IDX_KEY_EN_UNUSED_58,
    IDX_KEY_EN_NUMPAD_7,
    IDX_KEY_EN_NUMPAD_8,
    IDX_KEY_EN_NUMPAD_9,
    IDX_KEY_EN_NUMPAD_PLUS,
    IDX_KEY_EN_CAPS_LOCK,
    IDX_KEY_EN_A,
    IDX_KEY_EN_S,
    IDX_KEY_EN_D,
    IDX_KEY_EN_F,
    IDX_KEY_EN_G,
    IDX_KEY_EN_H,
    IDX_KEY_EN_J,
    IDX_KEY_EN_K,
    IDX_KEY_EN_L,
    IDX_KEY_EN_SEMICOLON,
    IDX_KEY_EN_QUOTE,
    IDX_KEY_EN_ANSI_ENTER,
    IDX_KEY_EN_UNUSED_77,
    IDX_KEY_EN_UNUSED_78,
    IDX_KEY_EN_UNUSED_79,
    IDX_KEY_EN_NUMPAD_4,
    IDX_KEY_EN_NUMPAD_5,
    IDX_KEY_EN_NUMPAD_6,
    IDX_KEY_EN_UNUSED_83,
    IDX_KEY_EN_LEFT_SHIFT,
    IDX_KEY_EN_Z,
    IDX_KEY_EN_X,
    IDX_KEY_EN_C,
    IDX_KEY_EN_V,
    IDX_KEY_EN_B,
    IDX_KEY_EN_N,
    IDX_KEY_EN_M,
    IDX_KEY_EN_COMMA,
    IDX_KEY_EN_POINT,
    IDX_KEY_EN_SLASH,
    IDX_KEY_EN_UNUSED_95,
    IDX_KEY_EN_UNUSED_96,
    IDX_KEY_EN_RIGHT_SHIFT,
    IDX_KEY_EN_UNUSED_98,
    IDX_KEY_EN_ARROW_UP,
    IDX_KEY_EN_UNUSED_100,
    IDX_KEY_EN_NUMPAD_1,
    IDX_KEY_EN_NUMPAD_2,
    IDX_KEY_EN_NUMPAD_3,
    IDX_KEY_EN_UNUSED_104,
    IDX_KEY_EN_LEFT_CONTROL,
    IDX_KEY_EN_WINDOWS,
    IDX_KEY_EN_LEFT_ALT,
    IDX_KEY_EN_UNUSED_108,
    IDX_KEY_EN_UNUSED_109,
    IDX_KEY_EN_SPACEBAR,
    IDX_KEY_EN_UNUSED_111,
    IDX_KEY_EN_UNUSED_112,
    IDX_KEY_EN_RIGHT_ALT,
    IDX_KEY_EN_UNUSED_114,
    IDX_KEY_EN_FUNCTION,
    IDX_KEY_EN_UNUSED_116,
    IDX_KEY_EN_UNUSED_117,
    IDX_KEY_EN_UNUSED_118,
    IDX_KEY_EN_ARROW_LEFT,
    IDX_KEY_EN_ARROW_DOWN,
    IDX_KEY_EN_ARROW_RIGHT,
    IDX_KEY_EN_NUMPAD_0,
    IDX_KEY_EN_UNUSED_123,
    IDX_KEY_EN_NUMPAD_POINT,
    IDX_KEY_EN_NUMPAD_ENTER,
    IDX_KEY_EN_EDGE_126,
    IDX_KEY_EN_EDGE_127,
    IDX_KEY_EN_EDGE_128,
    IDX_KEY_EN_EDGE_129,
    IDX_KEY_EN_EDGE_130,
    IDX_KEY_EN_EDGE_131,
    IDX_KEY_EN_EDGE_132,
    IDX_KEY_EN_EDGE_133,
    IDX_KEY_EN_EDGE_134,
    IDX_KEY_EN_EDGE_135,
    IDX_KEY_EN_EDGE_136,
    IDX_KEY_EN_EDGE_137,
    IDX_KEY_EN_EDGE_138,
    IDX_KEY_EN_EDGE_139,
    IDX_KEY_EN_EDGE_140,
    IDX_KEY_EN_EDGE_141,
    IDX_KEY_EN_EDGE_142,
    IDX_KEY_EN_EDGE_143,
    IDX_KEY_EN_EDGE_144,
    IDX_KEY_EN_EDGE_145,
    IDX_KEY_EN_EDGE_146,
    IDX_KEY_EN_EDGE_147,
    IDX_KEY_EN_EDGE_148,
    IDX_KEY_EN_EDGE_149,
    IDX_KEY_EN_EDGE_150,
    IDX_KEY_EN_EDGE_151,
    IDX_KEY_EN_EDGE_152,
    IDX_KEY_EN_EDGE_153,
    IDX_KEY_EN_EDGE_154,
    IDX_KEY_EN_EDGE_155,
    IDX_KEY_EN_EDGE_156,
    IDX_KEY_EN_EDGE_157,
    IDX_KEY_EN_EDGE_158,
    IDX_KEY_EN_EDGE_159,
    IDX_KEY_EN_EDGE_160,
    IDX_KEY_EN_EDGE_161,
    IDX_KEY_EN_EDGE_162,
    IDX_KEY_EN_EDGE_163,
    IDX_KEY_EN_EDGE_164,
    IDX_KEY_EN_EDGE_165,
    IDX_KEY_EN_EDGE_166,
    IDX_KEY_EN_EDGE_167,
    IDX_KEY_EN_EDGE_168,
    IDX_KEY_EN_EDGE_169,
    IDX_KEY_EN_EDGE_170,
    IDX_KEY_EN_EDGE_171,
    IDX_KEY_EN_EDGE_172,
    IDX_KEY_EN_EDGE_173,
    IDX_KEY_EN_EDGE_174,
    IDX_KEY_EN_EDGE_175,
    IDX_KEY_EN_EDGE_176,
    IDX_KEY_EN_EDGE_177,
    IDX_KEY_EN_EDGE_178,
    IDX_KEY_EN_EDGE_179,
    IDX_KEY_EN_EDGE_180,
    IDX_KEY_EN_EDGE_181,
    IDX_KEY_EN_EDGE_182,
    IDX_KEY_EN_EDGE_183,
    IDX_KEY_EN_EDGE_184,
    IDX_KEY_EN_EDGE_185,
    IDX_KEY_EN_EDGE_186,
    IDX_KEY_EN_EDGE_187,
    IDX_KEY_EN_EDGE_188,
    IDX_KEY_EN_EDGE_189,
    IDX_KEY_EN_EDGE_190,
    IDX_KEY_EN_EDGE_191,

};

static unsigned int matrix60_tkl_map[KEYBOARD_MATRIX_TKL_HEIGHT][KEYBOARD_MATRIX_TKL_WIDTH] =
    {
        {   0,  5,  7,  12,  16,  20,  24,  29,  33,  37,  41,  46,  51,  NA,  59},
        {   1,  NA, 8,  13,  17,  21,  25,  30,  34,  38,  42,  47,  52,  56,  60},
        {   2,  NA, 9,  14,  18,  22,  26,  31,  35,  39,  43,  48,  53,  NA,  61},
        {   3,  NA, 10, 15,  19,  23,  27,  32,  36,  40,  44,  49,  54,  57,  62},
        {   4,  6,  11, NA,  NA,  NA,  28,  NA,  NA,  NA,  45,  50,  55,  58,  63}
};

static unsigned int matrix60_num_map[KEYBOARD_MATRIX_NUM_HEIGHT][KEYBOARD_MATRIX_NUM_WIDTH] = {
    {   0,   5,   9,  14 },
    {   1,   6,  10,  15 },
    {   2,   7,  11,  NA },
    {   3,   8,  12,  16 },
    {   4,  NA,  13,  NA } };

static unsigned int matrix60_edge_tkl_map[KEYBOARD_MATRIX_EDGE_TKL_HEIGHT][KEYBOARD_MATRIX_EDGE_TKL_WIDTH] =
    {
        { NA,  6,  8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32, 34, 36, NA },
        {  0, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, 38 },
        {  1, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, 49 },
        {  2, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, 40 },
        {  3, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, 41 },
        {  4, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, 42 },
        {  5, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, 43 },
        { NA,  7,  9, 11, 13, 15, 17, 19, 21, 23, 25, 27, 29, 31, 33, 35, 37, NA }
};

static unsigned int matrix60_edge_numpad_map[KEYBOARD_MATRIX_EDGE_NUMPAD_HEIGHT][KEYBOARD_MATRIX_EDGE_NUMPAD_WIDTH] =
    {
        { NA,  6,  8, 10, 12, 14, NA },
        {  0, NA, NA, NA, NA, NA, 16 },
        {  1, NA, NA, NA, NA, NA, 17 },
        {  2, NA, NA, NA, NA, NA, 18 },
        {  3, NA, NA, NA, NA, NA, 19 },
        {  4, NA, NA, NA, NA, NA, 20 },
        {  5, NA, NA, NA, NA, NA, 21 },
        { NA,  7,  9, 11, 13, 15, NA }
};

static unsigned int matrix60_tkl_map_lut[KEYBOARD_MATRIX_TKL_KEYS_NO] =
    {
        /*Column: 1*/   IDX_KEY_EN_ESCAPE,          IDX_KEY_EN_TAB,              IDX_KEY_EN_CAPS_LOCK,       IDX_KEY_EN_LEFT_SHIFT,      IDX_KEY_EN_LEFT_CONTROL,
        /*Column: 2*/   IDX_KEY_EN_1,                                                                                                    IDX_KEY_EN_WINDOWS,
        /*Column: 3*/   IDX_KEY_EN_2,               IDX_KEY_EN_Q,                IDX_KEY_EN_A,               IDX_KEY_EN_Z,               IDX_KEY_EN_LEFT_ALT,
        /*Column: 4*/   IDX_KEY_EN_3,               IDX_KEY_EN_W,                IDX_KEY_EN_S,               IDX_KEY_EN_X,
        /*Column: 5*/   IDX_KEY_EN_4,               IDX_KEY_EN_E,                IDX_KEY_EN_D,               IDX_KEY_EN_C,
        /*Column: 6*/   IDX_KEY_EN_5,               IDX_KEY_EN_R,                IDX_KEY_EN_F,               IDX_KEY_EN_V,
        /*Column: 7*/   IDX_KEY_EN_6,               IDX_KEY_EN_T,                IDX_KEY_EN_G,               IDX_KEY_EN_B,               IDX_KEY_EN_SPACEBAR,
        /*Column: 8*/   IDX_KEY_EN_7,               IDX_KEY_EN_Y,                IDX_KEY_EN_H,               IDX_KEY_EN_N,
        /*Column: 9*/   IDX_KEY_EN_8,               IDX_KEY_EN_U,                IDX_KEY_EN_J,               IDX_KEY_EN_M,
        /*Column: 10*/  IDX_KEY_EN_9,               IDX_KEY_EN_I,                IDX_KEY_EN_K,               IDX_KEY_EN_COMMA,
        /*Column: 11*/  IDX_KEY_EN_0,               IDX_KEY_EN_O,                IDX_KEY_EN_L,               IDX_KEY_EN_POINT,           IDX_KEY_EN_RIGHT_ALT,
        /*Column: 12*/  IDX_KEY_EN_MINUS,           IDX_KEY_EN_P,                IDX_KEY_EN_SEMICOLON,       IDX_KEY_EN_SLASH,           IDX_KEY_EN_FUNCTION,
        /*Column: 13*/  IDX_KEY_EN_EQUALS,          IDX_KEY_EN_LEFT_BRACKET,     IDX_KEY_EN_QUOTE,           IDX_KEY_EN_RIGHT_SHIFT,     IDX_KEY_EN_ARROW_LEFT,
        /*Column: 14*/                              IDX_KEY_EN_RIGHT_BRACKET,                                IDX_KEY_EN_ARROW_UP,        IDX_KEY_EN_ARROW_DOWN,
        /*Column: 15*/  IDX_KEY_EN_BACKSPACE,       IDX_KEY_EN_ANSI_BACK_SLASH,  IDX_KEY_EN_ANSI_ENTER,      IDX_KEY_EN_DELETE,          IDX_KEY_EN_ARROW_RIGHT
};

static unsigned int matrix60_num_map_lut[KEYBOARD_MATRIX_NUM_KEYS_NO] =
    {
        /*Column: 1*/   IDX_KEY_EN_NUMPAD_NUM_LOCK, IDX_KEY_EN_NUMPAD_7,         IDX_KEY_EN_NUMPAD_4,        IDX_KEY_EN_NUMPAD_1,        IDX_KEY_EN_NUMPAD_0,
        /*Column: 2*/   IDX_KEY_EN_NUMPAD_SLASH,    IDX_KEY_EN_NUMPAD_8,         IDX_KEY_EN_NUMPAD_5,        IDX_KEY_EN_NUMPAD_2,
        /*Column: 3*/   IDX_KEY_EN_NUMPAD_TIMES,    IDX_KEY_EN_NUMPAD_9,         IDX_KEY_EN_NUMPAD_6,        IDX_KEY_EN_NUMPAD_3,        IDX_KEY_EN_NUMPAD_POINT,
        /*Column: 4*/   IDX_KEY_EN_NUMPAD_MINUS,    IDX_KEY_EN_NUMPAD_PLUS,                                  IDX_KEY_EN_NUMPAD_ENTER
};

static unsigned int matrix60_edge_tkl_map_lut[KEYBOARD_MATRIX_EDGE_TKL_KEYS_NO] =
    {
        /*Column: 1*/                               IDX_KEY_EN_EDGE_169,        IDX_KEY_EN_EDGE_168,         IDX_KEY_EN_EDGE_167,        IDX_KEY_EN_EDGE_166,        IDX_KEY_EN_EDGE_165,        IDX_KEY_EN_EDGE_164,
        /*Column: 2*/   IDX_KEY_EN_EDGE_126,                                                                                                                                                                                IDX_KEY_EN_EDGE_163,
        /*Column: 3*/   IDX_KEY_EN_EDGE_127,                                                                                                                                                                                IDX_KEY_EN_EDGE_162,
        /*Column: 4*/   IDX_KEY_EN_EDGE_128,                                                                                                                                                                                IDX_KEY_EN_EDGE_161,
        /*Column: 5*/   IDX_KEY_EN_EDGE_129,                                                                                                                                                                                IDX_KEY_EN_EDGE_160,
        /*Column: 6*/   IDX_KEY_EN_EDGE_130,                                                                                                                                                                                IDX_KEY_EN_EDGE_159,
        /*Column: 7*/   IDX_KEY_EN_EDGE_131,                                                                                                                                                                                IDX_KEY_EN_EDGE_158,
        /*Column: 8*/   IDX_KEY_EN_EDGE_132,                                                                                                                                                                                IDX_KEY_EN_EDGE_157,
        /*Column: 9*/   IDX_KEY_EN_EDGE_133,                                                                                                                                                                                IDX_KEY_EN_EDGE_156,
        /*Column: 10*/  IDX_KEY_EN_EDGE_134,                                                                                                                                                                                IDX_KEY_EN_EDGE_155,
        /*Column: 11*/  IDX_KEY_EN_EDGE_135,                                                                                                                                                                                IDX_KEY_EN_EDGE_154,
        /*Column: 12*/  IDX_KEY_EN_EDGE_136,                                                                                                                                                                                IDX_KEY_EN_EDGE_153,
        /*Column: 13*/  IDX_KEY_EN_EDGE_137,                                                                                                                                                                                IDX_KEY_EN_EDGE_152,
        /*Column: 14*/  IDX_KEY_EN_EDGE_138,                                                                                                                                                                                IDX_KEY_EN_EDGE_151,
        /*Column: 15*/  IDX_KEY_EN_EDGE_138,                                                                                                                                                                                IDX_KEY_EN_EDGE_150,
        /*Column: 16*/  IDX_KEY_EN_EDGE_140,                                                                                                                                                                                IDX_KEY_EN_EDGE_149,
        /*Column: 17*/  IDX_KEY_EN_EDGE_141,                                                                                                                                                                                IDX_KEY_EN_EDGE_148,
        /*Column: 18*/                              IDX_KEY_EN_EDGE_142,        IDX_KEY_EN_EDGE_143,         IDX_KEY_EN_EDGE_144,        IDX_KEY_EN_EDGE_145,        IDX_KEY_EN_EDGE_146,        IDX_KEY_EN_EDGE_147
};

static unsigned int matrix60_edge_numpad_map_lut[KEYBOARD_MATRIX_EDGE_NUMPAD_KEYS_NO]=
    {
        /*Column: 1*/                               IDX_KEY_EN_EDGE_191,        IDX_KEY_EN_EDGE_190,         IDX_KEY_EN_EDGE_189,        IDX_KEY_EN_EDGE_188,        IDX_KEY_EN_EDGE_187,        IDX_KEY_EN_EDGE_186,
        /*Column: 2*/   IDX_KEY_EN_EDGE_170,                                                                                                                                                                                IDX_KEY_EN_EDGE_185,
        /*Column: 3*/   IDX_KEY_EN_EDGE_171,                                                                                                                                                                                IDX_KEY_EN_EDGE_184,
        /*Column: 4*/   IDX_KEY_EN_EDGE_172,                                                                                                                                                                                IDX_KEY_EN_EDGE_183,
        /*Column: 5*/   IDX_KEY_EN_EDGE_173,                                                                                                                                                                                IDX_KEY_EN_EDGE_182,
        /*Column: 6*/   IDX_KEY_EN_EDGE_174,                                                                                                                                                                                IDX_KEY_EN_EDGE_181,
        /*Column: 7*/                               IDX_KEY_EN_EDGE_175,        IDX_KEY_EN_EDGE_176,         IDX_KEY_EN_EDGE_177,        IDX_KEY_EN_EDGE_178,        IDX_KEY_EN_EDGE_179,        IDX_KEY_EN_EDGE_180,
};


>>>>>>> 6273a68394045beae7cd4566be57e5f640218ebf


/*---------------------------------------------------*\
| TODO: Figure out how to read RGB state              |
| TODO: separatee display brughness from backlight    |
\*---------------------------------------------------*/

typedef struct
{
    const char*     name;
    zone_type       type;
    unsigned int*   ptr;
    unsigned int*   ptr_lut;
    unsigned int    size;
    unsigned int    height;
    unsigned int    width;
} MOUNTAIN60_zone_t;

<<<<<<< HEAD
=======
static const MOUNTAIN60_zone_t zone_definitions[] =
    {
        {
            ZONE_EN_KEYBOARD,
            ZONE_TYPE_MATRIX,
            (unsigned int*)&matrix60_tkl_map,
            (unsigned int*)&matrix60_tkl_map_lut,
            KEYBOARD_MATRIX_TKL_KEYS_NO,
            KEYBOARD_MATRIX_TKL_HEIGHT,
            KEYBOARD_MATRIX_TKL_WIDTH
        },
        {
            "Numpad",
            ZONE_TYPE_MATRIX,
            (unsigned int*)&matrix60_num_map,
            (unsigned int*)&matrix60_num_map_lut,
            KEYBOARD_MATRIX_NUM_KEYS_NO,
            KEYBOARD_MATRIX_NUM_HEIGHT,
            KEYBOARD_MATRIX_NUM_WIDTH
        },
        {
            "Keyboard Edge",
            ZONE_TYPE_MATRIX,
            (unsigned int*)&matrix60_edge_tkl_map,
            (unsigned int*)&matrix60_edge_tkl_map_lut,
            KEYBOARD_MATRIX_EDGE_TKL_KEYS_NO,
            KEYBOARD_MATRIX_EDGE_TKL_HEIGHT,
            KEYBOARD_MATRIX_EDGE_TKL_WIDTH
        },
        {
            "Numpad Edge",
            ZONE_TYPE_MATRIX,
            (unsigned int*)&matrix60_edge_numpad_map,
            (unsigned int*)&matrix60_edge_numpad_map_lut,
            KEYBOARD_MATRIX_EDGE_NUMPAD_KEYS_NO,
            KEYBOARD_MATRIX_EDGE_NUMPAD_HEIGHT,
            KEYBOARD_MATRIX_EDGE_NUMPAD_WIDTH
        },
};

static const char *led_names[MOUNTAIN60_KEYBOARD_MAX_TRANSFER_COLORS] =
    {
        KEY_EN_ESCAPE,
        KEY_EN_BACK_TICK,
        KEY_EN_TAB,
        KEY_EN_CAPS_LOCK,
        KEY_EN_LEFT_SHIFT,
        KEY_EN_LEFT_CONTROL,
        KEY_EN_NUMPAD_LOCK,
        KEY_EN_NUMPAD_PLUS,
        KEY_EN_UNUSED,/*8*/
        KEY_EN_F1,
        KEY_EN_1, /*10*/
        KEY_EN_Q,
        KEY_EN_A,
        KEY_EN_UNUSED,/*13*/
        KEY_EN_LEFT_WINDOWS,
        KEY_EN_NUMPAD_TIMES,
        KEY_EN_NUMPAD_MINUS,
        KEY_EN_UNUSED,/*17*/
        KEY_EN_F2,
        KEY_EN_2,
        KEY_EN_W,
        KEY_EN_S,
        KEY_EN_Z,
        KEY_EN_LEFT_ALT,
        KEY_EN_NUMPAD_DIVIDE,
        KEY_EN_UNUSED,/*25*/
        KEY_EN_UNUSED,/*26*/
        KEY_EN_F3,
        KEY_EN_3,
        KEY_EN_E,
        KEY_EN_D,
        KEY_EN_X,
        KEY_EN_UNUSED,/*32*/
        KEY_EN_NUMPAD_ENTER,
        KEY_EN_NUMPAD_1,
        KEY_EN_UNUSED,/*35*/
        KEY_EN_F4,
        KEY_EN_4,
        KEY_EN_R,
        KEY_EN_F,
        KEY_EN_C,
        KEY_EN_SPACE,
        KEY_EN_NUMPAD_2,
        KEY_EN_NUMPAD_3,
        KEY_EN_UNUSED, /*44*/
        KEY_EN_F5,
        KEY_EN_5,
        KEY_EN_T,
        KEY_EN_G,
        KEY_EN_V,
        KEY_EN_UNUSED, /*50*/
        KEY_EN_NUMPAD_4,
        KEY_EN_NUMPAD_5,
        KEY_EN_UNUSED, /*53*/
        KEY_EN_F6,
        KEY_EN_6,
        KEY_EN_Y,
        KEY_EN_H,
        KEY_EN_B,
        KEY_EN_UNUSED, /*59*/
        KEY_EN_NUMPAD_6,
        KEY_EN_NUMPAD_7,
        KEY_EN_UNUSED, /*62*/
        KEY_EN_F7,
        KEY_EN_7,
        KEY_EN_U,
        KEY_EN_J,
        KEY_EN_N,
        KEY_EN_RIGHT_ALT,
        KEY_EN_NUMPAD_8,
        KEY_EN_NUMPAD_9,
        KEY_EN_UNUSED, /*71*/
        KEY_EN_F8,
        KEY_EN_8,
        KEY_EN_I,
        KEY_EN_K,
        KEY_EN_M,
        KEY_EN_RIGHT_WINDOWS,
        KEY_EN_NUMPAD_0,
        KEY_EN_NUMPAD_PERIOD,
        KEY_EN_UNUSED, /*80*/
        KEY_EN_F9,
        KEY_EN_9,
        KEY_EN_O,
        KEY_EN_L,
        KEY_EN_COMMA,
        KEY_EN_RIGHT_FUNCTION,
        KEY_EN_BACKSPACE,
        KEY_EN_DELETE,
        KEY_EN_UNUSED,/*89*/
        KEY_EN_F10,
        KEY_EN_0,
        KEY_EN_P,
        KEY_EN_SEMICOLON,
        KEY_EN_PERIOD,
        KEY_EN_RIGHT_CONTROL,
        KEY_EN_INSERT,
        KEY_EN_END,
        KEY_EN_UNUSED,/*98*/
        KEY_EN_F11,
        KEY_EN_MINUS,
        KEY_EN_LEFT_BRACKET,
        KEY_EN_QUOTE,
        KEY_EN_FORWARD_SLASH,
        KEY_EN_LEFT_ARROW,
        KEY_EN_HOME,
        KEY_EN_PAGE_DOWN,
        KEY_EN_UNUSED,/*107*/
        KEY_EN_F12,
        KEY_EN_EQUALS,
        KEY_EN_RIGHT_BRACKET,
        KEY_EN_UNUSED,/*111*/
        KEY_EN_UNUSED,/*112*/
        KEY_EN_DOWN_ARROW,
        KEY_EN_SCROLL_LOCK,
        KEY_EN_PAGE_UP,
        KEY_EN_UNUSED,/*116*/
        KEY_EN_PRINT_SCREEN,
        KEY_EN_UNUSED,/*118*/
        KEY_EN_ANSI_BACK_SLASH,
        KEY_EN_ANSI_ENTER,
        KEY_EN_RIGHT_SHIFT,
        KEY_EN_RIGHT_ARROW,
        KEY_EN_PAUSE_BREAK,
        KEY_EN_UP_ARROW,
};

/*static const char *led_names[MOUNTAIN60_KEYBOARD_MAX_TRANSFER_COLORS] =
    {
        KEY_EN_ESCAPE       = 0,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_1,
        KEY_EN_2,
        KEY_EN_3,
        KEY_EN_4,
        KEY_EN_5,
        KEY_EN_6,
        KEY_EN_7,
        KEY_EN_8,
        KEY_EN_9,
        KEY_EN_0,
        KEY_EN_MINUS,
        KEY_EN_EQUALS,
        KEY_EN_BACKSPACE,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_NUMPAD_LOCK,
        KEY_EN_NUMPAD_DIVIDE,
        KEY_EN_NUMPAD_TIMES,
        KEY_EN_NUMPAD_MINUS,
        KEY_EN_TAB,
        KEY_EN_Q,
        KEY_EN_W,
        KEY_EN_E,
        KEY_EN_R,
        KEY_EN_T,
        KEY_EN_Y,
        KEY_EN_U,
        KEY_EN_I,
        KEY_EN_O,
        KEY_EN_P,
        KEY_EN_LEFT_BRACKET,
        KEY_EN_RIGHT_BRACKET,
        KEY_EN_ANSI_BACK_SLASH,
        KEY_EN_DELETE,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_NUMPAD_7,
        KEY_EN_NUMPAD_8,
        KEY_EN_NUMPAD_9,
        KEY_EN_NUMPAD_PLUS,
        KEY_EN_CAPS_LOCK,
        KEY_EN_A,
        KEY_EN_S,
        KEY_EN_D,
        KEY_EN_F,
        KEY_EN_G,
        KEY_EN_H,
        KEY_EN_J,
        KEY_EN_K,
        KEY_EN_L,
        KEY_EN_SEMICOLON,
        KEY_EN_QUOTE,
        KEY_EN_ANSI_ENTER,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_NUMPAD_4,
        KEY_EN_NUMPAD_5,
        KEY_EN_NUMPAD_6,
        KEY_EN_UNUSED,
        KEY_EN_LEFT_SHIFT,
        KEY_EN_Z,
        KEY_EN_X,
        KEY_EN_C,
        KEY_EN_V,
        KEY_EN_B,
        KEY_EN_N,
        KEY_EN_M,
        KEY_EN_COMMA,
        KEY_EN_PERIOD,
        KEY_EN_FORWARD_SLASH,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_RIGHT_SHIFT,
        KEY_EN_UNUSED,
        KEY_EN_UP_ARROW,
        KEY_EN_UNUSED,
        KEY_EN_NUMPAD_1,
        KEY_EN_NUMPAD_2,
        KEY_EN_NUMPAD_3,
        KEY_EN_UNUSED,
        KEY_EN_LEFT_CONTROL,
        KEY_EN_LEFT_WINDOWS,
        KEY_EN_LEFT_ALT,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_SPACE,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_RIGHT_ALT,
        KEY_EN_UNUSED,
        KEY_EN_RIGHT_FUNCTION,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_UNUSED,
        KEY_EN_LEFT_ARROW,
        KEY_EN_DOWN_ARROW,
        KEY_EN_RIGHT_ARROW,
        KEY_EN_NUMPAD_0,
        KEY_EN_UNUSED,
        KEY_EN_NUMPAD_PERIOD,
        KEY_EN_NUMPAD_ENTER,
};*/

>>>>>>> 6273a68394045beae7cd4566be57e5f640218ebf
/**------------------------------------------------------------------*\
    @name Mountain Keyboard
    @category Keyboard
    @type USB
    @save :white_check_mark:
    @direct :rotating_light:
    @effects :white_check_mark:
    @detectors DetectMountainKeyboardControllers
    @comment
\*-------------------------------------------------------------------*/

RGBController_Mountain60Keyboard::RGBController_Mountain60Keyboard(Mountain60KeyboardController* controller_ptr)
{
    controller  = controller_ptr;

    name        = "Mountain Everest 60 Keyboard";
    vendor      = "Mountain";
    type        = DEVICE_TYPE_KEYBOARD;
    description = "Mountain Everest Keyboard 60%";
    location    = controller->GetDeviceLocation();
    serial      = controller->GetSerialString();

    mode Direct;
    Direct.name                         = "Direct";
    Direct.value                        = MOUNTAIN60_KEYBOARD_MODE_DIRECT;
    Direct.flags                        = MODE_FLAG_HAS_PER_LED_COLOR;
<<<<<<< HEAD
    Direct.brightness                   = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MAX;
=======
>>>>>>> 6273a68394045beae7cd4566be57e5f640218ebf
    Direct.color_mode                   = MODE_COLORS_PER_LED;
    modes.push_back(Direct);

    mode Custom;
    Custom.name                         = "Custom";
    Custom.value                        = MOUNTAIN60_KEYBOARD_MODE_DIRECT;
    Custom.flags                        = MODE_FLAG_HAS_PER_LED_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_MANUAL_SAVE;
    Custom.brightness_min               = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MIN;
    Custom.brightness                   = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MAX;
    Custom.brightness_max               = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MAX;
    Custom.color_mode                   = MODE_COLORS_PER_LED;
    modes.push_back(Custom);

    mode Off;
    Off.name                            = "Off";
    Off.value                           = MOUNTAIN60_KEYBOARD_MODE_OFF;
    Off.flags                           = MODE_FLAG_MANUAL_SAVE;
    Off.color_mode                      = MODE_COLORS_NONE;
    modes.push_back(Off);

    mode Static;
    Static.name                         = "Static";
    Static.value                        = MOUNTAIN60_KEYBOARD_MODE_STATIC;
    Static.flags                        = MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_MANUAL_SAVE;
    Static.brightness_min               = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MIN;
    Static.brightness                   = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MAX;
    Static.brightness_max               = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MAX;
    Static.color_mode                   = MODE_COLORS_MODE_SPECIFIC;
    Static.colors_min                   = 1;
    Static.colors_max                   = 1;
    Static.colors.resize(1);
    modes.push_back(Static);

    mode ColorWaveRainbow;
    ColorWaveRainbow.name               = "Rainbow Wave";
    ColorWaveRainbow.value              = MOUNTAIN60_KEYBOARD_MODE_COLOR_WAVE;
    ColorWaveRainbow.flags              = MODE_FLAG_HAS_RANDOM_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_DIRECTION_LR | MODE_FLAG_HAS_DIRECTION_UD | MODE_FLAG_MANUAL_SAVE;
    ColorWaveRainbow.brightness_min     = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MIN;
    ColorWaveRainbow.brightness         = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MAX;
    ColorWaveRainbow.brightness_max     = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MAX;
    ColorWaveRainbow.speed_min          = MOUNTAIN60_KEYBOARD_SPEED_MIN;
    ColorWaveRainbow.speed              = MOUNTAIN60_KEYBOARD_SPEED_DEFAULT;
    ColorWaveRainbow.speed_max          = MOUNTAIN60_KEYBOARD_SPEED_MAX;
    ColorWaveRainbow.color_mode         = MODE_COLORS_RANDOM;
    modes.push_back(ColorWaveRainbow);

    mode ColorWave;
    ColorWave.name                      = "ColorWave";
    ColorWave.value                     = MOUNTAIN60_KEYBOARD_MODE_COLOR_WAVE;
    ColorWave.flags                     = MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_DIRECTION_LR | MODE_FLAG_HAS_DIRECTION_UD | MODE_FLAG_MANUAL_SAVE;
    ColorWave.brightness_min            = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MIN;
    ColorWave.brightness                = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MAX;
    ColorWave.brightness_max            = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MAX;
    ColorWave.speed_min                 = MOUNTAIN60_KEYBOARD_SPEED_MIN;
    ColorWave.speed                     = MOUNTAIN60_KEYBOARD_SPEED_DEFAULT;
    ColorWave.speed_max                 = MOUNTAIN60_KEYBOARD_SPEED_MAX;
    ColorWave.colors_min                = 1;
    ColorWave.colors_max                = 2;
    ColorWave.colors.resize(2);
    ColorWave.color_mode                = MODE_COLORS_MODE_SPECIFIC;
    modes.push_back(ColorWave);

    mode Tornado;
    Tornado.name                        = "Tornado";
    Tornado.value                       = MOUNTAIN60_KEYBOARD_MODE_TORNADO;
    Tornado.flags                       = MODE_FLAG_HAS_RANDOM_COLOR | MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_DIRECTION_LR | MODE_FLAG_MANUAL_SAVE;
    Tornado.brightness_min              = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MIN;
    Tornado.brightness                  = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MAX;
    Tornado.brightness_max              = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MAX;
    Tornado.speed_min                   = MOUNTAIN60_KEYBOARD_SPEED_MIN;
    Tornado.speed                       = MOUNTAIN60_KEYBOARD_SPEED_DEFAULT;
    Tornado.speed_max                   = MOUNTAIN60_KEYBOARD_SPEED_MAX;
    Tornado.colors_min                  = 1;
    Tornado.colors_max                  = 1;
    Tornado.colors.resize(1);
<<<<<<< HEAD
    Tornado.color_mode                  = MODE_COLORS_MODE_SPECIFIC | MODE_COLORS_RANDOM;
=======
    Tornado.color_mode                  = MODE_COLORS_MODE_SPECIFIC;
>>>>>>> 6273a68394045beae7cd4566be57e5f640218ebf
    modes.push_back(Tornado);

    mode Breathing;
    Breathing.name                      = "Breathing";
    Breathing.value                     = MOUNTAIN60_KEYBOARD_MODE_BREATHING;
    Breathing.flags                     = MODE_FLAG_HAS_RANDOM_COLOR | MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED | MODE_FLAG_MANUAL_SAVE;
    Breathing.brightness_min            = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MIN;
    Breathing.brightness                = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MAX;
    Breathing.brightness_max            = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MAX;
    Breathing.speed_min                 = MOUNTAIN60_KEYBOARD_SPEED_MIN;
    Breathing.speed                     = MOUNTAIN60_KEYBOARD_SPEED_DEFAULT;
    Breathing.speed_max                 = MOUNTAIN60_KEYBOARD_SPEED_MAX;
    Breathing.colors_min                = 1;
    Breathing.colors_max                = 2;
    Breathing.colors.resize(2);
<<<<<<< HEAD
    Breathing.color_mode                = MODE_COLORS_MODE_SPECIFIC | MODE_COLORS_RANDOM;
=======
    Breathing.color_mode                = MODE_COLORS_MODE_SPECIFIC;
>>>>>>> 6273a68394045beae7cd4566be57e5f640218ebf
    modes.push_back(Breathing);

    mode Reactive;
    Reactive.name                       = "Reactive";
    Reactive.value                      = MOUNTAIN60_KEYBOARD_MODE_REACTIVE;
    Reactive.flags                      = MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED | MODE_FLAG_MANUAL_SAVE;
    Reactive.brightness_min             = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MIN;
    Reactive.brightness                 = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MAX;
    Reactive.brightness_max             = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MAX;
    Reactive.speed_min                  = MOUNTAIN60_KEYBOARD_SPEED_MIN;
    Reactive.speed                      = MOUNTAIN60_KEYBOARD_SPEED_DEFAULT;
    Reactive.speed_max                  = MOUNTAIN60_KEYBOARD_SPEED_MAX;
    Reactive.color_mode                 = MODE_COLORS_MODE_SPECIFIC;
    Reactive.colors_min                 = 1;
    Reactive.colors_max                 = 2;
    Reactive.colors.resize(2);
    modes.push_back(Reactive);

    mode Matrix;
    Matrix.name                         = "Matrix";
    Matrix.value                        = MOUNTAIN60_KEYBOARD_MODE_MATRIX;
    Matrix.flags                        = MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED | MODE_FLAG_MANUAL_SAVE;
    Matrix.brightness_min               = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MIN;
    Matrix.brightness                   = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MAX;
    Matrix.brightness_max               = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MAX;
    Matrix.speed_min                    = MOUNTAIN60_KEYBOARD_SPEED_MIN;
    Matrix.speed                        = MOUNTAIN60_KEYBOARD_SPEED_DEFAULT;
    Matrix.speed_max                    = MOUNTAIN60_KEYBOARD_SPEED_MAX;
    Matrix.color_mode                   = MODE_COLORS_MODE_SPECIFIC;
    Matrix.colors_min                   = 1;
    Matrix.colors_max                   = 2;
    Matrix.colors.resize(2);
    modes.push_back(Matrix);

    mode Yeti;
<<<<<<< HEAD
    Yeti.name                         = "Yeti";
    Yeti.value                        = MOUNTAIN60_KEYBOARD_MODE_YETI;
    Yeti.flags                        = MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED | MODE_FLAG_MANUAL_SAVE;
    Yeti.brightness_min               = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MIN;
    Yeti.brightness                   = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MAX;
    Yeti.brightness_max               = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MAX;
    Yeti.speed_min                    = MOUNTAIN60_KEYBOARD_SPEED_MIN;
    Yeti.speed                        = MOUNTAIN60_KEYBOARD_SPEED_DEFAULT;
    Yeti.speed_max                    = MOUNTAIN60_KEYBOARD_SPEED_MAX;
    Yeti.color_mode                   = MODE_COLORS_MODE_SPECIFIC;
    Yeti.colors_min                   = 1;
    Yeti.colors_max                   = 2;
    Yeti.colors.resize(2);
=======
    Matrix.name                         = "Yeti";
    Matrix.value                        = MOUNTAIN60_KEYBOARD_MODE_MATRIX;
    Matrix.flags                        = MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED | MODE_FLAG_MANUAL_SAVE;
    Matrix.brightness_min               = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MIN;
    Matrix.brightness                   = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MAX;
    Matrix.brightness_max               = MOUNTAIN60_KEYBOARD_BRIGHTNESS_MAX;
    Matrix.speed_min                    = MOUNTAIN60_KEYBOARD_SPEED_MIN;
    Matrix.speed                        = MOUNTAIN60_KEYBOARD_SPEED_DEFAULT;
    Matrix.speed_max                    = MOUNTAIN60_KEYBOARD_SPEED_MAX;
    Matrix.color_mode                   = MODE_COLORS_MODE_SPECIFIC;
    Matrix.colors_min                   = 1;
    Matrix.colors_max                   = 2;
    Matrix.colors.resize(2);
>>>>>>> 6273a68394045beae7cd4566be57e5f640218ebf
    modes.push_back(Yeti);

    SetupZones();

<<<<<<< HEAD
    /*-----------------------------------------------------*\
    |   The Mountain Everest 60 keyboard need to send a     |
    |   specific packet frequently so that leds get updated |
    \*-----------------------------------------------------*/

    mountaint_thread_running           = true;
    mountain_thread                    = new std::thread(&RGBController_Mountain60Keyboard::UpdateMountain, this);
=======
>>>>>>> 6273a68394045beae7cd4566be57e5f640218ebf
}

RGBController_Mountain60Keyboard::~RGBController_Mountain60Keyboard()
{
<<<<<<< HEAD
    mountaint_thread_running = false;
    mountain_thread->join();
    delete mountain_thread;

=======
>>>>>>> 6273a68394045beae7cd4566be57e5f640218ebf
    /*---------------------------------------------------------*\
    | Delete the matrix map                                     |
    \*---------------------------------------------------------*/
    for(unsigned int zone_index = 0; zone_index < zones.size(); zone_index++)
    {
<<<<<<< HEAD
        if(zones[zone_index].type == ZONE_TYPE_MATRIX)
=======
        if(zones[zone_index].matrix_map != NULL)
>>>>>>> 6273a68394045beae7cd4566be57e5f640218ebf
        {
            delete zones[zone_index].matrix_map;
        }
    }
<<<<<<< HEAD
=======

>>>>>>> 6273a68394045beae7cd4566be57e5f640218ebf
    delete controller;
}

void RGBController_Mountain60Keyboard::SetupZones()
{
<<<<<<< HEAD
    zone new_zone;

    new_zone.name               = "Mountain 60 - No Numpad";
    new_zone.type               = ZONE_TYPE_MATRIX;
    \
    KeyboardLayoutManager new_kb(KEYBOARD_LAYOUT_ANSI_QWERTY, KEYBOARD_SIZE_SIXTY, mountain60_layout);
    matrix_map_type * new_map   = new matrix_map_type;
    new_kb.ChangeKeys(mountain60_keyboard_overlay);

    new_zone.matrix_map         = new_map;
    new_zone.matrix_map->height = new_kb.GetRowCount();
    new_zone.matrix_map->width  = new_kb.GetColumnCount();
    new_zone.matrix_map->map    = new unsigned int[new_map->height * new_map->width];



    new_zone.leds_count         = new_kb.GetKeyCount();
    new_zone.leds_min           = new_zone.leds_count;
    new_zone.leds_max           = new_zone.leds_count;


    new_kb.GetKeyMap(new_map->map, KEYBOARD_MAP_FILL_TYPE_COUNT, new_map->height, new_map->width);

    for(unsigned int led_idx = 0; led_idx < new_zone.leds_count; led_idx++)
    {
        led new_led;

        new_led.name                = new_kb.GetKeyNameAt(led_idx);
        new_led.value               = new_kb.GetKeyValueAt(led_idx);
        leds.push_back(new_led);
    }

    zones.push_back(new_zone);
=======
    /*---------------------------------------------------------*\
    | Set up zones                                              |
    \*---------------------------------------------------------*/
    for(unsigned int zone_idx = 0; zone_idx < sizeof(zone_definitions)/sizeof(zone_definitions[0]); zone_idx++)
    {
        zone new_zone;

        new_zone.name                   = zone_definitions[zone_idx].name;
        new_zone.type                   = zone_definitions[zone_idx].type;
        new_zone.leds_min               = zone_definitions[zone_idx].size;
        new_zone.leds_max               = zone_definitions[zone_idx].size;
        new_zone.leds_count             = zone_definitions[zone_idx].size;
        new_zone.matrix_map             = new matrix_map_type;
        new_zone.matrix_map->height     = zone_definitions[zone_idx].height;
        new_zone.matrix_map->width      = zone_definitions[zone_idx].width;
        new_zone.matrix_map->map        = zone_definitions[zone_idx].ptr;
        zones.push_back(new_zone);
    }

    for(unsigned int zone_idx = 0; zone_idx < sizeof(zone_definitions)/sizeof(zone_definitions[0]); zone_idx++)
    {
        if (zone_definitions[zone_idx].ptr_lut)
        {
            for(unsigned int led_idx=0;led_idx<zones[zone_idx].leds_count;led_idx++)
            {
                led* new_led = new led();
                switch(zone_idx)
                {
                case 0:
                case 1:
                {
                    new_led->name = led_names[zone_definitions[zone_idx].ptr_lut[led_idx]];
                }
                break;

                case 2:
                case 3:
                {
                    new_led->name = zones[zone_idx].name + " LED:";
                    new_led->name.append(std::to_string(led_idx + 1));
                }
                break;

                case 4:
                {
                    new_led->name = zones[zone_idx].name + " LED";
                }
                break;
                default:
                    break;
                }
                leds.push_back(*new_led);
            }
        }
    }
>>>>>>> 6273a68394045beae7cd4566be57e5f640218ebf
    SetupColors();

    DeviceUpdateMode();
}

void RGBController_Mountain60Keyboard::ResizeZone(int /*zone*/, int /*new_size*/)
{
    /*---------------------------------------------------------*\
    | This device does not support resizing zones               |
    \*---------------------------------------------------------*/
}

void RGBController_Mountain60Keyboard::DeviceUpdate(const mode& current_mode)
{
    switch(current_mode.value)
    {
    case MOUNTAIN60_KEYBOARD_MODE_DIRECT:
    {
<<<<<<< HEAD
        unsigned char* color_data = new unsigned char[(leds.size()*4)];

        memset(color_data, 0xFF, (leds.size()*4));

        /*---------------------------------------------------------*\
        |   Filling the color_data vector with progressive index    |
        |   leaving space for RGB data                              |
        \*---------------------------------------------------------*/
        for(unsigned int led_idx = 0; led_idx < leds.size(); led_idx++)
        {
            const unsigned int idx = led_idx * 4;

            color_data[idx] = leds[led_idx].value;
            color_data[idx + 1] = RGBGetRValue(colors[led_idx]);
            color_data[idx + 2] = RGBGetGValue(colors[led_idx]);
            color_data[idx + 3] = RGBGetBValue(colors[led_idx]);
        }
        controller->SendDirect(false, current_mode.brightness, color_data, (leds.size()*4));

=======
        unsigned char color_data[MOUNTAIN60_KEYBOARD_TRANSFER_BUFFER_SIZE] = {0};

        for(unsigned int led_idx = 0; led_idx < colors.size(); led_idx++)
        {
            if(led_idx < zones[0].leds_count)
            {
                unsigned int zone_led_idx = led_idx;
                unsigned int idx = zone_definitions[0].ptr_lut[zone_led_idx];
                color_data[(4 * idx)] = idx;
                color_data[(4 * idx)+1] = RGBGetRValue(colors[led_idx]);
                color_data[(4 * idx)+2] = RGBGetGValue(colors[led_idx]);
                color_data[(4 * idx)+3] = RGBGetBValue(colors[led_idx]);
            }
            else if (led_idx < zones[0].leds_count + zones[1].leds_count)
            {
                unsigned int zone_led_idx = led_idx - zones[0].leds_count;
                unsigned int idx = zone_definitions[1].ptr_lut[zone_led_idx];
                color_data[(4 * idx)] = idx;
                color_data[(4 * idx)+1] = RGBGetRValue(colors[led_idx]);
                color_data[(4 * idx)+2] = RGBGetGValue(colors[led_idx]);
                color_data[(4 * idx)+3] = RGBGetBValue(colors[led_idx]);

            }
            else if (led_idx < zones[0].leds_count + zones[1].leds_count + zones[2].leds_count)
            {
                unsigned int zone_led_idx = led_idx - zones[0].leds_count - zones[1].leds_count;
                unsigned int idx = zone_definitions[2].ptr_lut[zone_led_idx];
                color_data[(4 * idx)] = idx;
                color_data[(4 * idx)+1] = RGBGetRValue(colors[led_idx]);
                color_data[(4 * idx)+2] = RGBGetGValue(colors[led_idx]);
                color_data[(4 * idx)+3] = RGBGetBValue(colors[led_idx]);
            }
            else if (led_idx < zones[0].leds_count + zones[1].leds_count + zones[2].leds_count + zones[3].leds_count)
            {
                unsigned int zone_led_idx = led_idx - zones[0].leds_count - zones[1].leds_count - zones[2].leds_count;
                unsigned int idx = zone_definitions[3].ptr_lut[zone_led_idx];
                color_data[(4 * idx)] = idx;
                color_data[(4 * idx)+1] = RGBGetRValue(colors[led_idx]);
                color_data[(4 * idx)+2] = RGBGetGValue(colors[led_idx]);
                color_data[(4 * idx)+3] = RGBGetBValue(colors[led_idx]);
            }

        }

        /*---------------------------------------------------------*\
            | Check if we running pseud DIRECT mode or CUSTOM one       |
            \*---------------------------------------------------------*/
        if(current_mode.flags & MODE_FLAG_MANUAL_SAVE)
        {
            controller->SendDirect(false, current_mode.brightness, color_data,MOUNTAIN60_KEYBOARD_TRANSFER_BUFFER_SIZE);
        }
        else
        {
            controller->SendDirect(true, current_mode.brightness, color_data,MOUNTAIN60_KEYBOARD_TRANSFER_BUFFER_SIZE);
        }
>>>>>>> 6273a68394045beae7cd4566be57e5f640218ebf
    }
    break;

    case MOUNTAIN60_KEYBOARD_MODE_OFF:
    {
        controller->SendOffCmd();
    }
    break;

    case MOUNTAIN60_KEYBOARD_MODE_STATIC:
    {
        M60_color_setup setup;

        setup.brightness        = current_mode.brightness;
        setup.mode.one_color.r  = RGBGetRValue(current_mode.colors[0]);
        setup.mode.one_color.g  = RGBGetGValue(current_mode.colors[0]);
        setup.mode.one_color.b  = RGBGetBValue(current_mode.colors[0]);

        controller->SendColorStaticCmd(setup);

    }
    break;

    case MOUNTAIN60_KEYBOARD_MODE_COLOR_WAVE:
    {
        M60_color_setup setup;

        setup.speed         = mountain60_speed_values[current_mode.speed];
        setup.direction     = ConvertDirection(current_mode.direction,false);
        setup.brightness    = current_mode.brightness;

        if(current_mode.color_mode == MODE_COLORS_MODE_SPECIFIC)
        {
            if(current_mode.colors.size() == 2)
            {
                setup.color_mode            = MOUNTAIN60_KEYBOARD_COLOR_MODE_DUAL;
                setup.mode.two_colors.r1    = RGBGetRValue(current_mode.colors[0]);
                setup.mode.two_colors.g1    = RGBGetGValue(current_mode.colors[0]);
                setup.mode.two_colors.b1    = RGBGetBValue(current_mode.colors[0]);
                setup.mode.two_colors.r2    = RGBGetRValue(current_mode.colors[1]);
                setup.mode.two_colors.g2    = RGBGetGValue(current_mode.colors[1]);
                setup.mode.two_colors.b2    = RGBGetBValue(current_mode.colors[1]);
            }
            else
            {
                if(current_mode.colors.size() == 1)
                {
                    setup.color_mode        = MOUNTAIN60_KEYBOARD_COLOR_MODE_SINGLE;
                    setup.mode.one_color.r  = RGBGetRValue(current_mode.colors[0]);
                    setup.mode.one_color.g  = RGBGetGValue(current_mode.colors[0]);
                    setup.mode.one_color.b  = RGBGetBValue(current_mode.colors[0]);
                }
            }
        }
        else
        {
            setup.color_mode    = MOUNTAIN60_KEYBOARD_COLOR_MODE_RAINBOW;
        }

        controller->SendColorWaveCmd(setup);
    }
    break;

    case MOUNTAIN60_KEYBOARD_MODE_TORNADO:
    {
        M60_color_setup setup;

        setup.speed      = mountain60_speed_values[current_mode.speed];
        setup.direction  = ConvertDirection(current_mode.direction,true);
        setup.brightness = current_mode.brightness;

        if(current_mode.color_mode == MODE_COLORS_MODE_SPECIFIC)
        {
            setup.color_mode        = MOUNTAIN60_KEYBOARD_COLOR_MODE_SINGLE;
            setup.mode.one_color.r  = RGBGetRValue(current_mode.colors[0]);
            setup.mode.one_color.g  = RGBGetGValue(current_mode.colors[0]);
            setup.mode.one_color.b  = RGBGetBValue(current_mode.colors[0]);
        }
        else
        {
            setup.color_mode    = MOUNTAIN60_KEYBOARD_COLOR_MODE_RAINBOW;
        }

        controller->SendColorTornadoCmd(setup);
    }
    break;

    case MOUNTAIN60_KEYBOARD_MODE_BREATHING:
    {
        M60_color_setup setup;

        setup.speed         = mountain60_speed_values[current_mode.speed];
        setup.brightness    = current_mode.brightness;

        if(current_mode.color_mode == MODE_COLORS_MODE_SPECIFIC)
        {
            if(current_mode.colors.size() == 2)
            {
                setup.color_mode            = MOUNTAIN60_KEYBOARD_COLOR_MODE_DUAL;
                setup.mode.two_colors.r1    = RGBGetRValue(current_mode.colors[0]);
                setup.mode.two_colors.g1    = RGBGetGValue(current_mode.colors[0]);
                setup.mode.two_colors.b1    = RGBGetBValue(current_mode.colors[0]);
                setup.mode.two_colors.r2    = RGBGetRValue(current_mode.colors[1]);
                setup.mode.two_colors.g2    = RGBGetGValue(current_mode.colors[1]);
                setup.mode.two_colors.b2    = RGBGetBValue(current_mode.colors[1]);
            }
            else
            {
                if(current_mode.colors.size() == 1)
                {
                    setup.color_mode        = MOUNTAIN60_KEYBOARD_COLOR_MODE_SINGLE;
                    setup.mode.one_color.r  = RGBGetRValue(current_mode.colors[0]);
                    setup.mode.one_color.g  = RGBGetGValue(current_mode.colors[0]);
                    setup.mode.one_color.b  = RGBGetBValue(current_mode.colors[0]);
                }
            }
        }
        else
        {
            setup.color_mode        = MOUNTAIN60_KEYBOARD_COLOR_MODE_RAINBOW;
        }

        controller->SendColorBreathingCmd(setup);
    }
    break;

    case MOUNTAIN60_KEYBOARD_MODE_MATRIX:
    {
        M60_color_setup setup;

        setup.speed       = mountain60_speed_values[current_mode.speed];
        setup.brightness  = current_mode.brightness;
        setup.mode.two_colors.r1    = RGBGetRValue(current_mode.colors[0]);
        setup.mode.two_colors.g1    = RGBGetGValue(current_mode.colors[0]);
        setup.mode.two_colors.b1    = RGBGetBValue(current_mode.colors[0]);
        setup.mode.two_colors.r2    = RGBGetRValue(current_mode.colors[1]);
        setup.mode.two_colors.g2    = RGBGetGValue(current_mode.colors[1]);
        setup.mode.two_colors.b2    = RGBGetBValue(current_mode.colors[1]);

        controller->SendColorMatrixCmd(setup);
    }
    break;
    case MOUNTAIN60_KEYBOARD_MODE_YETI:
    {
        M60_color_setup setup;

        setup.speed       = mountain60_speed_values[current_mode.speed];
        setup.brightness  = current_mode.brightness;
        setup.mode.two_colors.r1    = RGBGetRValue(current_mode.colors[0]);
        setup.mode.two_colors.g1    = RGBGetGValue(current_mode.colors[0]);
        setup.mode.two_colors.b1    = RGBGetBValue(current_mode.colors[0]);
        setup.mode.two_colors.r2    = RGBGetRValue(current_mode.colors[1]);
        setup.mode.two_colors.g2    = RGBGetGValue(current_mode.colors[1]);
        setup.mode.two_colors.b2    = RGBGetBValue(current_mode.colors[1]);

        controller->SendColorYetiCmd(setup);
    }
    break;

    case MOUNTAIN60_KEYBOARD_MODE_REACTIVE:
    {
        M60_color_setup setup;

        setup.speed         = mountain60_speed_values[current_mode.speed];
        setup.brightness    = current_mode.brightness;
        setup.mode.two_colors.r1    = RGBGetRValue(current_mode.colors[0]);
        setup.mode.two_colors.g1    = RGBGetGValue(current_mode.colors[0]);
        setup.mode.two_colors.b1    = RGBGetBValue(current_mode.colors[0]);
        setup.mode.two_colors.r2    = RGBGetRValue(current_mode.colors[1]);
        setup.mode.two_colors.g2    = RGBGetGValue(current_mode.colors[1]);
        setup.mode.two_colors.b2    = RGBGetBValue(current_mode.colors[1]);

        controller->SendColorReactiveCmd(setup);
    }
    break;

    default:
        break;
    }
}


void RGBController_Mountain60Keyboard::DeviceUpdateLEDs()
{
    mode current_mode = modes[active_mode];
    DeviceUpdate(current_mode);
}



void RGBController_Mountain60Keyboard::UpdateZoneLEDs(int /*zone*/)
{
    DeviceUpdateLEDs();
}

void RGBController_Mountain60Keyboard::UpdateSingleLED(int /*led*/)
{
    DeviceUpdateLEDs();
}

void RGBController_Mountain60Keyboard::DeviceUpdateMode()
{
    static int prv_mode =-1;

    mode current_mode = modes[active_mode];
    if(prv_mode != current_mode.value)
    {
        controller->SelectMode(current_mode.value);
        prv_mode = current_mode.value;
    }

    DeviceUpdate(current_mode);
}

unsigned char RGBController_Mountain60Keyboard::ConvertDirection(unsigned int direction, bool rotation)
{
    unsigned char ret;
    switch(direction)
    {
    case MODE_DIRECTION_LEFT:
    {
        ret = rotation?MOUNTAIN60_KEYBOARD_DIRECTION_ANTICLK:MOUNTAIN60_KEYBOARD_DIRECTION_LEFT;
    }
    break;

    case MODE_DIRECTION_RIGHT:
    {
        ret = rotation?MOUNTAIN60_KEYBOARD_DIRECTION_CLK:MOUNTAIN60_KEYBOARD_DIRECTION_RIGHT;
    }
    break;

    case MODE_DIRECTION_UP:
    {
        ret = MOUNTAIN60_KEYBOARD_DIRECTION_UP;
    }
    break;

    case MODE_DIRECTION_DOWN:
    {
        ret = MOUNTAIN60_KEYBOARD_DIRECTION_DOWN;
    }
    break;

    default:
    {
        ret = MOUNTAIN60_KEYBOARD_DIRECTION_LEFT;
    }
    break;
    }
    return ret;
}

void RGBController_Mountain60Keyboard::DeviceSaveMode()
{
    controller->SaveData(modes[active_mode].value);
}
<<<<<<< HEAD

void RGBController_Mountain60Keyboard::UpdateMountain()
{
    while (mountaint_thread_running.load())
    {
        controller->Keep_Alive();
        std::this_thread::sleep_for(MOUNTAIN60_KEEP_LIVE_PERIOD);
    }
}
=======
>>>>>>> 6273a68394045beae7cd4566be57e5f640218ebf
