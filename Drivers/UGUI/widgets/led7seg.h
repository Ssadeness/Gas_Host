/* -------------------------------------------------------------------------------- */
/* -- μGUI - Generic GUI module (C)Achim D?bler, 2015                            -- */
/* -------------------------------------------------------------------------------- */
// μGUI is a generic GUI module for embedded systems.
// This is a free software that is open for education, research and commercial
// developments under license policy of following terms.
//
//  Copyright (C) 2015, Achim D?bler, all rights reserved.
//  URL: http://www.embeddedlightning.com/
//
// * The μGUI module is a free software and there is NO WARRANTY.
// * No restriction on use. You can use, modify and redistribute it for
//   personal, non-profit or commercial products UNDER YOUR RESPONSIBILITY.
// * Redistributions of source code must retain the above copyright notice.
//
/* -------------------------------------------------------------------------------- */
#ifndef __LED7SEG_H
#define __LED7SEG_H

#include "stdint.h"
#include "ugui_config.h"

/* -------------------------------------------------------------------------------- */
/* -- LED7SEG OBJECT                                                             -- */
/* -------------------------------------------------------------------------------- */
#define MAX_LED7SEG     5// 数码管最大位数

/* Led7seg structure */
typedef struct
{
    UG_S8 zb;// zero blanking零消隐(内容为0时不显示)
    char show;// 数码管显示的内容([0x00-0x09]&[0x30-0x39]:数字0-9;[0x41-0x5A]:字母A-Z;[0x61-0x7A]:字母a-z)
    UG_S8 dot;// 数码管小数点
}UG_LED7SEG_SHOW;

typedef struct
{
    UG_U8 style;
    UG_COLOR fc;// 前景色
    UG_COLOR bc;// 背景色
    UG_S8 h_space;
    UG_S8 v_space;
    UG_U8 quantity;// 数码管位数
    UG_LED7SEG_SHOW show[MAX_LED7SEG];
    PolygonVertex segment[17][6];// 数码管各段多边形坐标(A1 A2...M N DP)
    UG_U8 width_std;//标准图样宽度
    UG_U8 height_std;//标准图样高度
}UG_LED7SEG;

/* Default led7seg IDs */
#define L7S_ID_0                        OBJ_ID_0
#define L7S_ID_1                        OBJ_ID_1
#define L7S_ID_2                        OBJ_ID_2
#define L7S_ID_3                        OBJ_ID_3

/* Led7seg style */
#define L7S_STYLE_2D                    (0<<0)
#define L7S_STYLE_3D                    (1<<0)
#define L7S_STYLE_BASE                  (0<<5)// 基本数码管(只显示0-9)
#define L7S_STYLE_ADVANCED              (1<<5)// 高级数码管(只显示0-9,a-z)

/* Led7seg zero blanking */
#define L7S_ZERO_BLANKING               0x01
#define L7S_NO_ZERO_BLANKING            0x00

/* Led7seg dot */
#define L7S_DOT                         0x01
#define L7S_NO_DOT                      0x00
/* -------------------------------------------------------------------------------- */
/* -- PROTOTYPES                                                                 -- */
/* -------------------------------------------------------------------------------- */
/* Led7seg functions */
UG_RESULT UG_Led7segCreate( UG_WINDOW* wnd, UG_LED7SEG* l7s, UG_U8 id, UG_U8 quantity, UG_S16 xs, UG_S16 ys, UG_U16 width, UG_U16 height );
UG_RESULT UG_Led7segDelete( UG_WINDOW* wnd, UG_U8 id );
UG_RESULT UG_Led7segShow( UG_WINDOW* wnd, UG_U8 id );
UG_RESULT UG_Led7segHide( UG_WINDOW* wnd, UG_U8 id );

UG_RESULT UG_Led7segSetForeColor( UG_WINDOW* wnd, UG_U8 id, UG_COLOR fc );
UG_RESULT UG_Led7segSetBackColor( UG_WINDOW* wnd, UG_U8 id, UG_COLOR bc );
UG_RESULT UG_Led7segSetOutlineColor( UG_WINDOW* wnd, UG_U8 id, UG_COLOR oc );
UG_RESULT UG_Led7segSetShowParam( UG_WINDOW* wnd, UG_U8 id, UG_U8 index, UG_LED7SEG_SHOW* showparam );
UG_RESULT UG_Led7segSetZeroBlank( UG_WINDOW* wnd, UG_U8 id, UG_U8 index, UG_S8 mode );
UG_RESULT UG_Led7segSetShow( UG_WINDOW* wnd, UG_U8 id, UG_U8 index, char show );
UG_RESULT UG_Led7segSetDot( UG_WINDOW* wnd, UG_U8 id, UG_U8 index, UG_S8 dot );
UG_RESULT UG_Led7segSetStyle( UG_WINDOW* wnd, UG_U8 id, UG_U8 style );
UG_RESULT UG_Led7segSetHSpace( UG_WINDOW* wnd, UG_U8 id, UG_S8 hs );
UG_RESULT UG_Led7segSetVSpace( UG_WINDOW* wnd, UG_U8 id, UG_S8 vs );

UG_COLOR UG_Led7segGetForeColor( UG_WINDOW* wnd, UG_U8 id );
UG_COLOR UG_Led7segGetBackColor( UG_WINDOW* wnd, UG_U8 id );
UG_COLOR UG_Led7segGetOutlineColor( UG_WINDOW* wnd, UG_U8 id );
UG_RESULT UG_Led7segGetShowParam( UG_WINDOW* wnd, UG_U8 id, UG_U8 index,UG_LED7SEG_SHOW* showparam );
UG_S8 UG_Led7segGetZeroBlank( UG_WINDOW* wnd, UG_U8 id, UG_U8 index );
char UG_Led7segGetShow( UG_WINDOW* wnd, UG_U8 id, UG_U8 index );
UG_S8 UG_Led7segGetDot( UG_WINDOW* wnd, UG_U8 id, UG_U8 index );
UG_U8 UG_Led7segGetStyle( UG_WINDOW* wnd, UG_U8 id );
UG_S8 UG_Led7segGetHSpace( UG_WINDOW* wnd, UG_U8 id );
UG_S8 UG_Led7segGetVSpace( UG_WINDOW* wnd, UG_U8 id );

#endif
