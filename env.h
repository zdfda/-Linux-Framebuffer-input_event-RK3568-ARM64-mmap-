#ifndef ENV_H
#define ENV_H
#pragma once
#include "draw.h"
#include "snap.h"
#include "food.h"
class env{
public:
    env();
    int env_updata();
    int get_envw();
    int get_envh();
    int snap_dead();
    int food_upPos();
    int food_function();
    int get_score();
private:
    int env_w,env_h;
    int *p_fb;
    draw blue;
    snap snap1;
    food food1[10];
    bool is_protect;
    bool is_speed;
};
#endif
