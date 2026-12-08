#include "Deer.h"
#include "Engine/Model.h"
#include <DirectXMath.h>
#include "Player.h"
#include "ObjectList.h"
#include "time.h"
#include "Engine/Debug.h"


Deer::Deer(GameObject* pParent)
	:Animal(pParent, "Deer", ObjectType::Animal)
{}

Deer::~Deer()
{}

void Deer::Initialize()
{
    Animal::Initialize();

    transform_.position_ = XMFLOAT3{
        static_cast<float>(rand() % 50 - 25),
        StartY,
        static_cast<float>(rand() % 50 - 25)
    };
    transform_.scale_ = XMFLOAT3(0.05f, 0.05f, 0.05f);

    hModel_ = Model::Load("Deer.fbx");
    Model::SetAnimFrame(hModel_, 0, 60, 0.5);

    startHp_ = 50.0f;
    hp_ = startHp_;
    height_ = 3.0f;
    moveSpeed_ = 0.1;

    fleeTime_ = 120.0f;
    fleeTimer_ = fleeTime_;

    halfViewAngle_ = 70;
    viewDistance_ = 400;
    attackDistance_ = 25;
    eatDistance_ = 4;

    targetEnemy_ = nullptr;
    targetFood_ = nullptr;

    meat = nullptr;

    isMoveToPlant = false;

    Collider* collider = new SphereCollider(
        { 0.0f, height_, 0.0f },
        1.0f);
}

void Deer::Update()
{
	Animal::Update();
}

void Deer::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Deer::Release()
{}

void Deer::OnCollision(GameObject * pTarget)
{}

NodeStatus Deer::Die()
{
	return NodeStatus();
}

NodeStatus Deer::Flee()
{
	return NodeStatus();
}

NodeStatus Deer::MoveToPlant()
{
	return NodeStatus();
}

NodeStatus Deer::Eat()
{
	return NodeStatus();
}

NodeStatus Deer::Idle()
{
	return NodeStatus();
}

NodeStatus Deer::Wander()
{
	return NodeStatus();
}

NodeStatus Deer::IsDead()
{
	return NodeStatus();
}

NodeStatus Deer::IsHealthBelowHalf()
{
	return NodeStatus();
}

NodeStatus Deer::HasFoundEnemy(GameObject* targetEnmey)
{
	return NodeStatus();
}

NodeStatus Deer::HasFoundFood(GameObject* targetFood)
{
	return NodeStatus();
}

NodeStatus Deer::IsTargetInEatRange(GameObject* targetFood)
{
	return NodeStatus();
}
