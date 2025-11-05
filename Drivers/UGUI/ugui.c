/* -------------------------------------------------------------------------------- */
/* -- uGUI - Generic GUI module (C)Achim D枚bler, 2015                            -- */
/* -------------------------------------------------------------------------------- */
// 碌GUI is a generic GUI module for embedded systems.
// This is a free software that is open for education, research and commercial
// developments under license policy of following terms.
//
//  Copyright (C) 2015, Achim D枚bler, all rights reserved.
//  URL: http://www.embeddedlightning.com/
//
// * The 碌GUI module is a free software and there is NO WARRANTY.
// * No restriction on use. You can use, modify and redistribute it for
//   personal, non-profit or commercial products UNDER YOUR RESPONSIBILITY.
// * Redistributions of source code must retain the above copyright notice.
//
/* -------------------------------------------------------------------------------- */
/* -- REVISION HISTORY                                                           -- */
/* -------------------------------------------------------------------------------- */
//  Oct 11, 2019  V0.31 Checkbox component with all funtions added.
//                      RGB565 color schema added.
//  Mar 18, 2015  V0.3  Driver support added.
//                      Window and object support added.
//                      Touch support added.
//                      Fixed some minor bugs.
//
//  Oct 20, 2014  V0.2  Function UG_DrawRoundFrame() added.
//                      Function UG_FillRoundFrame() added.
//                      Function UG_DrawArc() added.
//                      Fixed some minor bugs.
//
//  Oct 11, 2014  V0.1  First release.
/* -------------------------------------------------------------------------------- */
#include "ugui.h"
#include "widgets/window.h"

/* Static functions */
static void _UG_PutChar( UG_U16 chr, UG_S16 x, UG_S16 y, UG_COLOR fc, UG_COLOR bc, __UG_FONT_DATA UG_FONT* font);
static UG_U16 _UG_Is_Point_In(int vertexcount, PolygonVertex *vertexs, uint16_t testx, uint16_t testy);

 /* Pointer to the pGUI */
UG_GUI* pGUI;

UG_S16 UG_Init( UG_GUI* g, void (*p)(UG_S16,UG_S16,UG_COLOR), UG_S16 width, UG_S16 height )
{
   UG_U8 i;

   g->pset = (void(*)(UG_S16,UG_S16,UG_COLOR))p;
   g->x_dim = width;
   g->y_dim = height;
   g->console.x_start = 4;
   g->console.y_start = 4;
   g->console.x_end = g->x_dim - g->console.x_start-1;
   g->console.y_end = g->y_dim - g->console.x_start-1;
   g->console.x_pos = g->console.x_end;
   g->console.y_pos = g->console.y_end;
   g->char_h_space = 1;
   g->char_v_space = 1;
   g->font.p = NULL;
   g->font.char_height = 0;
   g->font.char_width = 0;
   g->font.start_char = 0;
   g->font.end_char = 0;
   g->font.widths = NULL;
   #ifdef USE_COLOR_RGB888
   g->desktop_color = 0x5E8BEf;
   #endif
   #ifdef USE_COLOR_RGB565
   g->desktop_color = 0x5C5D;
   #endif
   g->fore_color = C_WHITE;
   g->back_color = C_BLACK;
   g->next_window = NULL;
   g->active_window = NULL;
   g->last_window = NULL;

   /* Clear drivers */
   for(i=0;i<NUMBER_OF_DRIVERS;i++)
   {
      g->driver[i].driver = NULL;
      g->driver[i].state = 0;
   }

   pGUI = g;
   return 1;
}

UG_S16 UG_SelectGUI( UG_GUI* g )
{
   pGUI = g;
   return 1;
}

void UG_FontSelect( __UG_FONT_DATA UG_FONT* font )
{
   pGUI->font = *font;
}

void UG_FillScreen( UG_COLOR c )
{
   UG_FillFrame(0,0,pGUI->x_dim-1,pGUI->y_dim-1,c);
}

void UG_FillFrame( UG_S16 x1, UG_S16 y1, UG_S16 x2, UG_S16 y2, UG_COLOR c )
{
   UG_S16 n,m;

   if ( x2 < x1 )
   {
      n = x2;
      x2 = x1;
      x1 = n;
   }
   if ( y2 < y1 )
   {
      n = y2;
      y2 = y1;
      y1 = n;
   }

   /* Is hardware acceleration available? */
   if ( pGUI->driver[DRIVER_FILL_FRAME].state & DRIVER_ENABLED )
   {
      if( ((UG_RESULT(*)(UG_S16 x1, UG_S16 y1, UG_S16 x2, UG_S16 y2, UG_COLOR c))pGUI->driver[DRIVER_FILL_FRAME].driver)(x1,y1,x2,y2,c) == UG_RESULT_OK ) return;
   }

   for( m=y1; m<=y2; m++ )
   {
      for( n=x1; n<=x2; n++ )
      {
         pGUI->pset(n,m,c);
      }
   }
}

void UG_FillRoundFrame( UG_S16 x1, UG_S16 y1, UG_S16 x2, UG_S16 y2, UG_S16 r, UG_COLOR c )
{
   UG_S16  x,y,xd;

   if ( x2 < x1 )
   {
      x = x2;
      x2 = x1;
      x1 = x;
   }
   if ( y2 < y1 )
   {
      y = y2;
      y2 = y1;
      y1 = y;
   }

   if ( r<=0 ) return;

   xd = 3 - (r << 1);
   x = 0;
   y = r;

   UG_FillFrame(x1 + r, y1, x2 - r, y2, c);

   while ( x <= y )
   {
     if( y > 0 )
     {
        UG_DrawLine(x2 + x - r, y1 - y + r, x2+ x - r, y + y2 - r, c);
        UG_DrawLine(x1 - x + r, y1 - y + r, x1- x + r, y + y2 - r, c);
     }
     if( x > 0 )
     {
        UG_DrawLine(x1 - y + r, y1 - x + r, x1 - y + r, x + y2 - r, c);
        UG_DrawLine(x2 + y - r, y1 - x + r, x2 + y - r, x + y2 - r, c);
     }
     if ( xd < 0 )
     {
        xd += (x << 2) + 6;
     }
     else
     {
        xd += ((x - y) << 2) + 10;
        y--;
     }
     x++;
   }
}

void UG_DrawMesh( UG_S16 x1, UG_S16 y1, UG_S16 x2, UG_S16 y2, UG_COLOR c )
{
   UG_S16 n,m;

   if ( x2 < x1 )
   {
      n = x2;
      x2 = x1;
      x1 = n;
   }
   if ( y2 < y1 )
   {
      n = y2;
      y2 = y1;
      y1 = n;
   }

   for( m=y1; m<=y2; m+=2 )
   {
      for( n=x1; n<=x2; n+=2 )
      {
         pGUI->pset(n,m,c);
      }
   }
}

void UG_DrawFrame( UG_S16 x1, UG_S16 y1, UG_S16 x2, UG_S16 y2, UG_COLOR c )
{
   UG_DrawLine(x1,y1,x2,y1,c);
   UG_DrawLine(x1,y2,x2,y2,c);
   UG_DrawLine(x1,y1,x1,y2,c);
   UG_DrawLine(x2,y1,x2,y2,c);
}

void UG_DrawRoundFrame( UG_S16 x1, UG_S16 y1, UG_S16 x2, UG_S16 y2, UG_S16 r, UG_COLOR c )
{
   UG_S16 n;
   if ( x2 < x1 )
   {
      n = x2;
      x2 = x1;
      x1 = n;
   }
   if ( y2 < y1 )
   {
      n = y2;
      y2 = y1;
      y1 = n;
   }

   if ( r > x2 ) return;
   if ( r > y2 ) return;

   UG_DrawLine(x1+r, y1, x2-r, y1, c);
   UG_DrawLine(x1+r, y2, x2-r, y2, c);
   UG_DrawLine(x1, y1+r, x1, y2-r, c);
   UG_DrawLine(x2, y1+r, x2, y2-r, c);
   UG_DrawArc(x1+r, y1+r, r, 0x0C, c);
   UG_DrawArc(x2-r, y1+r, r, 0x03, c);
   UG_DrawArc(x1+r, y2-r, r, 0x30, c);
   UG_DrawArc(x2-r, y2-r, r, 0xC0, c);
}

void UG_DrawPixel( UG_S16 x0, UG_S16 y0, UG_COLOR c )
{
   pGUI->pset(x0,y0,c);
}

void UG_DrawCircle( UG_S16 x0, UG_S16 y0, UG_S16 r, UG_COLOR c )
{
   UG_S16 x,y,xd,yd,e;

   if ( x0<0 ) return;
   if ( y0<0 ) return;
   if ( r<=0 ) return;

   xd = 1 - (r << 1);
   yd = 0;
   e = 0;
   x = r;
   y = 0;

   while ( x >= y )
   {
      pGUI->pset(x0 - x, y0 + y, c);
      pGUI->pset(x0 - x, y0 - y, c);
      pGUI->pset(x0 + x, y0 + y, c);
      pGUI->pset(x0 + x, y0 - y, c);
      pGUI->pset(x0 - y, y0 + x, c);
      pGUI->pset(x0 - y, y0 - x, c);
      pGUI->pset(x0 + y, y0 + x, c);
      pGUI->pset(x0 + y, y0 - x, c);

      y++;
      e += yd;
      yd += 2;
      if ( ((e << 1) + xd) > 0 )
      {
         x--;
         e += xd;
         xd += 2;
      }
   }
}

void UG_FillCircle( UG_S16 x0, UG_S16 y0, UG_S16 r, UG_COLOR c )
{
   UG_S16  x,y,xd;

   if ( x0<0 ) return;
   if ( y0<0 ) return;
   if ( r<=0 ) return;

   xd = 3 - (r << 1);
   x = 0;
   y = r;

   while ( x <= y )
   {
     if( y > 0 )
     {
        UG_DrawLine(x0 - x, y0 - y,x0 - x, y0 + y, c);
        UG_DrawLine(x0 + x, y0 - y,x0 + x, y0 + y, c);
     }
     if( x > 0 )
     {
        UG_DrawLine(x0 - y, y0 - x,x0 - y, y0 + x, c);
        UG_DrawLine(x0 + y, y0 - x,x0 + y, y0 + x, c);
     }
     if ( xd < 0 )
     {
        xd += (x << 2) + 6;
     }
     else
     {
        xd += ((x - y) << 2) + 10;
        y--;
     }
     x++;
   }
   UG_DrawCircle(x0, y0, r,c);
}

void UG_FillPolygon(UG_U8 vertexcount, PolygonVertex *vertexs, UG_COLOR c )
{
    UG_U32 temp_max,temp_min;
    UG_U16 max_x, max_y, min_x, min_y;// 多边形顶点坐标的最大/最小值
    UG_U16 i,j;
    
    temp_max = 0;
    temp_min = 0;
    for (i = 0; i < vertexcount; i++) 
    {
        temp_max += vertexs[i].x;
        temp_min += vertexs[i].y;
    }
    max_x = min_x = temp_max / vertexcount; //计算平均X值
    max_y = min_y = temp_min / vertexcount; //计算平均Y值

    for (i = 0; i < vertexcount; i++)
    {
        if (vertexs[i].x >= max_x){max_x = vertexs[i].x;}//找X最大值
        if (vertexs[i].x < min_x){min_x = vertexs[i].x;}//找x最小值
        if (vertexs[i].y >= max_y){max_y = vertexs[i].y;}//找x最大值
        if (vertexs[i].y < min_y){min_y = vertexs[i].y;}//找x最小值
    }

    for (i = min_y+1; i < max_y; i++)
    {
        for (j = min_x+1; j < max_x; j++)
        {
            if ((_UG_Is_Point_In(vertexcount, vertexs, j, i) % 2) == 1)
            {
                pGUI->pset(j, i, c);
            }
        }
    }
}

void UG_DrawArc( UG_S16 x0, UG_S16 y0, UG_S16 r, UG_U8 s, UG_COLOR c )
{
   UG_S16 x,y,xd,yd,e;

   if ( x0<0 ) return;
   if ( y0<0 ) return;
   if ( r<=0 ) return;

   xd = 1 - (r << 1);
   yd = 0;
   e = 0;
   x = r;
   y = 0;

   while ( x >= y )
   {
      // Q1
      if ( s & 0x01 ) pGUI->pset(x0 + x, y0 - y, c);
      if ( s & 0x02 ) pGUI->pset(x0 + y, y0 - x, c);

      // Q2
      if ( s & 0x04 ) pGUI->pset(x0 - y, y0 - x, c);
      if ( s & 0x08 ) pGUI->pset(x0 - x, y0 - y, c);

      // Q3
      if ( s & 0x10 ) pGUI->pset(x0 - x, y0 + y, c);
      if ( s & 0x20 ) pGUI->pset(x0 - y, y0 + x, c);

      // Q4
      if ( s & 0x40 ) pGUI->pset(x0 + y, y0 + x, c);
      if ( s & 0x80 ) pGUI->pset(x0 + x, y0 + y, c);

      y++;
      e += yd;
      yd += 2;
      if ( ((e << 1) + xd) > 0 )
      {
         x--;
         e += xd;
         xd += 2;
      }
   }
}

void UG_DrawLine( UG_S16 x1, UG_S16 y1, UG_S16 x2, UG_S16 y2, UG_COLOR c )
{
   UG_S16 n, dx, dy, sgndx, sgndy, dxabs, dyabs, x, y, drawx, drawy;

   /* Is hardware acceleration available? */
   if ( pGUI->driver[DRIVER_DRAW_LINE].state & DRIVER_ENABLED )
   {
      if( ((UG_RESULT(*)(UG_S16 x1, UG_S16 y1, UG_S16 x2, UG_S16 y2, UG_COLOR c))pGUI->driver[DRIVER_DRAW_LINE].driver)(x1,y1,x2,y2,c) == UG_RESULT_OK ) return;
   }

   dx = x2 - x1;
   dy = y2 - y1;
   dxabs = (dx>0)?dx:-dx;
   dyabs = (dy>0)?dy:-dy;
   sgndx = (dx>0)?1:-1;
   sgndy = (dy>0)?1:-1;
   x = dyabs >> 1;
   y = dxabs >> 1;
   drawx = x1;
   drawy = y1;

   pGUI->pset(drawx, drawy,c);

   if( dxabs >= dyabs )
   {
      for( n=0; n<dxabs; n++ )
      {
         y += dyabs;
         if( y >= dxabs )
         {
            y -= dxabs;
            drawy += sgndy;
         }
         drawx += sgndx;
         pGUI->pset(drawx, drawy,c);
      }
   }
   else
   {
      for( n=0; n<dyabs; n++ )
      {
         x += dxabs;
         if( x >= dyabs )
         {
            x -= dyabs;
            drawx += sgndx;
         }
         drawy += sgndy;
         pGUI->pset(drawx, drawy,c);
      }
   }  
}

void UG_PutString( UG_S16 x, UG_S16 y, char* str )
{
   UG_S16 xp,yp;
   UG_U8 cw;
   UG_U16 chr;

   xp=x;
   yp=y;

   while ( *str != 0 )
   {
      chr = *str++;
      if ( chr == '\n' )
      {
         xp = pGUI->x_dim;
         continue;
      }
      if (chr > 0x7F)// 中文
      {
          chr = (chr << 8) | *str++;
      }
      if (chr < pGUI->font.start_char || chr > pGUI->font.end_char) continue;
      cw = pGUI->font.widths ? pGUI->font.widths[chr - pGUI->font.start_char] : pGUI->font.char_width;

      if ( xp + cw > pGUI->x_dim - 1 )
      {
         xp = x;
         yp += pGUI->font.char_height + pGUI->char_v_space;
      }

      _UG_PutChar(chr, xp, yp, pGUI->fore_color, pGUI->back_color,&pGUI->font);

      xp += cw + pGUI->char_h_space;
   }
}

void UG_PutChar( UG_U16 chr, UG_S16 x, UG_S16 y, UG_COLOR fc, UG_COLOR bc )
{
    _UG_PutChar(chr,x,y,fc,bc,&pGUI->font);
}

void UG_ConsolePutString( char* str )
{
   char chr;
   UG_U8 cw;

   while ( *str != 0 )
   {
      chr = *str;
      if ( chr == '\n' )
      {
         pGUI->console.x_pos = pGUI->x_dim;
         str++;
         continue;
      }
      
      cw = pGUI->font.widths ? pGUI->font.widths[chr - pGUI->font.start_char] : pGUI->font.char_width;
      pGUI->console.x_pos += cw+pGUI->char_h_space;

      if ( pGUI->console.x_pos+cw > pGUI->console.x_end )
      {
         pGUI->console.x_pos = pGUI->console.x_start;
         pGUI->console.y_pos += pGUI->font.char_height+pGUI->char_v_space;
      }
      if ( pGUI->console.y_pos+pGUI->font.char_height > pGUI->console.y_end )
      {
         pGUI->console.x_pos = pGUI->console.x_start;
         pGUI->console.y_pos = pGUI->console.y_start;
         UG_FillFrame(pGUI->console.x_start,pGUI->console.y_start,pGUI->console.x_end,pGUI->console.y_end,pGUI->console.back_color);
      }

      UG_PutChar(chr, pGUI->console.x_pos, pGUI->console.y_pos, pGUI->console.fore_color, pGUI->console.back_color);
      str++;
   }
}

void UG_ConsoleSetArea( UG_S16 xs, UG_S16 ys, UG_S16 xe, UG_S16 ye )
{
   pGUI->console.x_start = xs;
   pGUI->console.y_start = ys;
   pGUI->console.x_end = xe;
   pGUI->console.y_end = ye;
}

void UG_ConsoleSetForecolor( UG_COLOR c )
{
   pGUI->console.fore_color = c;
}

void UG_ConsoleSetBackcolor( UG_COLOR c )
{
   pGUI->console.back_color = c;
}

void UG_SetForecolor( UG_COLOR c )
{
   pGUI->fore_color = c;
}

void UG_SetBackcolor( UG_COLOR c )
{
   pGUI->back_color = c;
}

UG_S16 UG_GetXDim( void )
{
   return pGUI->x_dim;
}

UG_S16 UG_GetYDim( void )
{
   return pGUI->y_dim;
}

void UG_FontSetHSpace( UG_U16 s )
{
   pGUI->char_h_space = s;
}

void UG_FontSetVSpace( UG_U16 s )
{
   pGUI->char_v_space = s;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef USE_COLOR_RGB888
const UG_COLOR pal_window[] =
{
   /* Frame 0 */
   0x646464,
   0x646464,
   0x646464,
   0x646464,
   /* Frame 1 */
   0xFFFFFF,
   0xFFFFFF,
   0x696969,
   0x696969,
   /* Frame 2 */
   0xE3E3E3,
   0xE3E3E3,
   0xA0A0A0,
   0xA0A0A0,
};

const UG_COLOR pal_button_pressed[] =
{
   /* Frame 0 */
   0x646464,
   0x646464,
   0x646464,
   0x646464,
   /* Frame 1 */
   0xA0A0A0,
   0xA0A0A0,
   0xA0A0A0,
   0xA0A0A0,
   /* Frame 2 */
   0xF0F0F0,
   0xF0F0F0,
   0xF0F0F0,
   0xF0F0F0,
};

const UG_COLOR pal_button_released[] =
{
   /* Frame 0 */
   0x646464,
   0x646464,
   0x646464,
   0x646464,
   /* Frame 1 */
   0xFFFFFF,
   0xFFFFFF,
   0x696969,
   0x696969,
   /* Frame 2 */
   0xE3E3E3,
   0xE3E3E3,
   0xA0A0A0,
   0xA0A0A0,
};

const UG_COLOR pal_checkbox_pressed[] =
{
   /* Frame 0 */
   0x646464,
   0x646464,
   0x646464,
   0x646464,
   /* Frame 1 */
   0xA0A0A0,
   0xA0A0A0,
   0xA0A0A0,
   0xA0A0A0,
   /* Frame 2 */
   0xF0F0F0,
   0xF0F0F0,
   0xF0F0F0,
   0xF0F0F0,
};

const UG_COLOR pal_checkbox_released[] =
{
   /* Frame 0 */
   0x646464,
   0x646464,
   0x646464,
   0x646464,
   /* Frame 1 */
   0xFFFFFF,
   0xFFFFFF,
   0x696969,
   0x696969,
   /* Frame 2 */
   0xE3E3E3,
   0xE3E3E3,
   0xA0A0A0,
   0xA0A0A0,
};
#endif

#ifdef USE_COLOR_RGB565
const UG_COLOR pal_window[] =
{
   0x632C,
   0x632C,
   0x632C,
   0x632C,

   0xFFFF,
   0xFFFF,
   0x6B4D,
   0x6B4D,

   0xE71C,
   0xE71C,
   0x9D13,
   0x9D13,
};

const UG_COLOR pal_button_pressed[] =
{
    0x632C,
    0x632C,
    0x632C,
    0x632C,

    0x9D13,
    0x9D13,
    0x9D13,
    0x9D13,

    0xEF7D,
    0xEF7D,
    0xEF7D,
    0xEF7D,
};

const UG_COLOR pal_button_released[] =
{
    0x632C,
    0x632C,
    0x632C,
    0x632C,

    0xFFFF,
    0xFFFF,
    0x6B4D,
    0x6B4D,

    0xE71C,
    0xE71C,
    0x9D13,
    0x9D13,
};

const UG_COLOR pal_checkbox_pressed[] =
{
    0x632C,
    0x632C,
    0x632C,
    0x632C,

    0x9D13,
    0x9D13,
    0x9D13,
    0x9D13,

    0xEF7D,
    0xEF7D,
    0xEF7D,
    0xEF7D,
};

const UG_COLOR pal_checkbox_released[] =
{
    0x632C,
    0x632C,
    0x632C,
    0x632C,

    0xFFFF,
    0xFFFF,
    0x6B4D,
    0x6B4D,

    0xE71C,
    0xE71C,
    0x9D13,
    0x9D13,
};
#endif



/* -------------------------------------------------------------------------------- */
/* -- INTERNAL FUNCTIONS                                                         -- */
/* -------------------------------------------------------------------------------- */
static void _UG_PutChar( UG_U16 chr, UG_S16 x, UG_S16 y, UG_COLOR fc, UG_COLOR bc, __UG_FONT_DATA UG_FONT* font)
{
    UG_U16 i,j,k,xo,yo,c,bn,actual_char_width;
    UG_U8 b;
    UG_U16 bt;
    UG_U32 index,index_gb2312;
    UG_COLOR color;

    bt = chr;
    if (bt < font->start_char || bt > font->end_char) return;
    
    yo = y;
    bn = font->char_width;
    if ( !bn ) return;
    bn >>= 3;
    if ( font->char_width % 8 ) bn++;
    
    if ( bt > 0xA1A1 )// 中文
    {
        for( i=0;i<font->index.font_num;i++ )
        {
            if ( bt == font->index.p[2*i] )
            {
                index_gb2312 = font->index.p[2*i+1];
                break;
            }
        }
        if (i == font->index.font_num)return;//该文字小字库不存在
        actual_char_width = (font->widths ? font->widths[index_gb2312] : font->char_width);
    }
    else
    {
        actual_char_width = (font->widths ? font->widths[bt - font->start_char] : font->char_width);
    }

    /*Not accelerated output*/
    if (font->font_type == FONT_TYPE_1BPP)// 标准点阵字体显示
    {
        if ( bt > 0xA1A1 )index = index_gb2312 * font->char_height * bn;
        else index = (bt - font->start_char) * font->char_height * bn;

        for( j=0;j<font->char_height;j++ )
        {
            xo = x;
            c=actual_char_width;
            for( i=0;i<bn;i++ )
            {
                b = font->p[index++];
                for( k=0;(k<8) && c;k++ )
                {
                    if( b & 0x01 )
                    {
                        pGUI->pset(xo,yo,fc);
                    }
                    else
                    {
                        pGUI->pset(xo,yo,bc);
                    }
                    b >>= 1;
                    xo++;
                    c--;
                }
            }
            yo++;
        }
    }
    else if (font->font_type == FONT_TYPE_8BPP)// 抗锯齿字体显示
    {
        if ( bt > 0xA1A1 ) index = index_gb2312 * font->char_height * font->char_width;
        else index = (bt - font->start_char) * font->char_height * font->char_width;
        for( j=0;j<font->char_height;j++ )
        {
            xo = x;
            for( i=0;i<actual_char_width;i++ )
            {
                b = font->p[index++];
                color = ((((fc & 0x0000FF) * b + (bc & 0x0000FF) * (256 - b)) >> 8) & 0x0000FF) |//Blue component
                        ((((fc & 0x00FF00) * b + (bc & 0x00FF00) * (256 - b)) >> 8) & 0x00FF00) |//Green component
                        ((((fc & 0xFF0000) * b + (bc & 0xFF0000) * (256 - b)) >> 8) & 0xFF0000); //Red component
                pGUI->pset(xo,yo,color);
                xo++;
            }
            index += font->char_width - actual_char_width;
            yo++;
        }
    }
}

void _UG_PutText(UG_TEXT* txt)
{
    UG_U16 rc,wl;
    UG_S16 xp,yp;
    UG_S16 xs=txt->a.xs;
    UG_S16 ys=txt->a.ys;
    UG_S16 xe=txt->a.xe;
    UG_S16 ye=txt->a.ye;
    UG_U8  align=txt->align;
    UG_S16 char_height=txt->font->char_height;// 字高以中文为准
    UG_S16 char_h_space=txt->h_space;
    UG_S16 char_v_space=txt->v_space;

    UG_U16 chr;

    char* str = txt->str;
    char* c = str;

    if ( txt->font->p == NULL ) return;
    if ( txt->font_gb2312->p == NULL ) return;
    if ( str == NULL ) return;
    if ( (ye - ys) < txt->font->char_height ) return;
    
    // 计算文本行数
    rc=1;
    c=str;
    while ( *c != 0 )
    {
        if ( *c == '\n' ) rc++;
        c++;
    }
    
    // 计算文本绘制点 y 坐标
    yp = 0;
    if ( align & (ALIGN_V_CENTER | ALIGN_V_BOTTOM) )
    {
        yp = ye - ys + 1;
        yp -= char_height*rc;
        yp -= char_v_space*(rc-1);
        if ( yp < 0 ) return;
    }
    if ( align & ALIGN_V_CENTER ) yp >>= 1;
    yp += ys;

    while( 1 )
    {
        c=str;
        wl = 0;
        while( (*c != 0) && (*c != '\n') )
        {
            if ( *c < 0x7F )
            {
                if (*c < txt->font->start_char || *c > txt->font->end_char) {c++; continue;}
                wl += (txt->font->widths ? txt->font->widths[*c - txt->font->start_char] : txt->font->char_width) + char_h_space;
                c++;
            }
            else if (( *c > 0xA0) && (*c < 0xF8))
            {
                chr = ((UG_U16)*c++ << 8);
                chr |= *c;
                if (chr < txt->font_gb2312->start_char || chr > txt->font_gb2312->end_char) {c++; continue;}
                wl += (txt->font_gb2312->widths ? txt->font_gb2312->widths[*c - txt->font_gb2312->start_char] : txt->font_gb2312->char_width) + char_h_space;
                c++;
            }
        }
        wl -= char_h_space;

        xp = xe - xs + 1;
        xp -= wl;
        if ( xp < 0 ) return;

        if ( align & ALIGN_H_LEFT ) xp = 0;
        else if ( align & ALIGN_H_CENTER ) xp >>= 1;
        xp += xs;

        while( (*str != '\n') )
        {
            chr = (UG_U16)*str++;
            if ( chr == 0 ) return;
            if ( chr < 0x7F)// ASCII字符
            {
                _UG_PutChar(chr,xp,yp,txt->fc,txt->bc,txt->font);
                xp += (txt->font->widths ? txt->font->widths[chr - txt->font->start_char] : txt->font->char_width) + char_h_space;
            }
            else if (( chr > 0xA0) && (chr < 0xF8))// 0xA1A2到0xF7FE的是GB2312编码文字
            {
                chr = (chr << 8) | *str++;// 一个GB2312中文编码占用2个字节
                _UG_PutChar(chr,xp,yp,txt->fc,txt->bc,txt->font_gb2312);
                xp += (txt->font_gb2312->widths ? txt->font_gb2312->widths[chr - txt->font_gb2312->start_char] : txt->font_gb2312->char_width) + char_h_space;
            }            
        }
        str++;
        yp += char_height + char_v_space;
    }
}

UG_OBJECT* _UG_GetFreeObject( UG_WINDOW* wnd )
{
   UG_U8 i;
   UG_OBJECT* obj=(UG_OBJECT*)wnd->objlst;

   for(i=0;i<wnd->objcnt;i++)
   {
      obj = (UG_OBJECT*)(&wnd->objlst[i]);
      if ( (obj->state & OBJ_STATE_FREE) && (obj->state & OBJ_STATE_VALID) )
      {
         /* Free object found! */
         return obj;
      }
   }
   return NULL;
}

UG_OBJECT* _UG_SearchObject( UG_WINDOW* wnd, UG_U8 type, UG_U8 id )
{
   UG_U8 i;
   UG_OBJECT* obj=(UG_OBJECT*)wnd->objlst;

   for(i=0;i<wnd->objcnt;i++)
   {
      obj = (UG_OBJECT*)(&wnd->objlst[i]);
      if ( !(obj->state & OBJ_STATE_FREE) && (obj->state & OBJ_STATE_VALID) )
      {
         if ( (obj->type == type) && (obj->id == id) )
         {
            /* Requested object found! */
            return obj;
         }
      }
   }
   return NULL;
}

UG_RESULT _UG_DeleteObject( UG_WINDOW* wnd, UG_U8 type, UG_U8 id )
{
   UG_OBJECT* obj=NULL;

   obj = _UG_SearchObject( wnd, type, id );

   /* Object found? */
   if ( obj != NULL )
   {
      /* We dont't want to delete a visible or busy object! */
      if ( (obj->state & OBJ_STATE_VISIBLE) || (obj->state & OBJ_STATE_UPDATE) ) return UG_RESULT_FAIL;
      obj->state = OBJ_STATE_INIT;
      obj->data = NULL;
      obj->event = 0;
      obj->id = 0;
      obj->touch_state = 0;
      obj->type = 0;
      obj->update = NULL;
      return UG_RESULT_OK;
   }
   return UG_RESULT_FAIL;
}

void _UG_ProcessTouchData( UG_WINDOW* wnd )
{
   UG_S16 xp,yp;
   UG_U16 i,objcnt;
   UG_OBJECT* obj;
   UG_U8 objstate;
   UG_U8 objtouch;
   UG_U8 tchstate;

   xp = pGUI->touch.xp;
   yp = pGUI->touch.yp;
   tchstate = pGUI->touch.state;

   objcnt = wnd->objcnt;
   for(i=0; i<objcnt; i++)
   {
      obj = (UG_OBJECT*)&wnd->objlst[i];
      objstate = obj->state;
      objtouch = obj->touch_state;
      if ( !(objstate & OBJ_STATE_FREE) && (objstate & OBJ_STATE_VALID) && (objstate & OBJ_STATE_VISIBLE) && !(objstate & OBJ_STATE_REDRAW))
      {
         /* Process touch data */
         if ( (tchstate) && xp != -1 )
         {
            if ( !(objtouch & OBJ_TOUCH_STATE_IS_PRESSED) )
            {
               objtouch |= OBJ_TOUCH_STATE_PRESSED_OUTSIDE_OBJECT | OBJ_TOUCH_STATE_CHANGED;
               objtouch &= ~(OBJ_TOUCH_STATE_RELEASED_ON_OBJECT | OBJ_TOUCH_STATE_RELEASED_OUTSIDE_OBJECT | OBJ_TOUCH_STATE_CLICK_ON_OBJECT);
            }
            objtouch &= ~OBJ_TOUCH_STATE_IS_PRESSED_ON_OBJECT;
            if ( xp >= obj->a_abs.xs )
            {
               if ( xp <= obj->a_abs.xe )
               {
                  if ( yp >= obj->a_abs.ys )
                  {
                     if ( yp <= obj->a_abs.ye )
                     {
                        objtouch |= OBJ_TOUCH_STATE_IS_PRESSED_ON_OBJECT;
                        if ( !(objtouch & OBJ_TOUCH_STATE_IS_PRESSED) )
                        {
                           objtouch &= ~OBJ_TOUCH_STATE_PRESSED_OUTSIDE_OBJECT;
                           objtouch |= OBJ_TOUCH_STATE_PRESSED_ON_OBJECT;
                        }
                     }
                  }
               }
            }
            objtouch |= OBJ_TOUCH_STATE_IS_PRESSED;
         }
         else if ( objtouch & OBJ_TOUCH_STATE_IS_PRESSED )
         {
            if ( objtouch & OBJ_TOUCH_STATE_IS_PRESSED_ON_OBJECT )
            {
               if ( objtouch & OBJ_TOUCH_STATE_PRESSED_ON_OBJECT ) objtouch |= OBJ_TOUCH_STATE_CLICK_ON_OBJECT;
               objtouch |= OBJ_TOUCH_STATE_RELEASED_ON_OBJECT;
            }
            else
            {
               objtouch |= OBJ_TOUCH_STATE_RELEASED_OUTSIDE_OBJECT;
            }
            if ( objtouch & OBJ_TOUCH_STATE_IS_PRESSED )
            {
               objtouch |= OBJ_TOUCH_STATE_CHANGED;
            }
            objtouch &= ~(OBJ_TOUCH_STATE_PRESSED_OUTSIDE_OBJECT | OBJ_TOUCH_STATE_PRESSED_ON_OBJECT | OBJ_TOUCH_STATE_IS_PRESSED);
         }
      }
      obj->touch_state = objtouch;
   }
}

void _UG_UpdateObjects( UG_WINDOW* wnd )
{
   UG_U16 i,objcnt;
   UG_OBJECT* obj;
   UG_U8 objstate;
   UG_U8 objtouch;

   /* Check each object, if it needs to be updated? */
   objcnt = wnd->objcnt;
   for(i=0; i<objcnt; i++)
   {
      obj = (UG_OBJECT*)&wnd->objlst[i];
      objstate = obj->state;
      objtouch = obj->touch_state;
      if ( !(objstate & OBJ_STATE_FREE) && (objstate & OBJ_STATE_VALID) )
      {
         if ( objstate & OBJ_STATE_UPDATE )
         {
            obj->update(wnd,obj);
         }
         if ( (objstate & OBJ_STATE_VISIBLE) && (objstate & OBJ_STATE_TOUCH_ENABLE) )
         {
            if ( (objtouch & (OBJ_TOUCH_STATE_CHANGED | OBJ_TOUCH_STATE_IS_PRESSED)) )
            {
               obj->update(wnd,obj);
            }
         }
      }
   }
}

void _UG_HandleEvents( UG_WINDOW* wnd )
{
   UG_U16 i,objcnt;
   UG_OBJECT* obj;
   UG_U8 objstate;
   static UG_MESSAGE msg;
   msg.src = NULL;

   /* Handle window-related events */
   //ToDo


   /* Handle object-related events */
   msg.type = MSG_TYPE_OBJECT;
   objcnt = wnd->objcnt;
   for(i=0; i<objcnt; i++)
   {
      obj = (UG_OBJECT*)&wnd->objlst[i];
      objstate = obj->state;
      if ( !(objstate & OBJ_STATE_FREE) && (objstate & OBJ_STATE_VALID) )
      {
         if ( obj->event != OBJ_EVENT_NONE )
         {
            msg.src = &obj;
            msg.id = obj->type;
            msg.sub_id = obj->id;
            msg.event = obj->event;

            wnd->cb( &msg );

            obj->event = OBJ_EVENT_NONE;
         }
      }
   }
}

void _UG_DrawObjectFrame( UG_S16 xs, UG_S16 ys, UG_S16 xe, UG_S16 ye, UG_COLOR* p )
{
   // Frame 0
   UG_DrawLine(xs, ys  , xe-1, ys  , *p++);
   UG_DrawLine(xs, ys+1, xs  , ye-1, *p++);
   UG_DrawLine(xs, ye  , xe  , ye  , *p++);
   UG_DrawLine(xe, ys  , xe  , ye-1, *p++);
   // Frame 1
   UG_DrawLine(xs+1, ys+1, xe-2, ys+1, *p++);
   UG_DrawLine(xs+1, ys+2, xs+1, ye-2, *p++);
   UG_DrawLine(xs+1, ye-1, xe-1, ye-1, *p++);
   UG_DrawLine(xe-1, ys+1, xe-1, ye-2, *p++);
   // Frame 2
   UG_DrawLine(xs+2, ys+2, xe-3, ys+2, *p++);
   UG_DrawLine(xs+2, ys+3, xs+2, ye-3, *p++);
   UG_DrawLine(xs+2, ye-2, xe-2, ye-2, *p++);
   UG_DrawLine(xe-2, ys+2, xe-2, ye-3, *p);
}

static UG_U16 _UG_Is_Point_In(int vertexcount, PolygonVertex *vertexs, uint16_t testx, uint16_t testy)
{
    UG_U16 i, j, c = 0;

    for (i = 0, j = vertexcount - 1; i < vertexcount; j = i++)
    {
        if ( ((testy < vertexs[i].y) != ( testy < vertexs[j].y)) && (testx <= (vertexs[j].x - vertexs[i].x) * (testy - vertexs[i].y) / (vertexs[j].y - vertexs[i].y) + vertexs[i].x) )
            c = !c;
    }
    return c;
}

/* -------------------------------------------------------------------------------- */
/* -- DRIVER FUNCTIONS                                                           -- */
/* -------------------------------------------------------------------------------- */
void UG_DriverRegister( UG_U8 type, void* driver )
{
   if ( type >= NUMBER_OF_DRIVERS ) return;

   pGUI->driver[type].driver = driver;
   pGUI->driver[type].state = DRIVER_REGISTERED | DRIVER_ENABLED;
}

void UG_DriverEnable( UG_U8 type )
{
   if ( type >= NUMBER_OF_DRIVERS ) return;
   if ( pGUI->driver[type].state & DRIVER_REGISTERED )
   {
      pGUI->driver[type].state |= DRIVER_ENABLED;
   }
}

void UG_DriverDisable( UG_U8 type )
{
   if ( type >= NUMBER_OF_DRIVERS ) return;
   if ( pGUI->driver[type].state & DRIVER_REGISTERED )
   {
      pGUI->driver[type].state &= ~DRIVER_ENABLED;
   }
}

/* -------------------------------------------------------------------------------- */
/* -- MISCELLANEOUS FUNCTIONS                                                    -- */
/* -------------------------------------------------------------------------------- */
void UG_WaitForUpdate( void )
{
   pGUI->state |= UG_SATUS_WAIT_FOR_UPDATE;
   #ifdef USE_MULTITASKING    
   while ( (volatile UG_U8)pGUI->state & UG_SATUS_WAIT_FOR_UPDATE ){};
   #endif    
   #ifndef USE_MULTITASKING    
   while ( (UG_U8)pGUI->state & UG_SATUS_WAIT_FOR_UPDATE ){};
   #endif    
}

void UG_TouchUpdate( UG_S16 xp, UG_S16 yp, UG_U8 state )
{
   pGUI->touch.xp = xp;
   pGUI->touch.yp = yp;
   pGUI->touch.state = state;
}


