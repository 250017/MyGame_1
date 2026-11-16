#include "Rabbit.h"
#include "Engine/Model.h"
#include <DirectXMath.h>
#include "Player.h"

Rabbit::Rabbit(GameObject* pParent)
	:Enemy(pParent)
{
}

Rabbit::~Rabbit()
{
}

void Rabbit::Initialize()
{
	//時刻で初期化
	srand((unsigned int)time(NULL));
	timer_ = 0;
	hModel_ = Model::Load("Rabbit.fbx");
	moveSpeed_ = 0.1f;
	RabbitHeight_ = 1.0f;
	IsArriveDistination = false;
	IsMove = false;
	distinationPos_ = XMFLOAT3(0.0f, 0.0f, 0.0f);

	//大きさ
	transform_.scale_ = XMFLOAT3(2.0f, 2.0f, 2.0f);

	Collider* collider = new SphereCollider({ 0.0f, RabbitHeight_, 0.0f }, 1.0f);
	AddCollider(collider);//コライダーに追加

}

void Rabbit::Update()
{
	timer_++;
	Enemy::Move(distinationPos_, moveSpeed_);
	Enemy::SnapToGround(RabbitHeight_);

	Rabbit::DecideDistinationPos();
}

void Rabbit::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
	CollisionDraw();
}

void Rabbit::Release()
{
}

void Rabbit::OnCollision(GameObject* pTarget)
{
	if (pTarget->GetObjectName() == "Arrow")
	{
		// 当たった時の処理
		KillMe();
		pTarget->KillMe();
	}
}

void Rabbit::DecideDistinationPos()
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
