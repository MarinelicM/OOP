#include <iostream>
using namespace std;

struct Vec2{
    int x,y;
    Vec2& operator+=(const Vec2& other){
        x+=other.x;
        y+=other.y;
        return *this;
    }
    Vec2& operator-=(const Vec2& other){
        x-=other.x;
        y-=other.y;
        return *this;
    }
    
};
Vec2 operator+(Vec2 a,const Vec2& b){
    return (a+=b);
}
Vec2 operator-(Vec2 a,const Vec2& b){
    return (a-=b);
}
Vec2 operator*(const Vec2& v, int broj){
        return Vec2{v.x*broj,v.y*broj};
    }
Vec2 operator*(int broj,const Vec2& v){
        return Vec2{broj*v.x,broj*v.y};
    }
bool operator==(const Vec2& a, const Vec2& b){
    if(a.x==b.x && a.y==b.y){
        return true;
    }
    return false;
}
bool operator!=(const Vec2& a, const Vec2& b){
    if(a.x!=b.x || a.y!=b.y){
        return true;
    }
    return false;
}
ostream& operator<<(ostream& os, const Vec2& v) {
    os<<"("<<v.x<<","<<v.y<<")";
    return os;
}
int main()
{
    Vec2 player{2, 3};
    Vec2 right{1, 0};
    Vec2 down{0, 1};

    player += right;
    cout << player << '\n';
    player += 2 * down;
    cout << player << '\n';
    Vec2 target = player + right * 3 - down;
    cout << target << '\n';

    Vec2 enemy{6, 4};
    cout << (target == enemy) << ' ' << (player != enemy) << '\n';
    cout << player << " -> " << target << '\n';
    return 0;
}

/*
Ocekivani ispis:

    (3, 3)
    (3, 5)
    (6, 4)
    1 1
    (3, 5) -> (6, 4)
*/
