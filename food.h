#ifndef FOOD_H
#define FOOD_H
class food{
public:
    food(int x=-1,int y=1);
    void set_kind(int kind);
    void set_foodx(int x);
    void set_foody(int y);
    int get_foodx();
    int get_foody();
    unsigned int get_color();
    int get_kind();
    void up_pos();
    void set_is_eat(bool a);
    bool get_is_eat();
private:
    int _kind;//1为食物,2为炸弹，3为加速，4为护盾
    int food_x,food_y;
    unsigned int color;
    bool is_eat;
};
#endif