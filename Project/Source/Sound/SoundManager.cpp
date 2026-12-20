#include "DxLib.h"
#include "SoundManager.h"

// SE1‚Â•ª‚Ìİ’è
struct SEData
{
	const char* path;	// ƒtƒ@ƒCƒ‹–¼(‘fŞ‚ª–³‚¢‚à‚Ì‚Ínullptr)
	int volumePercent;	// ‰¹—Ê(0`100)
	int bufferNum;		// “¯‚É–Â‚ç‚¹‚é”
};

static const SEData g_SEData[SE_NUM] =
{
	{ "Data/Sound/SE/PlayerGunFire.mp3",		 60, 5 },	// SE_PLAYER_SHOT
	{ "Data/Sound/SE/PlayerGunFire.mp3",		 25, 8 },	// SE_ENEMY_SHOT (‘fŞ‚ª–³‚¢‚½‚ß‰¹—Ê‚ğ‰º‚°‚ÄPLAYER_SHOT—¬—p)
	{ nullptr,									100, 1 },	// SE_PLAYER_DEAD (‘fŞ–³‚µ)
	{ "Data/Sound/SE/PistolReload.mp3",			 70, 1 },	// SE_RELOAD_PISTOL
	{ "Data/Sound/SE/Kar98kReload.mp3",			 70, 1 },	// SE_RELOAD_KAR98K
	{ "Data/Sound/SE/M1GarandReload.mp3",		 70, 1 },	// SE_RELOAD_M1_GARAND
	{ "Data/Sound/SE/MP5Reload.mp3",			 70, 1 },	// SE_RELOAD_MP5
	{ "Data/Sound/SE/M4A1Reload.mp3",			 70, 1 },	// SE_RELOAD_M4A1
	{ "Data/Sound/SE/XM250Reload.mp3",			 70, 1 },	// SE_RELOAD_XM250
};

static int g_SEHandle[SE_NUM];

void LoadSound()
{
	for (int i = 0; i < SE_NUM; i++)
	{
		g_SEHandle[i] = -1;
		if (g_SEData[i].path == nullptr) continue;

		g_SEHandle[i] = LoadSoundMem(g_SEData[i].path, g_SEData[i].bufferNum);
		if (g_SEHandle[i] != -1)
		{
			ChangeVolumeSoundMem(255 * g_SEData[i].volumePercent / 100, g_SEHandle[i]);
		}
	}
}

void PlaySE(SEType type)
{
	if (g_SEHandle[type] == -1) return; // ‘fŞ‚ª–³‚¢E“Ç‚İ‚İ‚É¸”s‚µ‚½SE‚Í–Â‚ç‚³‚È‚¢
	PlaySoundMem(g_SEHandle[type], DX_PLAYTYPE_BACK);
}

void FinSound()
{
	for (int i = 0; i < SE_NUM; i++)
	{
		if (g_SEHandle[i] != -1)
		{
			DeleteSoundMem(g_SEHandle[i]);
			g_SEHandle[i] = -1;
		}
	}
}