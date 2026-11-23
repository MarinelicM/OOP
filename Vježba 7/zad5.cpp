// Vjezba 7, zadatak 5: kopirajte Vec2 iz zadatka 1 i napisite klasu InRange.

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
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

struct Enemy{
    string ime;
    Vec2 polozaj;
};

class InRange{
    private:
    Vec2 srediste;
    int domet;
    public:
    InRange(Vec2 s, int d):srediste(s), domet(d){}
    bool operator()(const Enemy& e)const{
        return ((e.polozaj.x-srediste.x)*(e.polozaj.x-srediste.x)+(e.polozaj.y-srediste.y)*(e.polozaj.y-srediste.y))<=(domet*domet);
    }
};

int main()
{
    std::vector<Enemy> enemies = {
        {"Goblin", {2, 2}}, {"Troll", {6, 1}}, {"Bat", {3, 5}},
        {"Ghost", {0, 0}}, {"Slime", {7, 7}}
    };
    Vec2 player{3, 3};

    InRange near(player, 2);                                           // konstruktor, 2 je domet
    std::cout << near(enemies[0]) << ' ' << near(enemies[1]) << '\n';  // operator()

    /* ovdje pozovite count_if s funkcijskim objektom */
    int br_neprijatelja=count_if(enemies.begin(),enemies.end(),near);
    cout<<"broj neprijatelja je: "<<br_neprijatelja<<endl;
    int range = 2;

    /* ovdje pozovite count_if s lambdom */
    int br_neprijatelja_lambda=count_if(enemies.begin(),enemies.end(),
        [player,range](const Enemy& e){
            int dx=e.polozaj.x-player.x;
            int dy=e.polozaj.y-player.y;
            return dx*dx+dy*dy<=range*range;
    });
    cout<<"Broj neprijatelja s lambdom je: "<<br_neprijatelja_lambda;
    return 0;
}

/*
Ocekivani ispis:

    1 0
    2
    2
*/
