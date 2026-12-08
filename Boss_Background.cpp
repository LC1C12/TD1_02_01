#include <Novice.h>
#include <math.h>
#include <cmath>
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <assert.h>
#include "Boss_Background.h"



//int a2 = Novice::LoadTexture("./images/background/background2.png");
//int a3 = Novice::LoadTexture("./images/background/background3.png");

Boss_Background::Boss_Background() {
	a = Novice::LoadTexture("./images/background/background.png");
	current_item = 0;

	theta_ = 0.0f;
	scale_.x = 1.0f;
	scale_.y = 1.0f;
	center_ = { 0,0 };


	size_.x = 1920.0f;
	size_.y = 1080.0f;

	leftTop_.x = -size_.x / 2.0f;
	leftTop_.y = -size_.y / 2.0f;
	rightTop_.x = size_.x / 2.0f;
	rightTop_.y = -size_.y / 2.0f;
	leftBottom_.x = -size_.x / 2.0f;
	leftBottom_.y = size_.y / 2.0f;
	rightBottom_.x = size_.x / 2.0f;
	rightBottom_.y = size_.y / 2.0f;


	transformedLeftTop_.x;
	transformedLeftTop_.y;
	transformedRightTop_.x;
	transformedRightTop_.y;
	transformedLeftBottom_.x;
	transformedLeftBottom_.y;
	transformedRightBottom_.x;
	transformedRightBottom_.y;




}

//Vector2 Boss_Background::pos() const {
//
//	
//
//}


void Boss_Background::Update() {



	//回転角を増やす処理
	theta_ += 0.02f;


	//回転行列を求める
	Matrix3x3 rotateMatrix = MakeRotateMatrix(theta_);

	Matrix3x3 scaleMatrix = MakeScaleMatrix(scale_);

	Matrix3x3 translateMatrix = MakeTranslateMatrix(center_);

	Matrix3x3 worldMatrix = Mulutipy(scaleMatrix, rotateMatrix);

	worldMatrix = Mulutipy(worldMatrix, translateMatrix);

	//Transformを使い、各頂点とworldMatrixをかける

	transformedLeftTop_ = Transform(leftTop_, worldMatrix);

	transformedRightTop_ = Transform(rightTop_, worldMatrix);

	transformedLeftBottom_ = Transform(leftBottom_, worldMatrix);

	transformedRightBottom_ = Transform(rightBottom_, worldMatrix);


	//回転後の頂点を中心へ移動
	transformedLeftTop_.x += 400.0f;
	transformedLeftTop_.y += 100.0f;

	//回転後の頂点を中心へ移動
	transformedRightTop_.x += 400.0f;
	transformedRightTop_.y += 100.0f;

	//回転後の頂点を中心へ移動
	transformedLeftBottom_.x += 400.0f;
	transformedLeftBottom_.y += 100.0f;

	//回転後の頂点を中心へ移動
	transformedRightBottom_.x += 400.0f;
	transformedRightBottom_.y += 100.0f;

}


void Boss_Background::Draw() {

	Novice::DrawQuad(
		static_cast<int>(transformedLeftTop_.x), static_cast<int>(transformedLeftTop_.y),
		static_cast<int>(transformedRightTop_.x), static_cast<int>(transformedRightTop_.y),
		static_cast<int>(transformedLeftBottom_.x), static_cast<int>(transformedLeftBottom_.y),
		static_cast<int>(transformedRightBottom_.x), static_cast<int>(transformedRightBottom_.y),
		0, 0,
		1920, 1080,
		a,
		0xFFFFFF82
	);
}

Vector2 Boss_Background::pos() const
{
	return Vector2();
}