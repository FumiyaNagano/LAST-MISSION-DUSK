#include "DxLib.h"
#include "../../Player/Player.h"
#include "../../BackGround/BackGround.h"
#include "../../Scene/SceneManager.h"
#include "../../Bullet/BulletManager.h"
#include "../../Enemy/EnemyManager.h"
#include "../../Weapon/WeaponDrop.h"
// #include "../../Sound/SoundManager.h"
// #include "../../Collision/Collision.h"
// #include "../../Effect/Effect.h"
// #include "../../UIImage/UIImage.h"
// #include "../../UIImage/UIText.h"
#include "../../UIImage/Hud.h"
// #include "../../Score/Score.h"
#include "../../GameSetting/GameSetting.h"
#include "../../Map/MapChip.h"
#include "../../Map/Block.h"

// 全てのスクリプトの参考元 : STG課題

void InitPlayScene()
{
	InitBackGround();

	InitPlayer();

	InitEnemy();

	InitBullet();

	InitWeaponDrop();

	InitBlock();
}

void LoadPlayScene()
{
	LoadBackGround("Data/BackGround/The1stOriginalGameBG.png", BACK_GROUND_LAYER_3);

	LoadPlayer();

	LoadEnemy();

	LoadBullet();

	LoadWeaponDrop();

	LoadHud();

	LoadBlock();

	LoadMapChipData();
}

void StartPlayScene()
{
	StartPlayer();

	StartEnemy();

	StartWeaponDrop();

	CreateMap();
}

void StepPlayScene()
{
	StepBackGround();

	StepPlayer();

	StepBlock();
}

void UpdatePlayScene()
{
	UpdateBackGround();

	UpdatePlayer();

	UpdateEnemy();

	UpdateBullet();

	PlayerHitEnemyBullet();

	EnemyHitPlayerBullet();

	PlayerHitEnemy();

	UpdateWeaponDrop();
}

void DrawPlayScene()
{
	DrawBackGround();

	DrawBlock();

	DrawWeaponDrop();

	DrawPlayer();

	DrawEnemy();

	DrawBullet();

	DrawHud();

	DrawPlayerAim();
}

void FinPlayScene()
{
	FinBackGround();

	FinPlayer();

	FinEnemy();

	FinBullet();

	FinWeaponDrop();

	FinHud();

	FinBlock();
}