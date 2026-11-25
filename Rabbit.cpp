#include "Rabbit.h"
#include "Engine/Model.h"
#include <DirectXMath.h>
#include "Player.h"
#include "Meat.h"
#include "ObjectList.h"
#include "time.h"

namespace
{
    Meat* meat;
}

Rabbit::Rabbit(GameObject* parent)
    : Animal(parent, "Rabbit", ObjectType::Animal)
{
}

Rabbit::~Rabbit()
{
}

void Rabbit::Initialize()
{
    Animal::Initialize();

    transform_.position_ = XMFLOAT3{
        static_cast<float>(rand() % 50 - 25),
        StartY,
        static_cast<float>(rand() % 50 - 25)
    };
    transform_.scale_ = XMFLOAT3(2.0f, 2.0f, 2.0f);

    hModel_ = Model::Load("Rabbit.fbx");

    startHp_ = 50.0f;
    hp_ = startHp_;
    height_ = 1.0f;
    moveSpeed_ = 0.1;

    fleeTime_ = 600.0f;
    fleeTimer_ = fleeTime_;

    halfViewAngle_ = 70;
    viewDistance_ = 1600;
    attackDistance_ = 25;

    targetEnemy_ = nullptr;
    targetFood_ = nullptr;

    Collider* collider = new SphereCollider(
        { 0.0f, height_, 0.0f },
        1.0f
    );

    AddCollider(collider);//コライダーに追加

    //ビヘイビアツリーへの登録
    deathSequence_.AddChild([this]() -> NodeStatus
        {
            return IsDead();
        });

    deathSequence_.AddChild([this]() -> NodeStatus
        {
            return Die();
        });

    fleeSequence_.AddChild([this]() -> NodeStatus
        {
            if (isFleeing_)
            {
                return NodeStatus::Success;
            }

            return HasFoundEnemy(
                Animal::FindNearestVisibleTarget(ObjectList::GetAnimals())
            );
        });

    fleeSequence_.AddChild([this]() -> NodeStatus
        {
            return Flee();
        });

    eatSequence_.AddChild([this]() -> NodeStatus
        {
            return IsHealthBelowHalf();
        });

    eatSequence_.AddChild([this]() -> NodeStatus
        {
            return HasFoundFood(
                Animal::FindNearestVisibleTarget(ObjectList::GetFoods())
            );
        });

    eatSequence_.AddChild([this]() -> NodeStatus
        {
            return Eat();
        });

    //ルートへの登録
    root_.AddChild([this]() -> NodeStatus
        {
            return deathSequence_.UpdateNode();
        });

    root_.AddChild([this]() -> NodeStatus
        {
            return fleeSequence_.UpdateNode();
        });

    root_.AddChild([this]() -> NodeStatus
        {
            return Wander();
        });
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
    //    timer_ = 120;
    //    Animal::DecideEscapeDirection(FindObject("Bear"));
    //    Animal::Move(moveSpeed_);
    //}
    //else if (findPlayer_ && nearPlayer_)
    //{
    //    timer_ = 120;
    //    Animal::DecideEscapeDirection(FindObject("Player"));
    //    Animal::Move(moveSpeed_);
    //}
    //else
    //{
    //    if (timer_ / 60 < 2) hasDecidedDirection_ = false;
    //    else if (timer_ / 60 < 8)
    //    {
    //        if (!hasDecidedDirection_)
    //        {
    //            Animal::DecideRandomDirection();
    //            hasDecidedDirection_ = true;
    //        }
    //        Animal::Move(moveSpeed_);
    //    }
    //    else timer_ = 0;
    //}

    root_.UpdateNode();

    Animal::SnapToGround(height_);

    if (isDead_)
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

void Rabbit::OnCollision(GameObject* target)
{
    if (target->GetObjectName() == "Arrow")
    {
        // 当たった時の処理
        hp_ = hp_ - 50;
        target->KillMe();
    }

    if (target->GetObjectName() == "Bear")
    {
        hp_ = hp_ - 50;
    }
}

NodeStatus Rabbit::Die()
{
    isDead_ = true;
    return NodeStatus::Success;
}

NodeStatus Rabbit::Flee()
{
    if (!isFleeing_)
    {
        //最初の方向に逃げ続ける
        Animal::DecideEscapeDirection(targetEnemy_);
        isFleeing_ = true;
    }

    fleeTimer_--;
    Animal::Move(moveSpeed_ * 2);

    if (fleeTimer_ < 0)
    {
        isFleeing_ = false;
        fleeTimer_ = fleeTime_;
    }

    return NodeStatus::Running;
}

NodeStatus Rabbit::Eat()
{
    return NodeStatus::Success;
}

NodeStatus Rabbit::Wander()
{
    if (timer_ / 60 < 2)
    {
        hasDecidedDirection_ = false;
    }
    else if (timer_ / 60 < 8)
    {
        if (!hasDecidedDirection_)
        {
            Animal::DecideRandomDirection();
            hasDecidedDirection_ = true;
        }

        Animal::Move(moveSpeed_);
    }
    else
    {
        timer_ = 0;
    }

    return NodeStatus::Running;
}

NodeStatus Rabbit::IsDead()
{
    if (hp_ <= 0)
    {
        return NodeStatus::Success;
    }

    return NodeStatus::Failure;
}

NodeStatus Rabbit::IsHealthBelowHalf()
{
    if (hp_ / startHp_ <= 0.5)
    {
        return NodeStatus::Success;
    }

    return NodeStatus::Failure;
}

NodeStatus Rabbit::HasFoundEnemy(GameObject* targetEnemy)
{
    targetEnemy_ = targetEnemy;

    if (targetEnemy_ != nullptr)
    {
        return NodeStatus::Success;
    }

    return NodeStatus::Failure;
}

NodeStatus Rabbit::HasFoundFood(GameObject* targetFood)
{
    targetFood_ = targetFood;

    if (targetFood_ != nullptr)
    {
        return NodeStatus::Success;
    }

    return NodeStatus::Failure;
}

NodeStatus Rabbit::IsTargetInAttackRange(GameObject* targetAnimal)
{
    targetEnemy_ = targetAnimal;

    XMFLOAT3 position = targetEnemy_->GetPosition();

    float distance =
        (position.x - transform_.position_.x) * (position.x - transform_.position_.x) +
        (position.z - transform_.position_.z) * (position.z - transform_.position_.z);

    if (targetEnemy_ != nullptr && distance <= attackDistance_)
    {
        return NodeStatus::Success;
    }

    return NodeStatus::Failure;
}