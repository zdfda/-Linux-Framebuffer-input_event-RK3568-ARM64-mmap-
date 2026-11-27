#ifndef SNAP_H
#define SNAP_H
#include <iostream>
#include <list>
using namespace std;
class snap{
public:
    struct point{
        int x;
        int y;
        point(int x,int y)
        {
            this->x=x;this->y=y;
        }   
        int operator==(point a)
        {
            if(this->x==a.x&&this->y==a.y)
            return 1;
            else return 0;
        }
    };
    list<point> l; 
    snap(int size=3,int x=5,int y=5,int forward=0);
    void change_x(int x);
    void change_y(int y);
    void change_size(int size);
    void change_forward(int forward);
    int get_x();
    int get_y();
    int get_size();
    int get_forward();
    void up_path();
private:
    int _size;
    int _x,_y;
    int _forward;
};

#endif