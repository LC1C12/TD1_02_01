#include <Novice.h>
#include <stdio.h>
#include "Player.h"
#include "Boss.h"
#include "PlayerHp.h"
#include "Energy.h"
#include "Barrier.h"
#include "PlayerBullet.h"

const char kWindowTitle[] = "1247_PPPPPPPP";

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int)
{
	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1920, 1080);

	//Novice::SetWindowMode(kFullscreen);

	// キー入力結果を受け取る箱
	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

	// プレイヤーの作成
	Player player;

	// プレイヤーHPの作成
	PlayerHp playerHp;

	// ボスの作成
	Boss boss;

	// エネルギーの作成
	Energy energy;

	// バリアの作成
	Barrier barrier;

	// プレイヤー弾の作成
	Bullet bullet;

	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0)
	{
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///

		// プレイヤーの更新
		player.Update(keys, preKeys);

		// バリアの更新
		barrier.Update(player.GetCenterPosition());

		// エネルギーの更新
		energy.Update();

		// 左クリック長押しで連続攻撃
		if (Novice::IsPressMouse(0) && energy.CanUse(bullet.GetEnergyCost()))
		{
			if (bullet.Fire(barrier.GetPosition(), barrier.GetDirection()))
			{
				energy.Consume(bullet.GetEnergyCost());
			}
		}

		bullet.Update();

		// プレイヤー弾の更新
		bullet.Update();

		// Jキーを押した瞬間にボスへ10ダメージ(テスト用)
		if (keys[DIK_J] && !preKeys[DIK_J])
		{
			boss.TakeDamage(10);
		}

		// プレイヤーHPの更新
		playerHp.Update(keys, preKeys);

		// ボスの更新
		// プレイヤーの座標をボスに渡す
		boss.Update(player.GetX(), player.GetY());

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		// 背景の描画
		Novice::DrawBox(0, 0, 1920, 1080, 0.0f, BLACK, kFillModeSolid);

		// エネルギーゲージの描画
		energy.Draw();

		// プレイヤーの描画
		player.Draw();

		// バリアの描画
		barrier.Draw();

		bullet.Draw();

		// ボスの描画
		boss.Draw();

		playerHp.Draw();

		///
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0)
		{
			break;
		}
	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}
