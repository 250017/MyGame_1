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
	:Animal(pParent, "Rabbit", ObjectType::Animal)
{
}

Rabbit::~Rabbit()
{
}

void Rabbit::Initialize()
{
	Animal::Initialize();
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



	transform_.scale_ = XMFLOAT3(2.0f, 2.0f, 2.0f);
	startHP = 50.0f;
	HP = startHP;
	DisidedDirection_ = false;

	IsDead_ = false;
	canDelete_ = false;

	halfViewAngle_ = 70;
	viewDistance_ = 1600;
	atackDixtance_ = 25;


	pTargetAnimal_ = nullptr;
	pTargetFood_ = nullptr;

	Collider* collider = new SphereCollider({ 0.0f, RabbitHeight_, 0.0f }, 1.0f);
	AddCollider(collider);//コライダーに追加

	//ビヘイビアツリーへの登録
	dethSequence_.AddChild([this]()->NodeStatus {return IsDead();});
	dethSequence_.AddChild([this]()->NodeStatus {return Die();});
	fleeSequence_.AddChild([this]()->NodeStatus
		{
			return HasFoundAnimal(Animal::FindNearestVisibleTarget(ObjectList::GetAnimals()));
		});
	fleeSequence_.AddChild([this]()->NodeStatus {return Flee();});
	eatSuquence_.AddChild([this]()->NodeStatus {return IsHealthBelowHalf();});
	eatSuquence_.AddChild([this]()->NodeStatus 
		{
			return HasFoundFood(Animal::FindNearestVisibleTarget(ObjectList::GetFoods()));
		});
	eatSuquence_.AddChild([this]()->NodeStatus {return Eat();});

	//ルートへの登録
	root_.AddChild([this]()->NodeStatus {return dethSequence_.UpdateNode();});
	root_.AddChild([this]()->NodeStatus {return fleeSequence_.UpdateNode();});
	root_.AddChild([this]()->NodeStatus {return Wander();});
}

void Rabbit::Update()
{
	timer_++;
	//if (Animal::IsFindTarget(FindObject("Player"))) findPlayer_ = true;
	//else findPlayer_ = false;
	//if (Animal::IsTargetNearby(FindObject("Player"))) nearPlayer_ = true;
	//else nearPlayer_ = false;
	//if (Animal::IsFindTarget(FindObject("Rabbit"))) findBear_ = true;
	//else findBear_ = false;
	//if (Animal::IsTargetNearby(FindObject("Rabbit"))) nearBear_ = true;
	//else nearBear_ = false;
	//if (findBear_ && nearBear_)
	//{
	//	timer_ = 120;
	//	Animal::DisideEscapeDirection(FindObject("Bear"));
	//	Animal::Move(moveSpeed_);
	//}
	//else if (findPlayer_ && nearPlayer_)
	//{
	//	timer_ = 120;
	//	Animal::DisideEscapeDirection(FindObject("Player"));
	//	Animal::Move(moveSpeed_);
	//}
	//else
	//{
	//	if (timer_ / 60 < 2) DisidedDirection_ = false;
	//	else if (timer_ / 60 < 8)
	//	{
	//		if (!DisidedDirection_)
	//		{
	//			Animal::DisideDirectionRandom();
	//			DisidedDirection_ = true;
	//		}
	//		Animal::Move(moveSpeed_);
	//	}
	//	else timer_ = 0;

	//}
	root_.UpdateNode();


	Animal::SnapToGround(RabbitHeight_);

	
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

NodeStatus Rabbit::Die()
{
	IsDead_ = true;
	return NodeStatus::Success;
}

NodeStatus Rabbit::Flee()
{
	timer_ = 120;
	Animal::DisideEscapeDirection(pTargetAnimal_);
	Animal::Move(moveSpeed_);
	return NodeStatus::Running;
}

NodeStatus Rabbit::Eat()
{
	return NodeStatus::Success;
}

NodeStatus Rabbit::Wander()
{
	if (timer_ / 60 < 2) DisidedDirection_ = false;
	else if (timer_ / 60 < 8)
	{
		if (!DisidedDirection_)
		{
			Animal::DisideDirectionRandom();
			DisidedDirection_ = true;
		}
		Animal::Move(moveSpeed_);
	}
	else timer_ = 0;
	return NodeStatus::Running;
}

NodeStatus Rabbit::IsDead()
{
	if (HP <= 0) return NodeStatus::Success;
	return NodeStatus::Failure;
}

NodeStatus Rabbit::IsHealthBelowHalf()
{
	if (HP / startHP <= 0.5) return NodeStatus::Success;
	return NodeStatus::Failure;
}

NodeStatus Rabbit::HasFoundAnimal(GameObject* pTarget_Animal)
{
	pTargetAnimal_ = pTarget_Animal;
	if (pTargetAnimal_ != nullptr) return NodeStatus::Success;
	return NodeStatus::Failure;
}

NodeStatus Rabbit::HasFoundFood(GameObject* pTarget_Food)
{
	pTargetFood_ = pTarget_Food;
	if (pTargetFood_ != nullptr) return NodeStatus::Success;
	return NodeStatus::Failure;
}

NodeStatus Rabbit::IsTargetInAttackRange(GameObject* pTarget_Animal)
{
	pTargetAnimal_ = pTarget_Animal;
	XMFLOAT3 position = pTargetAnimal_->GetPosition();
	float distance = (position.x - transform_.position_.x) * (position.x - transform_.position_.x)
		+ (position.z - transform_.position_.z) * (position.z - transform_.position_.z);
	if (pTargetAnimal_ != nullptr && distance <= atackDixtance_) return NodeStatus::Success;
	return NodeStatus::Failure;
}

