#pragma comment(lib, "Msimg32.lib")
#pragma comment(lib,"winmm.lib")
#include<graphics.h>
#include<Windows.h>
#include<mmsystem.h>
#include <tchar.h>
// 新的 putimage 函数，支持透明度处理
void putimage_new(int x, int y, const IMAGE* img) {
	int w = img->getwidth();
	int h = img->getheight();
	AlphaBlend(GetImageHDC(NULL), x, y, w, h,
		GetImageHDC((IMAGE*)img), 0, 0, w, h, { AC_SRC_OVER,0,255,AC_SRC_ALPHA });
}

//播放音乐
void PlayMusicLoop(LPCTSTR filePath, LPCTSTR alias)
{
	TCHAR cmd[512];

	// 先关闭可能存在的同名设备
	_stprintf_s(cmd, _T("close %s"), alias);
	mciSendString(cmd, NULL, 0, NULL);

	// 打开音乐文件并指定别名
	_stprintf_s(cmd, _T("open \"%s\" alias %s"), filePath, alias);
	mciSendString(cmd, NULL, 0, NULL);

	// 循环播放
	_stprintf_s(cmd, _T("play %s repeat"), alias);
	mciSendString(cmd, NULL, 0, NULL);
}

//关闭音乐
void CloseMusic(LPCTSTR alias)
{
	TCHAR cmd[64];
	_stprintf_s(cmd, _T("close %s"), alias);  // close命令会自动停止并关闭
	mciSendString(cmd, NULL, 0, NULL);
}

