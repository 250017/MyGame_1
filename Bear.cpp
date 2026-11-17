#include "Bear.h"
#include "Engine/Model.h"
#include <DirectXMath.h>
#include "Player.h"
#include "Rabbit.h"
#include "Engine/Debug.h"



Bear::Bear(GameObject* pParent) :
	Enemy(pParent, "Bear")
{
}

Bear::~Bear()
{
}

void Bear::Initialize()
{
	Enemy::Initialize();
	transform_.position_ = { 10, 0, 0 };
	hModel_ = Model::Load("Enemy.fbx");
	moveSpeed_ = 0.2f;
	bearHeight_ = 2.0f;
	IsArriveDistination = false;
	IsMove = false;
	distinationPos_ = XMFLOAT3(0.0f, 0.0f, 0.0f);
	findPlayer_ = false;
	findRabbit_ = false;
	nearPlayer_ = false;
	nearRabbit_ = false;

	timer_ = 0;
	DisidedDirection_ = false;

	Collider* collider = new SphereCollider({ 0.0f, bearHeight_, 0.0f }, 1.8f);
	AddCollider(collider);//コライダーに追加

}

void Bear::Update()
{
	timer_++;
	if (FindObject("Player"))
	{
		if (Enemy::IsFindTarget(FindObject("Player"))) findPlayer_ = true;
		else findPlayer_ = false;
		if (Enemy::IsTargetNearby(FindObject("Player"))) nearPlayer_ = true;
		else nearPlayer_ = false;
	}
	if (Enemy::IsFindTarget(FindObject("Rabbit"))) findRabbit_ = true;
	else findRabbit_ = false;
	if (Enemy::IsTargetNearby(FindObject("Rabbit"))) nearRabbit_ = true;
	else nearRabbit_ = false;
	Debug::Log(findRabbit_, true);
	Debug::Log(nearRabbit_, true);
	Debug::Log(nearPlayer_, true);
	if (findRabbit_ && nearRabbit_)
	{
		Enemy::DisideDirection(FindObject("Rabbit"));
		Enemy::Move(moveSpeed_);
	}
	else if (findPlayer_ && nearPlayer_)
	{
		Enemy::DisideDirection(FindObject("Player"));
		Enemy::Move(moveSpeed_);
	}
	else
	{	
		if (timer_ / 60 < 2)
		{
			DisidedDirection_ = false;
		}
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
	Enemy::SnapToGround(bearHeight_);
}

void Bear::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
	CollisionDraw();
}

void Bear::Release()
{
}

void Bear::OnCollision(GameObject* pTarget)
{
	if (pTarget->GetObjectName() == "Arrow")
	{
		// 当たった時の処理
		KillMe();
		pTarget->KillMe();
	}
}

