#include "Rabbit.h"
#include "Engine/Model.h"
#include <DirectXMath.h>
#include "Player.h"

Rabbit::Rabbit(GameObject* pParent)
	:Enemy(pParent, "Rabbit")
{
}

Rabbit::~Rabbit()
{
}

void Rabbit::Initialize()
{
	Enemy::Initialize();
	hModel_ = Model::Load("Rabbit.fbx");
	moveSpeed_ = 0.1f;
	RabbitHeight_ = 1.0f;
	IsArriveDistination = false;
	IsMove = false;
	distinationPos_ = XMFLOAT3(0.0f, 0.0f, 0.0f);
	findPlayer_ = false;
	nearPlayer_ = false;

	timer_ = 0;
	DisidedDirection_ = false;

	transform_.scale_ = XMFLOAT3(2.0f, 2.0f, 2.0f);
	HP = 50;

	Collider* collider = new SphereCollider({ 0.0f, RabbitHeight_, 0.0f }, 1.0f);
	AddCollider(collider);//コライダーに追加

}

void Rabbit::Update()
{
	timer_++;
	if (Enemy::IsFindTarget(FindObject("Player"))) findPlayer_ = true;
	else findPlayer_ = false;
	if (Enemy::IsTargetNearby(FindObject("Player"))) nearPlayer_ = true;
	else nearPlayer_ = false;
	if (findPlayer_ && nearPlayer_)
	{
		timer_ = 120;
		Enemy::DisideEscapeDirection(FindObject("Player"));
		Enemy::Move(moveSpeed_);
	}
	else
	{
		if (timer_ / 60 < 2) DisidedDirection_ = false;
		else if (timer_ / 60 < 8)
		{
			if (!DisidedDirection_)
			{
				Enemy::DisideDirectionRandom();
				DisidedDirection_ = true;
			}
			Enemy::Move(moveSpeed_);
		}
		else timer_ = 0;

	}
	Enemy::SnapToGround(RabbitHeight_);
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

