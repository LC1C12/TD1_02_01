#include <Novice.h>
#include <stdio.h>
#include "Player.h"
#include "Boss.h"
#include "PlayerHp.h"
#include "Energy.h"
#include "Barrier.h"
#include "PlayerBullet.h"
#include "GameTitle.h"
#include "GameClear.h"
#include "GameOver.h"

const char kWindowTitle[] = "1247_残力の反攻プロトコル";

enum GameScene
{
	SCENE_TITLE,
	SCENE_GAME_PLAY,
	SCENE_GAME_CLEAR,
	SCENE_GAME_OVER
};

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int)
{
	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1920, 1080);

	//Novice::SetWindowMode(kFullscreen);

	// キー入力結果を受け取る箱
	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

	// 現在のシーン
	int currentScene = SCENE_TITLE;

	// ゲーム終了フラグ
	bool isGameEnd = false;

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

	// ゲームタイトルの作成
	GameTitle gameTitle;

	// ゲームクリアの作成
	GameClear gameClear;

	// ゲームオーバーの作成
	GameOver gameOver;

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

		switch (currentScene) 
		{
		case SCENE_TITLE:
			// 更新処理
			 // SPACEキーで点滅開始
			if (keys[DIK_SPACE] && !preKeys[DIK_SPACE])
			{
				gameTitle.StartBlink();
			}

			// ゲームタイトルの更新
			gameTitle.Update();

			// 点滅終了後にゲーム開始
			if (gameTitle.IsFinished())
			{
				currentScene = SCENE_GAME_PLAY;
			}
			// タイトルシーンはここまで
			break;
		case SCENE_GAME_PLAY:
			// 更新処理
				// プレイヤーの更新
			player.Update(keys, preKeys);

			// バリアの更新
			barrier.Update(player.GetCenterPosition());

			// エネルギーの更新
			energy.Update();

			// 右クリックで攻撃の種類を切り替える
			if (Novice::IsTriggerMouse(1))
			{
				bullet.ChangeType();
			}

			// 左クリック長押しで連続攻撃
			if (Novice::IsPressMouse(0) && energy.CanUse(bullet.GetEnergyCost()))
			{
				if (bullet.Fire(barrier.GetPosition(), barrier.GetDirection()))
				{
					energy.Consume(bullet.GetEnergyCost());
				}
			}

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

			// ゲーム終了判定
			if (playerHp.IsDead())
			{
				gameOver.Reset();
				currentScene = SCENE_GAME_OVER;
			}
			else if (boss.IsDead())
			{
				gameClear.Reset();
				currentScene = SCENE_GAME_CLEAR;
			}

			break;
		case SCENE_GAME_CLEAR:
			// 更新処理
			// ゲームクリア画面の更新
			gameClear.Update(keys, preKeys);

			// SPACEキーで選択肢を決定
			if (keys[DIK_SPACE] && !preKeys[DIK_SPACE])
			{
				switch (gameClear.GetSelectIndex())
				{
				case 0:
					// タイトルに戻る
					gameTitle.Reset();
					gameClear.Reset();

					// ゲームデータの初期化（今後追加）

					currentScene = SCENE_TITLE;
					break;

				case 1:
					// もう一度プレイ
					gameClear.Reset();

					// ゲームデータの初期化（今後追加）

					currentScene = SCENE_GAME_PLAY;
					break;

				case 2:
					// ゲームを終了
					isGameEnd = true;
					break;
				}
			}


			break;
		case SCENE_GAME_OVER:
			// 更新処理
			// ゲームオーバー画面の更新
			gameOver.Update(keys, preKeys);

			// SPACEキーで選択肢を決定
			if (keys[DIK_SPACE] && !preKeys[DIK_SPACE])
			{
				switch (gameOver.GetSelectIndex())
				{
				case 0:
					// もう一度プレイ
					gameOver.Reset();

					// ゲームデータの初期化（今後追加）

					currentScene = SCENE_GAME_PLAY;
					break;

				case 1:
					// タイトルに戻る
					gameTitle.Reset();
					gameOver.Reset();

					// ゲームデータの初期化（今後追加）

					currentScene = SCENE_TITLE;
					break;

				case 2:
					// ゲームを終了
					isGameEnd = true;
					break;
				}
			}

			break;
		}

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		switch (currentScene)
		{
		case SCENE_TITLE:
			// 描画処理
			// ゲームタイトルの描画
			gameTitle.Draw();

			// タイトルシーンはここまで
			break;
		case SCENE_GAME_PLAY:
			// 描画処理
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

			// プレイヤーHPの描画
			playerHp.Draw();

			break;
		case SCENE_GAME_CLEAR:
			// 描画処理
			// ゲームクリア画面の描画
			gameClear.Draw();

			break;
		case SCENE_GAME_OVER:
			// 描画処理
			// ゲームオーバー画面の描画
			gameOver.Draw();

			break;
		}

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
