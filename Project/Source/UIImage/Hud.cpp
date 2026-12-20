#include "DxLib.h"
#include "Hud.h"
#include "../GameSetting/GameSetting.h"
#include "../Player/Player.h"
#include "../Weapon/Weapon.h"
#include "../Weapon/WeaponDrop.h"
#include <stdio.h>
#include <string.h>

// 確認用表示(無敵時間、ドロップ数)。バランス調整の時だけ1にする
#define HUD_DEBUG_DISPLAY (0)

// フォント
#define HUD_FONT_NAME		("Yu Gothic UI")
#define HUD_FONT_SIZE_LARGE (36)
#define HUD_FONT_SIZE_SMALL (24)

// 配置
#define HUD_BOTTOM_MARGIN		(50)	// 画面下端からの余白
#define HUD_CENTER_GAP			(30)	// 画面中央からHPと武器表示までの間隔
#define HUD_HP_BAR_WIDTH		(360)
#define HUD_HP_BAR_HEIGHT		(28)
#define HUD_RELOAD_BAR_WIDTH	(100)
#define HUD_RELOAD_BAR_HEIGHT	(8)
#define HUD_AMMO_LINE_HEIGHT	(44)	// 弾数の行の高さ
#define HUD_NAME_LINE_HEIGHT	(30)	// 武器名の行の高さ

// 弾数とリロード進捗バーを右にずらす量
#define HUD_AMMO_OFFSET_X		(100)
#define HUD_RELOAD_BAR_OFFSET_X	(105)

// HPが少ないと見なす割合(バーが赤くなる)
#define HUD_HP_LOW_RATIO	(0.3f)
#define HUD_AMMO_LOW_RATIO	(0.25f)

static int g_HudFontLarge = -1;
static int g_HudFontSmall = -1;

// 文字を影付きで描画。alignRight = trueの時、xが文字の右端になる
static void DrawHudText(int x, int y, const char* text, unsigned int color, int font, bool alignRight)
{
	if (alignRight)
	{
		x -= GetDrawStringWidthToHandle(text, (int)strlen(text), font);
	}
	DrawStringToHandle(x + 2, y + 2, text, GetColor(0, 0, 0), font);
	DrawStringToHandle(x, y, text, color, font);
}

// 横長のバーを描画(ratio: 0.0～1.0)
static void DrawHudBar(int x, int y, int width, int height, float ratio, unsigned int color)
{
	if (ratio < 0.0f) ratio = 0.0f;
	if (ratio > 1.0f) ratio = 1.0f;

	DrawBox(x, y, x + width, y + height, GetColor(40, 40, 40), TRUE);
	DrawBox(x, y, x + (int)(width * ratio), y + height, color, TRUE);
	DrawBox(x, y, x + width, y + height, GetColor(255, 255, 255), FALSE);
}

static void DrawHudHp(const PlayerData* p)
{
	const unsigned int white = GetColor(255, 255, 255);
	const unsigned int red = GetColor(255, 80, 80);
	const unsigned int green = GetColor(80, 255, 80);

	int maxHp = PlayerGetMaxHp();
	int hp = (p->hp < 0) ? 0 : p->hp;
	float ratio = (float)hp / (float)maxHp;
	bool low = (ratio <= HUD_HP_LOW_RATIO);

	int x = (int)SCREEN_WIDTH / 2 - HUD_CENTER_GAP - HUD_HP_BAR_WIDTH;
	int barY = (int)SCREEN_HEIGHT - HUD_BOTTOM_MARGIN - HUD_HP_BAR_HEIGHT;
	int textY = barY - 4 - HUD_NAME_LINE_HEIGHT;

	char text[32];
	sprintf_s(text, "HP　%d / %d", hp, maxHp);

	DrawHudText(x, textY, text, low ? red : white, g_HudFontSmall, false);
	DrawHudBar(x, barY, HUD_HP_BAR_WIDTH, HUD_HP_BAR_HEIGHT, ratio, low ? red : green);
}

static void DrawHudWeapon(const PlayerData* p)
{
	const unsigned int white = GetColor(255, 255, 255);
	const unsigned int red = GetColor(255, 80, 80);
	const unsigned int yellow = GetColor(255, 220, 0);

	const WeaponState* g = &p->gun;
	const WeaponDef* def = GetWeaponDef(g->type);
	bool reloading = WeaponIsReloading(g);

	// 縦の並び(下から : 弾数、リロードバー、武器名)
	// リロードしていなくてもバーの場所は空けておき、位置が動かないようにする
	int left = (int)SCREEN_WIDTH / 2 + HUD_CENTER_GAP;
	int ammoY = (int)SCREEN_HEIGHT - HUD_BOTTOM_MARGIN - HUD_AMMO_LINE_HEIGHT;
	int barY = ammoY - 6 - HUD_RELOAD_BAR_HEIGHT;
	int nameY = barY - 4 - HUD_NAME_LINE_HEIGHT;

	// 弾数
	char ammo[32];
	if (g->reserve == WEAPON_AMMO_INFINITE)
	{
		sprintf_s(ammo, "%d / INF", g->magazine);
	}
	else
	{
		sprintf_s(ammo, "%d / %d", g->magazine, g->reserve);
	}

	// 色 : リロード中は黄、弾倉が残り少ない時か撃てない時は赤
	unsigned int ammoColor = white;
	if (reloading)
	{
		ammoColor = yellow;
	}
	else if (g->magazine <= def->magazineSize * HUD_AMMO_LOW_RATIO)
	{
		ammoColor = yellow;
	}
	DrawHudText(left + HUD_AMMO_OFFSET_X, ammoY, ammo, ammoColor, g_HudFontLarge, false);

	// リロードの進み具合
	if (reloading)
	{
		DrawHudBar(left + HUD_RELOAD_BAR_OFFSET_X, barY, HUD_RELOAD_BAR_WIDTH, HUD_RELOAD_BAR_HEIGHT, WeaponReloadProgress(g), yellow);
	}

	// 武器名
	DrawHudText(left, nameY, def->name, white, g_HudFontSmall, false);
}

void LoadHud()
{
	g_HudFontLarge = CreateFontToHandle(HUD_FONT_NAME, HUD_FONT_SIZE_LARGE, -1);
	g_HudFontSmall = CreateFontToHandle(HUD_FONT_NAME, HUD_FONT_SIZE_SMALL, -1);
}

void DrawHud()
{
	const PlayerData* p = GetPlayer();
	
	DrawHudHp(p);
	DrawHudWeapon(p);

#if HUD_DEBUG_DISPLAY
	{
		int dropCount = 0;
		for (int i = 0; i < WEAPON_DROP_MAX; i++)
		{
			if (GetWeaponDrop(i)->active) dropCount++;
		}
		DrawFormatString(0, 60, GetColor(255, 255, 255), "inv: %.2f drops: %d", p->invincibleTimer, dropCount);
	}
#endif
}

void FinHud()
{
	if (g_HudFontLarge != -1)
	{
		DeleteFontToHandle(g_HudFontLarge);
		g_HudFontLarge = -1;
	}
	if (g_HudFontSmall != -1)
	{
		DeleteFontToHandle(g_HudFontSmall);
		g_HudFontSmall = -1;
	}
}