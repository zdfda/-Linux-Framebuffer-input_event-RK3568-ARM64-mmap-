#include <iostream>
#include <fcntl.h>
using namespace std;
#include <sys/mman.h>
#include <unistd.h>
#include "food.h"
food::food(int x,int y)
{
    food_x=x;food_y=y;
    is_eat=true;
    int t=random()%100;
    if(t<70)_kind=1;
    else if(t<90)_kind=2;
    else if(t<99)_kind=3;
    else if(t==99)_kind=4;
    if(_kind==1){color=0x00ff0000;}
    else if(_kind==2){color=0x00000000;}
    else if(_kind==3){color=0x0000f0ff;}
    else if(_kind==4){color=0x00ffffff;}
}
void food::up_pos()
{
    int t=random()%100;
    if(t<70)_kind=1;
    else if(t<90)_kind=2;
    else if(t<99)_kind=3;
    else if(t==99)_kind=4;
    if(_kind==1){color=0x00ff0000;}
    else if(_kind==2){color=0x00000000;}
    else if(_kind==3){color=0x00f00000;}
    else if(_kind==4){color=0x00ffffff;}
} 
void food::set_kind(int kind)
{
    _kind=kind;
    if(kind==1){color=0x00000000;}
    else if(kind==2){color=0x00f0f000;}
    else if(kind==3){color=0x00f0f0f0;}
    else if(kind==4){color=0x00f0f0ff;}
}
void food::set_foodx(int x)
{
    food_x=x;
}
void food::set_foody(int y)
{
    food_y=y;
}
int food::get_foodx()
{
    return food_x;
}
int food::get_foody()
{
    return food_y;
}
unsigned int food::get_color()
{
    return color;
}
int food::get_kind()
{
    return _kind;
}
bool food::get_is_eat()
{
    return is_eat;
}
void food::set_is_eat(bool a)
{
    is_eat=a;
}