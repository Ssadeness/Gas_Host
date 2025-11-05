/* -------------------------------------------------------------------------------- */
/* -- uGUI - Generic GUI module (C)Achim D?bler, 2015                            -- */
/* -------------------------------------------------------------------------------- */
// uGUI is a generic GUI module for embedded systems.
// This is a free software that is open for education, research and commercial
// developments under license policy of following terms.
//
//  Copyright (C) 2015, Achim D?bler, all rights reserved.
//  URL: http://www.embeddedlightning.com/
//
// * The uGUI module is a free software and there is NO WARRANTY.
// * No restriction on use. You can use, modify and redistribute it for
//   personal, non-profit or commercial products UNDER YOUR RESPONSIBILITY.
// * Redistributions of source code must retain the above copyright notice.
//
/* -------------------------------------------------------------------------------- */
#include "ugui.h"
#include "ugui_core.h"
#include "widgets/window.h"
#include "widgets/led7seg.h"

/* -------------------------------------------------------------------------------- */
/* -- LED7SEG 标准图样坐标原点在左下角                                           -- */
/* -------------------------------------------------------------------------------- */
#define STANDARD_WIDTH  61.0f// 标准图样宽度
#define STANDARD_HIGH   74.0f// 标准图样高度

static const PolygonVertex LED7SEG_ALL[] = {
    {20,74}, {36,74}, {35,67}, {18,67}, {16,71}, {16,71},// A1
    {38,74}, {55,74}, {57,71}, {53,67}, {37,67}, {37,67},// A2
    {59,70}, {61,66}, {57,42}, {52,38}, {49,41}, {53,64},// B
    {52,35}, {55,32}, {51, 8}, {46, 4}, {43,10}, {47,32},// C
    { 7, 7}, {24, 7}, {23, 0}, { 6, 0}, { 4, 3}, { 4, 3},// D1
    {26, 7}, {43, 7}, {45, 3}, {42, 0}, {25, 0}, {25, 0},// D2
    { 4,32}, { 9,35}, {12,32}, { 8,10}, { 3, 4}, { 0, 7},// E
    { 9,66}, {15,69}, {17,64}, {13,42}, { 9,38}, { 5,41},// F
    {15,40}, {30,40}, {29,34}, {13,34}, {11,37}, {11,37},// G1
    {32,40}, {48,40}, {50,37}, {46,34}, {31,34}, {31,34},// G2
    {18,56}, {20,65}, {22,65}, {27,45}, {28,42}, {22,42},// H
    {28,46}, {31,65}, {39,65}, {36,46}, {33,42}, {30,42},// J
    {35,42}, {49,65}, {51,65}, {50,56}, {41,42}, {41,42},// K
    {33,32}, {39,32}, {43,17}, {41, 9}, {39, 9}, {34,29},// L
    {28,32}, {31,32}, {32,27}, {29, 9}, {21, 9}, {25,27},// M
    {20,32}, {26,32}, {12, 9}, { 9, 9}, {11,17}, {11,17},// N
    {54, 8}, {58, 8}, {60, 4}, {58, 0}, {54, 0}, {52, 4}// DP
    };

/* -------------------------------------------------------------------------------- */
/* -- LED7SEG 显示段码                                                           -- */
/* -- 段对应关系:A1[0],A2[1],B[2], C[3], D1[4],D2[5],E[6], F[7]                  -- */
/* --            G1[8],G2[9],H[10],J[11],K[12],L[13],M[14],N[15]                 -- */
/* -------------------------------------------------------------------------------- */
/*共阴: 0,1,2,3,4,5,6,7,8,9,*/
static const UG_U16 LED7SEG_SEGCODE_NUM[10]  =  {0x00FF,0x000C,0x0377,0x033F,0x038C,0x03BB,0x03FB,0x000F,0x03FF,0x03BF};
/*共阴: a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,*/
static const UG_U16 LED7SEG_SEGCODE_LOWER[26] = {0x037F,0x41D0,0x0150,0x4970,0x03F7,0x4B02,0x4993,0x41C0,0x4402,0x4810,\
                                                 0x7800,0x4831,0x4348,0x4140,0x4150,0x09C1,0x4981,0x11C0,0x4191,0x4B20,\
                                                 0x4070,0x8040,0xA048,0xB400,0x062C,0x8110,};
/*共阴: A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T,U,V,W,X,Y,Z,*/
static const UG_U16 LED7SEG_SEGCODE_UPPER[26] = {0x03CF,0x4A3F,0x00F3,0x483F,0x03F3,0x03C3,0x02FB,0x03CC,0x4833,0x4813,\
                                                 0x31C0,0x00F0,0x54CC,0x24CC,0x00FF,0x03C7,0x20FF,0x23C7,0x063B,0x4803,\
                                                 0x00FC,0x90C0,0xA0CC,0xB400,0x5400,0x9033,};

/* Static functions */
static void _UG_Led7segUpdate(UG_WINDOW* wnd, UG_OBJECT* obj);

/* -------------------------------------------------------------------------------- */
/* -- LED7SEG FUNCTIONS                                                          -- */
/* -------------------------------------------------------------------------------- */
UG_RESULT UG_Led7segCreate( UG_WINDOW* wnd, UG_LED7SEG* l7s, UG_U8 id, UG_U8 quantity, UG_S16 xs, UG_S16 ys, UG_U16 width, UG_U16 height )
{
    UG_OBJECT* obj;
    UG_U8 i,j;
    float ratio_x, ratio_y;// 相对标准图样的倍率

    obj = _UG_GetFreeObject( wnd );
    if ( obj == NULL ) return UG_RESULT_FAIL;

    /* 初始化对象特定的参数 */
    l7s->style = L7S_STYLE_ADVANCED;
    l7s->bc = wnd->bc;
    l7s->fc = C_RED;
    l7s->h_space = 2;
    l7s->v_space = 0;
    if ( quantity > MAX_LED7SEG ) quantity = MAX_LED7SEG;
    l7s->quantity = quantity;
    for(i=0;i<quantity;i++)
    {
        l7s->show[i].dot = L7S_NO_DOT;
        l7s->show[i].show = 0xFF;
        l7s->show[i].zb = L7S_NO_ZERO_BLANKING;  
    }
    ratio_x = ((width / quantity)  - l7s->h_space) / STANDARD_WIDTH;
    ratio_y = (height - l7s->v_space) / STANDARD_HIGH;
    l7s->width_std = STANDARD_WIDTH * ratio_x;// 实际显示的标准图样宽度
    l7s->height_std = STANDARD_HIGH * ratio_y;// 实际显示的标准图样高度
    for(j=0;j<17;j++)// 17个段
    {
        for(i=0;i<6;i++)// 每段6个顶点
        {
            l7s->segment[j][i].x = LED7SEG_ALL[j*6+i].x * ratio_x;// 生成实际显示的标准图样
            l7s->segment[j][i].y = (STANDARD_HIGH - LED7SEG_ALL[j*6+i].y) * ratio_y;// 调整坐标原点位置
        }
    }
    
    /* Initialize standard object parameters */
    obj->update = _UG_Led7segUpdate;
    obj->touch_state = OBJ_TOUCH_STATE_INIT;
    obj->type = OBJ_TYPE_LED7SEG;
    obj->event = OBJ_EVENT_NONE;
    obj->a_rel.xs = xs;
    obj->a_rel.ys = ys;
    obj->a_rel.xe = xs + width - 1;
    obj->a_rel.ye = ys + height - 1;
    obj->a_abs.xs = -1;
    obj->a_abs.ys = -1;
    obj->a_abs.xe = -1;
    obj->a_abs.ye = -1;
    obj->id = id;
    obj->state |= OBJ_STATE_VISIBLE | OBJ_STATE_REDRAW | OBJ_STATE_VALID;
    obj->data = (void*)l7s;

    /* Update function: Do your thing! */
    obj->state &= ~OBJ_STATE_FREE;

    return UG_RESULT_OK;
}

UG_RESULT UG_Led7segDelete( UG_WINDOW* wnd, UG_U8 id )
{
    return _UG_DeleteObject( wnd, OBJ_TYPE_LED7SEG, id );
}

UG_RESULT UG_Led7segShow( UG_WINDOW* wnd, UG_U8 id )
{
    UG_OBJECT* obj=NULL;

    obj = _UG_SearchObject( wnd, OBJ_TYPE_LED7SEG, id );
    if ( obj == NULL ) return UG_RESULT_FAIL;

    obj->state |= OBJ_STATE_VISIBLE;
    obj->state |= OBJ_STATE_UPDATE | OBJ_STATE_REDRAW;

    return UG_RESULT_OK;
}

UG_RESULT UG_Led7segHide( UG_WINDOW* wnd, UG_U8 id )
{
    UG_OBJECT* obj=NULL;

    obj = _UG_SearchObject( wnd, OBJ_TYPE_LED7SEG, id );
    if ( obj == NULL ) return UG_RESULT_FAIL;

    obj->state &= ~OBJ_STATE_VISIBLE;
    obj->state |= OBJ_STATE_UPDATE;

    return UG_RESULT_OK;
}

UG_RESULT UG_Led7segSetForeColor( UG_WINDOW* wnd, UG_U8 id, UG_COLOR fc )
{
    UG_OBJECT* obj=NULL;
    UG_LED7SEG* l7s=NULL;

    obj = _UG_SearchObject( wnd, OBJ_TYPE_LED7SEG, id );
    if ( obj == NULL ) return UG_RESULT_FAIL;

    l7s = (UG_LED7SEG*)(obj->data);
    l7s->fc = fc;
    obj->state |= OBJ_STATE_UPDATE | OBJ_STATE_REDRAW;

    return UG_RESULT_OK;
}

UG_RESULT UG_Led7segSetBackColor( UG_WINDOW* wnd, UG_U8 id, UG_COLOR bc )
{
    UG_OBJECT* obj=NULL;
    UG_LED7SEG* l7s=NULL;

    obj = _UG_SearchObject( wnd, OBJ_TYPE_LED7SEG, id );
    if ( obj == NULL ) return UG_RESULT_FAIL;

    l7s = (UG_LED7SEG*)(obj->data);
    l7s->bc = bc;
    obj->state |= OBJ_STATE_UPDATE | OBJ_STATE_REDRAW;

    return UG_RESULT_OK;
}

UG_RESULT UG_Led7segSetShowParam( UG_WINDOW* wnd, UG_U8 id, UG_U8 index, UG_LED7SEG_SHOW* showparam )
{
    UG_OBJECT* obj=NULL;
    UG_LED7SEG* l7s=NULL;

    obj = _UG_SearchObject( wnd, OBJ_TYPE_LED7SEG, id );
    if ( obj == NULL ) return UG_RESULT_FAIL;

    l7s = (UG_LED7SEG*)(obj->data);
    if ( index >= l7s->quantity) return UG_RESULT_FAIL;
    
    l7s->show[index].show = showparam->show;
    l7s->show[index].dot = showparam->dot;
    l7s->show[index].zb = showparam->zb;
    obj->state |= OBJ_STATE_UPDATE | OBJ_STATE_REDRAW;

    return UG_RESULT_OK;
}

UG_RESULT UG_Led7segSetZeroBlank( UG_WINDOW* wnd, UG_U8 id, UG_U8 index, UG_S8 zeroblank )
{
    UG_OBJECT* obj=NULL;
    UG_LED7SEG* l7s=NULL;

    obj = _UG_SearchObject( wnd, OBJ_TYPE_LED7SEG, id );
    if ( obj == NULL ) return UG_RESULT_FAIL;

    l7s = (UG_LED7SEG*)(obj->data);
    if ( index >= l7s->quantity) return UG_RESULT_FAIL;
    
    l7s->show[index].zb = zeroblank;
    obj->state |= OBJ_STATE_UPDATE | OBJ_STATE_REDRAW;

    return UG_RESULT_OK;
}

UG_RESULT UG_Led7segSetShow( UG_WINDOW* wnd, UG_U8 id, UG_U8 index, char show )
{
    UG_OBJECT* obj=NULL;
    UG_LED7SEG* l7s=NULL;

    obj = _UG_SearchObject( wnd, OBJ_TYPE_LED7SEG, id );
    if ( obj == NULL ) return UG_RESULT_FAIL;

    l7s = (UG_LED7SEG*)(obj->data);
    if ( index >= l7s->quantity) return UG_RESULT_FAIL;
    
    l7s->show[index].show = show;
    obj->state |= OBJ_STATE_UPDATE | OBJ_STATE_REDRAW;

    return UG_RESULT_OK;
}

UG_RESULT UG_Led7segSetDot( UG_WINDOW* wnd, UG_U8 id, UG_U8 index, UG_S8 dot )
{
    UG_OBJECT* obj=NULL;
    UG_LED7SEG* l7s=NULL;

    obj = _UG_SearchObject( wnd, OBJ_TYPE_LED7SEG, id );
    if ( obj == NULL ) return UG_RESULT_FAIL;

    l7s = (UG_LED7SEG*)(obj->data);
    if ( index >= l7s->quantity) return UG_RESULT_FAIL;
    
    l7s->show[index].dot = dot;
    obj->state |= OBJ_STATE_UPDATE | OBJ_STATE_REDRAW;

    return UG_RESULT_OK;
}

UG_RESULT UG_Led7segSetStyle( UG_WINDOW* wnd, UG_U8 id, UG_U8 style )
{
    UG_OBJECT* obj=NULL;
    UG_LED7SEG* l7s=NULL;

    obj = _UG_SearchObject( wnd, OBJ_TYPE_LED7SEG, id );
    if ( obj == NULL ) return UG_RESULT_FAIL;

    l7s = (UG_LED7SEG*)(obj->data);

    /* Select color scheme */
    l7s->style &= ~(L7S_STYLE_ADVANCED);
    if ( style & L7S_STYLE_ADVANCED )
    {
        l7s->style |= L7S_STYLE_ADVANCED;
    }

    obj->state |= OBJ_STATE_UPDATE | OBJ_STATE_REDRAW;

    return UG_RESULT_OK;
}

UG_RESULT UG_Led7segSetHSpace( UG_WINDOW* wnd, UG_U8 id, UG_S8 hs )
{
    UG_OBJECT* obj=NULL;
    UG_LED7SEG* l7s=NULL;
    float ratio_x, ratio_y;// 相对标准图样的倍率
    UG_U16 width, height;
    UG_U8 i,j;

    obj = _UG_SearchObject( wnd, OBJ_TYPE_LED7SEG, id );
    if ( obj == NULL ) return UG_RESULT_FAIL;

    l7s = (UG_LED7SEG*)(obj->data);
    l7s->h_space = hs;
    obj->state |= OBJ_STATE_UPDATE | OBJ_STATE_REDRAW;
    
    width = obj->a_rel.xe - obj->a_rel.xs + 1;
    height = obj->a_rel.ye - obj->a_rel.ys + 1;
    ratio_x = ((width - (2 * l7s->h_space)) / l7s->quantity) / STANDARD_WIDTH;
    ratio_y = (height - (2 * l7s->v_space)) / STANDARD_HIGH;
    l7s->width_std = STANDARD_WIDTH * ratio_x;// 实际显示的标准图样宽度
    l7s->height_std = STANDARD_HIGH * ratio_y;// 实际显示的标准图样高度
    for(j=0;j<17;j++)// 17个段
    {
        for(i=0;i<6;i++)// 每段6个顶点
        {
            l7s->segment[j][i].x = LED7SEG_ALL[j*6+i].x * ratio_x;// 生成实际显示的标准图样
            l7s->segment[j][i].y = (STANDARD_HIGH - LED7SEG_ALL[j*6+i].y) * ratio_y;// 调整坐标原点位置
        }
    }
    
    return UG_RESULT_OK;
}

UG_RESULT UG_Led7segSetVSpace( UG_WINDOW* wnd, UG_U8 id, UG_S8 vs )
{
    UG_OBJECT* obj=NULL;
    UG_LED7SEG* l7s=NULL;
    float ratio_x, ratio_y;// 相对标准图样的倍率
    UG_U16 width, height;
    UG_U8 i,j;

    obj = _UG_SearchObject( wnd, OBJ_TYPE_LED7SEG, id );
    if ( obj == NULL ) return UG_RESULT_FAIL;

    l7s = (UG_LED7SEG*)(obj->data);
    l7s->v_space = vs;
    obj->state |= OBJ_STATE_UPDATE | OBJ_STATE_REDRAW;
    
    width = obj->a_rel.xe - obj->a_rel.xs + 1;
    height = obj->a_rel.ye - obj->a_rel.ys + 1;
    ratio_x = ((width - (2 * l7s->h_space)) / l7s->quantity) / STANDARD_WIDTH;
    ratio_y = (height - (2 * l7s->v_space)) / STANDARD_HIGH;
    l7s->width_std = STANDARD_WIDTH * ratio_x;// 实际显示的标准图样宽度
    l7s->height_std = STANDARD_HIGH * ratio_y;// 实际显示的标准图样高度
    for(j=0;j<17;j++)// 17个段
    {
        for(i=0;i<6;i++)// 每段6个顶点
        {
            l7s->segment[j][i].x = LED7SEG_ALL[j*6+i].x * ratio_x;// 生成实际显示的标准图样
            l7s->segment[j][i].y = (STANDARD_HIGH - LED7SEG_ALL[j*6+i].y) * ratio_y;// 调整坐标原点位置
        }
    }
    
    return UG_RESULT_OK;
}

UG_COLOR UG_Led7segGetForeColor( UG_WINDOW* wnd, UG_U8 id )
{
    UG_OBJECT* obj=NULL;
    UG_LED7SEG* l7s=NULL;
    UG_COLOR c = C_BLACK;

    obj = _UG_SearchObject( wnd, OBJ_TYPE_LED7SEG, id );
    if ( obj != NULL )
    {
        l7s = (UG_LED7SEG*)(obj->data);
        c = l7s->fc;
    }
    return c;
}

UG_COLOR UG_Led7segGetBackColor( UG_WINDOW* wnd, UG_U8 id )
{
    UG_OBJECT* obj=NULL;
    UG_LED7SEG* l7s=NULL;
    UG_COLOR c = C_BLACK;

    obj = _UG_SearchObject( wnd, OBJ_TYPE_LED7SEG, id );
    if ( obj != NULL )
    {
        l7s = (UG_LED7SEG*)(obj->data);
        c = l7s->bc;
    }
    return c;
}

UG_RESULT UG_Led7segGetShowParam( UG_WINDOW* wnd, UG_U8 id, UG_U8 index, UG_LED7SEG_SHOW* showparam )
{
    UG_OBJECT* obj=NULL;
    UG_LED7SEG* l7s=NULL;

    obj = _UG_SearchObject( wnd, OBJ_TYPE_LED7SEG, id );
    if ( obj == NULL ) return UG_RESULT_FAIL;

    l7s = (UG_LED7SEG*)(obj->data);
    if ( index >= l7s->quantity) return UG_RESULT_FAIL;
    
    showparam->dot = l7s->show[index].dot;
    showparam->show = l7s->show[index].show;
    showparam->zb = l7s->show[index].zb;

    return UG_RESULT_OK;
}

UG_S8 UG_Led7segGetZeroBlank( UG_WINDOW* wnd, UG_U8 id, UG_U8 index )
{
    UG_OBJECT* obj=NULL;
    UG_LED7SEG* l7s=NULL;
    UG_S8 zb = UG_RESULT_FAIL;

    obj = _UG_SearchObject( wnd, OBJ_TYPE_LED7SEG, id );
    if ( obj != NULL )
    {
        l7s = (UG_LED7SEG*)(obj->data);
        if ( index < l7s->quantity)
        {
            zb = l7s->show[index].zb;
        }
    }
    return zb;
}

char UG_Led7segGetShow( UG_WINDOW* wnd, UG_U8 id, UG_U8 index )
{
    UG_OBJECT* obj=NULL;
    UG_LED7SEG* l7s=NULL;
    UG_S8 chr = ' ';

    obj = _UG_SearchObject( wnd, OBJ_TYPE_LED7SEG, id );
    if ( obj != NULL )
    {
        l7s = (UG_LED7SEG*)(obj->data);
        if ( index < l7s->quantity)
        {
            chr = l7s->show[index].show;
        }
    }
    return chr;
}

UG_S8 UG_Led7segGetDot( UG_WINDOW* wnd, UG_U8 id, UG_U8 index )
{
    UG_OBJECT* obj=NULL;
    UG_LED7SEG* l7s=NULL;
    UG_S8 dot = UG_RESULT_FAIL;

    obj = _UG_SearchObject( wnd, OBJ_TYPE_LED7SEG, id );
    if ( obj != NULL )
    {
        l7s = (UG_LED7SEG*)(obj->data);
        if ( index < l7s->quantity)
        {
            dot = l7s->show[index].dot;
        }
    }
    return dot;
}

UG_U8 UG_Led7segGetStyle( UG_WINDOW* wnd, UG_U8 id )
{
    UG_OBJECT* obj=NULL;
    UG_LED7SEG* l7s=NULL;
    UG_U8 style = 0;

    obj = _UG_SearchObject( wnd, OBJ_TYPE_LED7SEG, id );
    if ( obj != NULL )
    {
        l7s = (UG_LED7SEG*)(obj->data);
        style = l7s->style;
    }
    return style;
}

UG_S8 UG_Led7segGetHSpace( UG_WINDOW* wnd, UG_U8 id )
{
   UG_OBJECT* obj=NULL;
   UG_LED7SEG* l7s=NULL;
   UG_S8 hs = 0;

   obj = _UG_SearchObject( wnd, OBJ_TYPE_LED7SEG, id );
   if ( obj != NULL )
   {
        l7s = (UG_LED7SEG*)(obj->data);
        hs = l7s->h_space;
   }
   return hs;
}

UG_S8 UG_Led7segGetVSpace( UG_WINDOW* wnd, UG_U8 id )
{
   UG_OBJECT* obj=NULL;
   UG_LED7SEG* l7s=NULL;
   UG_S8 vs = 0;

   obj = _UG_SearchObject( wnd, OBJ_TYPE_LED7SEG, id );
   if ( obj != NULL )
   {
        l7s = (UG_LED7SEG*)(obj->data);
        vs = l7s->v_space;
   }
   return vs;
}

static UG_U16 _UG_Led7segGetSegCode(UG_U8 show)
{
    UG_U16 res;
    if(show <= 0x09)// 数字0-9
    {
        res = LED7SEG_SEGCODE_NUM[show];
    }
    else if(show == 0x20)// 空格
    {
        res = 0x0000;
    }
    else if((show >= 0x30) && (show <= 0x39))// ascii 0-9
    {
        res = LED7SEG_SEGCODE_NUM[show-0x30];
    }
    else if((show >= 0x41) && (show <= 0x5A))// ascii A-Z
    {
        res = LED7SEG_SEGCODE_UPPER[show-0x41];
    }
    else if((show >= 0x61) && (show <= 0x7A))// ascii a-z
    {
        res = LED7SEG_SEGCODE_LOWER[show-0x61];
    }
    else
    {
        res = 0xFFFF;
    }
    return res;
}

static void _UG_Led7segUpdate(UG_WINDOW* wnd, UG_OBJECT* obj)
{
    UG_LED7SEG* l7s;
    UG_AREA a;
    UG_U8 i, seg, point;
    UG_U16 segcode;
    PolygonVertex vertex[6];
    UG_U8 hpd;// 高位已有显示
    UG_AREA erase;
   
    /* Get object-specific data */
    l7s = (UG_LED7SEG*)(obj->data);

    /* -------------------------------------------------- */
    /* Object touch section                               */
    /* -------------------------------------------------- */
    
    /* Led7seg doesn't support touch */
    
    /* -------------------------------------------------- */
    /* 对象更新                                           */
    /* -------------------------------------------------- */
    if ( obj->state & OBJ_STATE_UPDATE )
    {
        if ( obj->state & OBJ_STATE_VISIBLE )
        {
            /* 需要完全重绘 */
            if ( obj->state & OBJ_STATE_REDRAW )
            {
                UG_WindowGetArea(wnd,&a);// 获取窗口所在区域坐标
                obj->a_abs.xs = obj->a_rel.xs + a.xs;// 计算对象的绝对坐标
                obj->a_abs.ys = obj->a_rel.ys + a.ys;
                obj->a_abs.xe = obj->a_rel.xe + a.xs;
                obj->a_abs.ye = obj->a_rel.ye + a.ys;
                if ( obj->a_abs.ye > wnd->ye ) return;
                if ( obj->a_abs.xe > wnd->xe ) return;
                #ifdef USE_PRERENDER_EVENT
                _UG_SendObjectPrerenderEvent(wnd, obj);
                #endif
                
                erase.xs = obj->a_abs.xs;
                erase.ys = obj->a_abs.ys;
                erase.xe = obj->a_abs.xs + l7s->width_std + l7s->h_space;
                erase.ye = obj->a_abs.ye;
                hpd = 0;// 高位没有显示
                for(i=0;i<l7s->quantity;i++)
                {
                    UG_FillFrame(erase.xs, erase.ys, erase.xe, erase.ye, l7s->bc);// 清除显示
                    // 零消隐
                    if((hpd == 0) && (l7s->show[i].zb == L7S_ZERO_BLANKING) && ((l7s->show[i].show == 0x00) || (l7s->show[i].show == 0x30)))
                    {
                        // 计算下次擦除的范围
                        erase.xs = erase.xe;
                        erase.xe = erase.xe + l7s->width_std;
                        continue;
                    }
                    hpd = 1;// 高位有显示
                    
                    // 绘制各段(除了DP段)
                    segcode = _UG_Led7segGetSegCode(l7s->show[i].show);
                    for(seg=0;seg<16;seg++)// 16段
                    {
                        if(segcode & 0x0001)
                        {
                            for(point=0;point<6;point++)// 每段6个顶点
                            {
                                vertex[point].x = obj->a_abs.xs + l7s->segment[seg][point].x + l7s->h_space + (i * l7s->width_std);
                                vertex[point].y = obj->a_abs.ys + l7s->segment[seg][point].y + l7s->v_space ;
                            }
                            UG_FillPolygon(6, vertex, l7s->fc);
                        }
                        segcode >>= 1;
                    }
                    
                    // 绘制DP段
                    if ( l7s->show[i].dot == L7S_DOT)
                    {
                        for(point=0;point<6;point++)// 每段6个顶点
                        {
                            vertex[point].x = obj->a_abs.xs + l7s->segment[16][point].x + l7s->h_space + (i * l7s->width_std);
                            vertex[point].y = obj->a_abs.ys + l7s->segment[16][point].y + l7s->v_space ;
                        }
                        UG_FillPolygon(6, vertex, l7s->fc);
                    }
                    // 计算下次擦除的范围
                    erase.xs = erase.xe;
                    erase.xe = erase.xe + l7s->width_std;
                }

                /* Draw button text */
                obj->state &= ~OBJ_STATE_REDRAW;
                #ifdef USE_POSTRENDER_EVENT
                _UG_SendObjectPostrenderEvent(wnd, obj);
                #endif
            }
        }
        else
        {
            UG_FillFrame(obj->a_abs.xs, obj->a_abs.ys, obj->a_abs.xe, obj->a_abs.ye, wnd->bc);
        }
        obj->state &= ~OBJ_STATE_UPDATE;
    }
}

