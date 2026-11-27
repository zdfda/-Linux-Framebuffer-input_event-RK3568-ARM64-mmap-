#include <iostream>
#include <fcntl.h>
using namespace std;
#include <sys/mman.h>
#include <unistd.h>
#include "fb.h"
#include "draw.h"
draw::draw(unsigned int color)
{
    _color=color;
}
void draw::draw_point(int x,int y)
{
    int (*p_fb)[fb::_w]=(int(*)[fb::_w])fb::p_fb;
    p_fb[y][x]=_color;
}
void draw::draw_rect(int pos_x,int pos_y,int w,int h,int width,unsigned int color)
{
    for(int i=0;i<width;i++)
    {
        change_color(0x000000ff);
        for(int j=pos_x;j<pos_x+w;j++)
        {
            draw_point(j,pos_y+i);
            draw_point(j,pos_y+h-i-1);
        }
        for(int j=pos_y;j<pos_y+h;j++)
        {
            draw_point(pos_x+i,j);
            draw_point(pos_x+w-i-1,j);
        }
    }
    for(int j=pos_y+width;j<pos_y+h-width;j++)
        for(int i=pos_x+width;i<pos_x+w-width;i++)
        {
            change_color(color);
            draw_point(i,j);
        }       
}
void draw::change_color(unsigned int  color)
{
    _color=color;
}
