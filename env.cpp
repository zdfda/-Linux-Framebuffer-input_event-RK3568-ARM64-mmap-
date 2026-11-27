#include <iostream>
#include <fcntl.h>
using namespace std;
#include <sys/mman.h>
#include <unistd.h>
#include "fb.h"
#include "draw.h"
#include "env.h"
#include "control_forward.h"
#include "time.h"
env::env()
{
    env_w=1024/16;
    env_h=600/12;
    is_speed=false;
    is_protect=false;
    srand(time(NULL));
    while(1)
        {
            if(env_w>1024||env_w<=0)
            {
                cout<<"input error"<<endl;
            }
            else break;
        }
        while(1)
        {
            if(env_h>600||env_h<=0)
            {
                cout<<"input error"<<endl;
            }
            else break;
        }
        p_fb=fb::p_fb;
}
int env::env_updata()
{
    while(touch::get_forward()==5)usleep(1000);
    static linux_time time_; 
    static long long t=time_.get_ms();
    int speed=200;
    if (is_speed==true){speed=100;} 
    else
    {
        speed=200;
    }
    if(time_.get_ms()-t<speed){return 0;}
    t=time_.get_ms();
    static long long t2=time_.get_ms();
    if(time_.get_ms()-t2>20000)
    {
        for(int i=0;i<10;i++)
        {
            food1[i].up_pos();
        }
        t2=time_.get_ms();is_speed=false;
    }
    int i,j;
    for(i=0;i*12<600;i++)
    {
        for(j=0;j*16<1024;j++)
        {
            blue.draw_rect(j*16,i*12,16,12,1,0x0000ff00);
        }
    }
    if(touch::get_forward()==4)
        snap1.change_forward(4);
    else if(touch::get_forward()==3)
        snap1.change_forward(3);
    else if(touch::get_forward()==2)
        snap1.change_forward(2);
    else if(touch::get_forward()==1)
        snap1.change_forward(1);  
    //snap1.change_forward(touch::get_forward());
    if(snap_dead()==-1)
    {
        return -1;
    }
    food_upPos();
    return 0;
}
int env::food_function()
{
    for(int i=0;i<10;i++)
    {
        if(food1[i].get_foodx()==snap1.get_x()&&food1[i].get_foody()==snap1.get_y()&&food1[i].get_is_eat()==false)
        {
            switch (food1[i].get_kind())
            {
            case 1:
                snap1.change_size(snap1.get_size()+1);
                food1[i].set_is_eat(true);
                break;
            case 2:
            if(is_protect==false)
                if(is_protect==true)
                {
                    is_protect=false;
                    food1[i].set_is_eat(true);
                    break;
                }
                else{return -1;}
                break;
            case 3:
                is_speed=true;
                food1[i].set_is_eat(true);
                break;
            case 4:
                is_protect=true;
                food1[i].set_is_eat(true);
                break;
            default:
                break;
            }
        }
    }
    return 0;
}
int env::snap_dead()
{
    if(food_function()==-1){return -1;}
    snap1.up_path();
    if(snap1.get_forward()==1)
    {
        if(snap1.l.back().y==-1)
        return -1;
    }
    else if(snap1.get_forward()==2)
    {
        if(snap1.l.back().x==-1)
        return -1;
    }
    else if(snap1.get_forward()==3)
    {
        if(snap1.l.back().y==env_h)
        return -1;
    }
    else if(snap1.get_forward()==4)
    {
        if(snap1.l.back().x==env_w)
        return -1;
    }
    for(auto it=snap1.l.begin();it!=snap1.l.end();it++)
    {
        if(it->x==snap1.l.back().x&&it->y==snap1.l.back().y)
        {
            auto t=it;
            if(++t!=snap1.l.end())
            {cout<<"notice body"<<endl;return -1;}
        }
        blue.draw_rect((it->x)*16,(it->y)*12,16,12,1,0x00ff0000);
    }
    if(is_protect==true)blue.draw_rect(snap1.l.back().x*16,(snap1.l.back().y)*12,16,12,1,0x000000ff);
    else {blue.draw_rect(snap1.l.back().x*16,(snap1.l.back().y)*12,16,12,1,0x000f0f0f);}
    return 0;
}
int env::food_upPos()
{  
    for(int i=0;i<10;)
    {
        if(food1[i].get_is_eat()==false){i++;continue;}
        food1[i].up_pos();
        auto it=snap1.l.begin();
        int x=random()%env_w;
        int y=random()%env_h;
        if(abs(x-snap1.l.back().x)<2&&abs(y-snap1.l.back().y)<2)
        {
            continue;
        }
        for(;it!=snap1.l.end();it++)
        {
            if(it->x==x&&it->y==y)
            {
                break;
            }
            int j=0;
            for(;j<i;j++)
            {
                if((food1[j].get_foodx()==x)&&(food1[j].get_foody()==y))
                break;
            }   
            if(j!=i){break;}
        }
        if(it!=snap1.l.end()){continue;}
        food1[i].set_foodx(x);food1[i].set_foody(y);
        food1[i].set_is_eat(false);
        i++;
    }
    for(int i=0;i<10;i++)
    {
        blue.draw_rect(food1[i].get_foodx()*16,food1[i].get_foody()*12,16,12,1,food1[i].get_color());
    }
    return 0;
}
int env::get_envh()
{
    return env_h;
}
int env::get_envw()
{
    return env_w;
}
int env::get_score()
{
    return snap1.get_size()*10;
}