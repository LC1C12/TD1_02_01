#pragma once
#pragma once
#include "Vector2.h"

class Boss_Background
{
public:
	Boss_Background();
	void Update();
	void Draw();
	Vector2 pos() const;
	int current_item;
	int a;

private:

	Vector2 size_;

	Vector2 center_;

	Vector2 scale_;

	Vector2 leftTop_;
	Vector2 rightTop_;
	Vector2 leftBottom_;
	Vector2 rightBottom_;


	Vector2 transformedLeftTop_;
	Vector2 transformedRightTop_;
	Vector2 transformedLeftBottom_;
	Vector2 transformedRightBottom_;




	struct Matrix3x3 {
		float m[3][3];
	};

	float theta_;



	//平行移動行列を作る関数
	Matrix3x3 MakeTranslateMatrix(Vector2 translate) {
		Matrix3x3 result = {};

		result.m[0][0] = 1.0f;
		result.m[0][1] = 0.0f;
		result.m[0][2] = 0.0f;

		result.m[1][0] = 0.0f;
		result.m[1][1] = 1.0f;
		result.m[1][2] = 0.0f;

		result.m[2][0] = translate.x;
		result.m[2][1] = translate.y;
		result.m[2][2] = 1.0f;


		return result;
	}




	//回転行列の作成関数
	Matrix3x3 MakeRotateMatrix(float theta) {

		Matrix3x3 result = {};

		result.m[0][0] = cosf(theta);
		result.m[0][1] = sinf(theta);
		result.m[0][2] = 0.0f;

		result.m[1][0] = -sinf(theta);
		result.m[1][1] = cosf(theta);
		result.m[1][2] = 0.0f;

		result.m[2][0] = 0.0f;
		result.m[2][1] = 0.0f;
		result.m[2][2] = 1.0f;

		return result;
	}

	//回転行列の作成関数
	Matrix3x3 MakeScaleMatrix(Vector2 scale) {

		Matrix3x3 result = {};

		result.m[0][0] = scale.x;
		result.m[0][1] = 0.0f;
		result.m[0][2] = 0.0f;

		result.m[1][0] = 0.0f;
		result.m[1][1] = scale.y;
		result.m[1][2] = 0.0f;

		result.m[2][0] = 0.0f;
		result.m[2][1] = 0.0f;
		result.m[2][2] = 1.0f;



		return result;
	}


	Matrix3x3 Mulutipy(Matrix3x3 matrix1, Matrix3x3 matrix2) {
		Matrix3x3 result = {};

		for (int i = 0; i < 3; i++) {
			for (int j = 0; j < 3; j++) {
				for (int k = 0; k < 3; k++) {
					result.m[i][j] += matrix1.m[i][k] * matrix2.m[k][j];
				}
			}
		}

		return result;
	}

	Vector2 Transform(Vector2 vector, Matrix3x3 matrix) {

		Vector2 result = {};

		result.x = vector.x * matrix.m[0][0] + vector.y * matrix.m[1][0] + 1.0f * matrix.m[2][0];
		result.y = vector.x * matrix.m[0][1] + vector.y * matrix.m[1][1] + 1.0f * matrix.m[2][1];
		float w = vector.x * matrix.m[0][2] + vector.y * matrix.m[1][2] + 1.0f * matrix.m[2][2];
		assert(w != 0.0f);//ベクトルに対して基本的な操作でwが0になることはないので、0の時はエラーを出す
		result.x /= w;//w=1がデカルト座標系であるので、wで割ることでデカルト座標系に変換する
		result.y /= w;

		return result;
	}


};