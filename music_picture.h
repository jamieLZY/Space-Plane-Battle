#pragma once
#pragma comment(lib, "Msimg32.lib")
#pragma comment(lib,"winmm.lib")
#include<graphics.h>
#include<Windows.h>
#include<mmsystem.h>
#include <tchar.h>
//支持.png透明的函数
void putimage_new(int x, int y, const IMAGE* img);
//播放音乐
void PlayMusicLoop(LPCTSTR filePath, LPCTSTR alias);
//关闭音乐
void CloseMusic(LPCTSTR alias);
