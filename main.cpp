#include"music_picture.h"
#include"plane_role.h"
#include<conio.h>
#include<time.h>
#include<string>


//窗口宽与高
const int WIDTH = 800;
const int HEIGHT = 900;
// 子弹数量
const int BULLET_NUM = 15;
//敌机同时出现的最大数量
const int ENEMY_NUM = 30;

IMAGE player_plane;
IMAGE bullet_img;
IMAGE img;
IMAGE img_starry;
IMAGE img_end;
IMAGE img_rule;
IMAGE img_sky;
IMAGE img_enemey[3];



// 预加载资源
void load_resources() {
	loadimage(&player_plane, _T("assets\\player1.png"), 100, 100);
	loadimage(&bullet_img, _T("assets\\bullet.png"), 10, 20);
	loadimage(&img_starry, _T("assets\\starface.jpg"), WIDTH, HEIGHT);
	loadimage(&img_sky, _T("assets\\starrysky.jpg"), WIDTH, HEIGHT);
	loadimage(img_enemey, _T("assets\\regimental_plane1.png"), 80, 80);
	loadimage(img_enemey + 1, _T("assets\\soldier_plane1.png"), 80, 80);
	loadimage(img_enemey + 2, _T("assets\\army_plane1.png"), 120, 120);
	loadimage(&img_end, _T("assets\\ending.jpg"), WIDTH, HEIGHT);
	loadimage(&img_rule, _T("assets\\rule.jpg"), WIDTH, HEIGHT);
}

//打飞机
void playPlance(std::vector<bullet>& bullets, std::vector<enemyRole>& enemys,long long& score) {
	for (auto& e : enemys) {
		if (! e.live) {
			continue;
		}
		for (auto& b : bullets) {
			if (b.bx > e.x && b.bx<e.x + e.width && b.by>e.y && b.by < e.y + e.height) {
				b.active = false;
				e.hp -= b.hurt;
			}
		}
		if (e.hp <= 0) {
			e.live = false;
			score += ((long long)e.type + 1) * 50;
		}
	}
}

//游戏结束
void gameEnd(const long long& score) {
	putimage(0, 0, &img_end);
	settextstyle(170, 30, _T("Arial"));
	settextcolor(WHITE);
	setbkmode(TRANSPARENT);
	outtextxy(240, 380, _T("你的得分："));
	settextstyle(150, 20, _T("Arial"));
	std::wstring s = std::to_wstring(score);
	outtextxy(240, 530, s.c_str());
}

//游戏规则
void gameRule() {
	//PlayMusicLoop(_T("sounds/starry.mp3"), _T("bgm"));
	putimage(0, 0, &img_rule);
	ExMessage mg;
	while (true) {
		while (peekmessage(&mg, EX_MOUSE)) {};
		getmessage(&mg, EX_MOUSE);
		if (mg.message == WM_LBUTTONUP) {
			if (mg.x >= 220 && mg.x <= 580 && mg.y >= 700 && mg.y <= 800) {
				putimage(0, 0, &img_starry);
				break;
			}
		}
	}
}

// 游戏开始逻辑
void gamestart() {
	//初始化玩家，子弹，敌机
	playerRole player(350, 750, 20);
	std::vector<bullet> bullets(BULLET_NUM, bullet(-100, -100, 30, 1));
	std::vector<enemyRole> enemys(ENEMY_NUM, enemyRole(-100, -100, 80, 80, 3, 1));
	for (auto& e : enemys) e.emenyHp();// 敌机血量初始化
	//设置分数字体，大小与颜色
	setbkmode(TRANSPARENT);
	settextstyle(35, 20, _T("Arial"));
	settextcolor(RED);
	std::wstring s;

	long long score = 0;

	while (true) {
		// 敌机移动
        enemyRole::moveEnemy(enemys);
		//打飞机
		playPlance(bullets, enemys, score);
		// 敌机生成
		static DWORD t1, t2;
		if (t2 - t1 > 500) {
            enemyRole::crateEnemy(enemys);
			t1 = t2;
		}
		t2 = clock();
        player.opmove(bullets);

		int framestar = clock();

		BeginBatchDraw(); // 开始批量绘制
		// 清除屏幕
		putimage(0, 0, &img_sky);
		// 绘制子弹
		for (int i = 0; i < BULLET_NUM; ++i) {
			if (bullets[i].active) {
				putimage_new(bullets[i].bx, bullets[i].by, &bullet_img);
			}
		}
		// 绘制敌机
		for(auto& e : enemys) {
			if (e.live) {
				putimage_new(e.x, e.y, &img_enemey[e.type]);
			}
		}
		// 绘制玩家飞机
		putimage_new(player.x, player.y, &player_plane);
		//绘制分数
		s = _T("当前分数:") + std::to_wstring(score);
		outtextxy(0, 0, s.c_str());
		EndBatchDraw(); // 结束批量绘制
        // 控制帧率约为16FPS
		int frameTime = clock() - framestar;
		if (frameTime < 60)
		{
			Sleep(60 - frameTime); 
		}
		//检测玩家是否存活
		if (!player.playerlive(enemys)) {
			gameEnd(score);
			break;
		}
	}
}


int main() {
	load_resources();
	initgraph(WIDTH, HEIGHT, EX_SHOWCONSOLE);
	putimage(0, 0, &img_starry);
	PlayMusicLoop(_T("sounds/starry.mp3"), _T("bgm"));
	ExMessage msg;
	while (true) {
		while (peekmessage(&msg, EX_MOUSE)) {};
		getmessage(&msg, EX_MOUSE);
		if (msg.message == WM_LBUTTONUP) {
				//开始游戏
			if (msg.x >= 65 && msg.x <= 270 && msg.y >= 700 && msg.y <= 770) {
				PlayMusicLoop(_T("sounds/game.mp3"), _T("bgm"));
				gamestart();
				CloseMusic(_T("bgm"));
				mciSendString(_T("open sounds/end.wav alias bgm"), NULL, 0, NULL);
				mciSendString(_T("play bgm"), NULL, 0, NULL);
			}
			//退出游戏
			if (msg.x >= 530 && msg.x <= 740 && msg.y >= 700 && msg.y <= 770) {
				break;
			}
			//游戏规则
			if (msg.x >= 300 && msg.x <= 500 && msg.y >= 700 && msg.y <= 770) {
				gameRule();
			}
		}
	}
	closegraph();
	return 0;
}
