#include "plane_role.h"
#include <graphics.h>
#include<vector>
// role 类的实现
role::role(int startX, int startY): x(startX), y(startY)
{
	live = true;
}
role::~role() {}



// bullet 类的实现
bullet::bullet(int startX, int startY, int spd, int ht)
    : bx(startX), by(startY), speed(spd), hurt(ht) {
    active = false;
}
bullet::bullet(const bullet& d) : bx(d.bx), by(d.by), speed(d.speed), hurt(d.hurt), active(d.active) {}
bullet::~bullet() {}



// playerRole 类的实现
void playerRole::opmove(std::vector<bullet>& bullets)
{
    if (GetAsyncKeyState(VK_UP)) 
    {
		y -= speed;
		if (y < 0) y = 0;
    }
    if (GetAsyncKeyState(VK_DOWN)) 
	{
        y += speed;
		if (y > 800) y = 800; // 假设飞机高度为100
    }
    if (GetAsyncKeyState(VK_LEFT)) 
    {
        x -= speed;
		if (x < -30) x = -30;
    }
    if (GetAsyncKeyState(VK_RIGHT))
    {
        x += speed;
		if (x > 730) x = 730; // 假设飞机宽度为100
    }
    if (GetAsyncKeyState(VK_SPACE)) 
    {
        // 发射子弹
        for (auto& b : bullets) 
        {
            if (!b.active) 
            {
                b.bx = x + 45; // 假设飞机宽度为100，子弹从飞机中间发射
                b.by = y + 20 ; // 子弹从飞机头发射
                b.active = true;
                break; // 只发射一颗子弹
            }
        }
	}
	// 更新子弹位置
    for(auto& b : bullets)
    {
        if(b.active)
        {
            b.by -= b.speed;
            if(b.by < -20) // 假设子弹高度为20
            {
                b.active = false; // 超出屏幕范围，取消激活
            }
        }
	}
}
bool playerRole::playerlive(const std::vector<enemyRole>& enemys) {
    static int dx[8] = { 90,90,10,10,50,100,50, 0 };
    static int dy[8] = { 90,90,90,10, 0,50,90,50 };
    for (const auto& e : enemys) {
        int ew = 80, eh = 80;
        if (e.type == 2) {
            ew = 120;
            eh = 120;
        }
        for (int i = 0; i < 8; ++i) {
            if (x + dx[i] > e.x  && x + dx[i]<e.x + ew && y + dy[i]>e.y  && y + dy[i] < e.y + eh) {
                return false;
            }
        }
    }
    return true;
    
}
playerRole::playerRole(int startX, int startY,
    int spd): role(startX, startY),speed(spd){} // 初始化子弹



// enemyRole 类的实现
enemyRole::enemyRole(int startX, int startY, int w, int h, int health, int t)
    : role(startX, startY), width(w), height(h), hp(health), type(t) {
    live = false;
	speed = 5;
}
enemyRole::enemyRole(const enemyRole& d)
    : role(d.x, d.y), width(d.width), height(d.height), hp(d.hp), type(d.type) {
    live = d.live;
	speed = d.speed;
}
enemyRole::~enemyRole() {}
void enemyRole::emenyHp() {
	int g = rand() % 100;
    if (g < 60) {
		type = 0;
        hp = 60;
		width = 80;
		height = 80;
		speed = 5;
    }
    else if (g < 85) {
		type = 1;
		hp = 80;
		width = 80;
		height = 80;
		speed = 3;
    }
    else {
		type = 2;
		hp = 120;
		width = 120;
		height = 120;
		speed = 2;
    }
}
void enemyRole::crateEnemy(std::vector<enemyRole>& enemys) {
    for(auto& e : enemys) {
        if(!e.live) {
            e.emenyHp();
            e.x = rand() % (800 - e.width);
            e.y = -e.height;
            e.live = true;

            break;
        }
	}
}
void enemyRole::moveEnemy(std::vector<enemyRole>& enemys) {
    for (auto& e : enemys) {
        if (e.live) {
            e.y += e.speed;
            if (e.y > 900) { // 假设屏幕高度为800
                e.live = false; // 超出屏幕范围，标记为未激活
            }
        }
    }
}