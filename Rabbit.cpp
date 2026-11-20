#include "Rabbit.h"
#include "Engine/Model.h"
#include <DirectXMath.h>
#include "Player.h"
#include "Meat.h"
#include "ObjectList.h"


namespace
{
	Meat* meat;
}
Rabbit::Rabbit(GameObject* pParent)
	:Enemy(pParent, "Rabbit", ObjectType::Animal)
{
}

Rabbit::~Rabbit()
{
}

void Rabbit::Initialize()
{
	Enemy::Initialize();
	transform_.position_ = XMFLOAT3{ 20.0f, 0, 20.0f };
	hModel_ = Model::Load("Rabbit.fbx");
	moveSpeed_ = 0.1f;
	RabbitHeight_ = 1.0f;
	IsArriveDistination = false;
	IsMove = false;
	distinationPos_ = XMFLOAT3(0.0f, 0.0f, 0.0f);
	findPlayer_ = false;
	nearPlayer_ = false;
	findBear_ = false;
	nearBear_ = false;

	timer_ = 0;
	DisidedDirection_ = false;

	IsDead_ = false;
	canDelete_ = false;

	transform_.scale_ = XMFLOAT3(2.0f, 2.0f, 2.0f);
	HP = 50;

	Collider* collider = new SphereCollider({ 0.0f, RabbitHeight_, 0.0f }, 1.0f);
	AddCollider(collider);//コライダーに追加

	//ビヘイビアツリーへの登録
	//Selector
	Selector* selector = new Selector();
	selector->AddChild([this]()->NodeStatus { return this->Die();}); //後から実行するように登録
	selector->AddChild([this]()->NodeStatus { return this->Flee();});
	selector->AddChild([this]()->NodeStatus { return this->Eat();});
	selector->AddChild([this]()->NodeStatus { return this->Wander();});

	//Sequence
	Sequence* sequence = new Sequence();
	sequence->AddChild([this]()->NodeStatus { return this->IsHealthBelowHalf();});
	sequence->AddChild([this]()->NodeStatus { return this->HasFoundEnemy(Enemy::FindNearestVisibleTarget(ObjectList::GetAnimals()));});


}

void Rabbit::Update()
{
	timer_++;
	if (Enemy::IsFindTarget(FindObject("Player"))) findPlayer_ = true;
	else findPlayer_ = false;
	if (Enemy::IsTargetNearby(FindObject("Player"))) nearPlayer_ = true;
	else nearPlayer_ = false;
	if (Enemy::IsFindTarget(FindObject("Rabbit"))) findBear_ = true;
	else findBear_ = false;
	if (Enemy::IsTargetNearby(FindObject("Rabbit"))) nearBear_ = true;
	else nearBear_ = false;
	if (findBear_ && nearBear_)
	{
		timer_ = 120;
		Enemy::DisideEscapeDirection(FindObject("Bear"));
		Enemy::Move(moveSpeed_);
	}
	else if (findPlayer_ && nearPlayer_)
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

	if (HP <= 0) IsDead_ = true;
	if (IsDead_)
	{
		meat = Instantiate<Meat>(GetParent());
		meat->SetPosition(Rabbit::GetPosition());
		KillMe();
	}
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
		HP = HP - 50;
		pTarget->KillMe();
	}
	if (pTarget->GetObjectName() == "Bear");
	{
		HP = HP - 50;
	}
}

