#pragma once
#include<graphics.h>
#include<vector>
class role {
public:
	int x, y; // 角色位置
	bool live; // 角色是否存活
	role(int startX, int startY);
	~role();
};


class bullet {
public:
	int bx, by; // 子弹位置
	int speed; // 子弹速度
	int hurt; // 子弹伤害
	bool active; // 子弹是否激活
	bullet(int startX, int startY, int spd, int hurt);
	bullet(const bullet& d);
	~bullet();
	friend class playerRole;
};


class enemyRole : public role {
public:
	int width;
	int height;
	int hp;
	int type;
	int speed;
	enemyRole(int startX, int startY, int w, int h, int health, int t);
	enemyRole(const enemyRole& d);
	~enemyRole();
	void emenyHp();// 敌机血量初始化
	static void crateEnemy(std::vector<enemyRole>& enemys);
	static void moveEnemy(std::vector<enemyRole>& enemys);
	friend class playerRole;
};


class playerRole : public role {
public:
	int speed; // 玩家速度
	void opmove(std::vector<bullet>& bullets);
    playerRole(int startX, int startY, int spd);
	bool playerlive(const std::vector<enemyRole>& enemys);
};