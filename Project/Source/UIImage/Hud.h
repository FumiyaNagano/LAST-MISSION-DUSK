#pragma once

// 画面に常に表示するUI (HP,武器と弾数、リロードの進み具合)

void LoadHud();		// フォントを作る(DxLib_Init後に1回)
void DrawHud();
void FinHud();		// フォントを解放する