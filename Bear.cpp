#include "Bear.h"
#include "Engine/Model.h"
#include <DirectXMath.h>
#include "Player.h"

Bear::Bear(GameObject* pParent)
	:Enemy(pParent)
{
}

Bear::~Bear()
{
}

void Bear::Initialize()
{
	//時刻で初期化
	srand((unsigned int)time(NULL));
	timer_ = 0;
	hModel_ = Model::Load("Enemy.fbx");
	moveSpeed_ = 0.1f;
	bearHeight_ = 2.0f;
	IsArriveDistination = false;
	IsMove = false;
	distinationPos_ = XMFLOAT3(0.0f, 0.0f, 0.0f);

}

void Bear::Update()
{
	timer_++;
	Enemy::Move(distinationPos_, moveSpeed_);
	Enemy::SnapToGround(bearHeight_);
	Bear::DecideDistinationPos();
}

void Bear::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Bear::Release()
{
}

void Bear::OnCollision(GameObject* pTarget)
{
}

void Bear::DecideDistinationPos()
{
	if (Enemy::IsFindPlayer()) 
	{
		Player* player = static_cast<Player*>(FindObject("Player"));
		distinationPos_ = player->GetPosition();
	}
	else if (timer_ % 300 == 0)
	{
		float randomX = static_cast<float>(rand() % 50 - 25); // -50から25の範囲でランダムなX座標を生成
		float randomZ = static_cast<float>(rand() % 50 - 25); // -50から25の範囲でランダムなZ座標を生成
		distinationPos_ = XMFLOAT3(randomX, 0.0f, randomZ);
	}
}
