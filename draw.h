#ifndef DRAW_H
#define DRAW_H
#pragma once
class draw{
public:
    draw(unsigned int color=0x000000ff);//argb
    void draw_point(int x,int y);
    void draw_rect(int pos_x,int pos_y,int w,int h,int width,unsigned int color);
    void change_color(unsigned int  color);
private:
    unsigned int  _color;
};

#endif