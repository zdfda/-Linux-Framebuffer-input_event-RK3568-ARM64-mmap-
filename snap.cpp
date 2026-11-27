#include <iostream>
#include <fcntl.h>
using namespace std;
#include <sys/mman.h>
#include <unistd.h>
#include "snap.h"
#include "env.h"
snap::snap(int size,int x,int y,int snap_forward)
{
    _size=size;_x=x;_y=y;_forward=snap_forward;
}
void snap::change_x(int x)
{
    _x=x;
}
void snap::change_y(int y)
{
    _y=y;
}
void snap::change_size(int size)
{
    _size=size;
}
void snap::change_forward(int a)
{
    _forward=a;
}
int snap::get_x()
{
    return _x;
}
int snap::get_y()
{
    return _y;
}
int snap::get_size()
{
    return _size;
}
int snap::get_forward()
{
    return _forward;
}
void snap::up_path()
{
    //printf("forward=%d\n",_forward);
    if(l.size()<=_size)
    {
        if(_forward==1)
        {
            l.push_back(point(_x,_y-1));
            _y=_y-1;   
        }
        else if(_forward==2)
        {
            l.push_back(point(_x-1,_y));
            _x=_x-1;
        }
        else if(_forward==3)
        {
            l.push_back(point(_x,_y+1));
            _y=_y+1;
        }
        else if(_forward==4)
        {
            l.push_back(point(_x+1,_y));
            _x=_x+1;
        }
    }
    if(l.size()>_size)
    l.pop_front();
}
