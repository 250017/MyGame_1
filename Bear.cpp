#include "Bear.h"
#include "Engine/Model.h"
#include <DirectXMath.h>
#include "Player.h"
#include "Meat.h"
#include "ObjectList.h"
#include "time.h"

Bear::Bear(GameObject* parent)
    : Animal(parent, "Bear", ObjectType::Animal)
{
}

Bear::~Bear()
{
}

void Bear::Initialize()
{
    Animal::Initialize();

    transform_.position_ = XMFLOAT3{
        static_cast<float>(rand() % 50 - 25),
        StartY,
        static_cast<float>(rand() % 50 - 25)
    };
    transform_.scale_ = XMFLOAT3(2.0f, 2.0f, 2.0f);

    hModel_ = Model::Load("Bear_1.fbx");

    startHp_ = 100.0f;
    hp_ = startHp_;
    height_ = 3.0f;
    moveSpeed_ = 0.2;

    fleeTime_ = 1200.0f;
    fleeTimer_ = fleeTime_;

    halfViewAngle_ = 80;
    viewDistance_ = 1600;
    attackDistance_ = 25;

    targetEnemy_ = nullptr;
    targetFood_ = nullptr;

    meat = nullptr;

    Collider* collider = new SphereCollider(
        { 0.0f, height_, 0.0f },
        3.0f);

    AddCollider(collider); //コライダーに追加

    //ビヘイビアツリーへの登録
    deathSequence_.AddChild([this]()->NodeStatus
        {
            return IsDead();
        });
    deathSequence_.AddChild([this]()->NodeStatus
        {
            return Die();
        });

    fleeSequence_.AddChild([this]()->NodeStatus
        {
            if (isFleeing_)
            {
                return NodeStatus::Success;
            }
            if (hp_ / startHp_ > 0.5) return NodeStatus::Failure;
            return HasFoundEnemy(
                Animal::FindNearestVisibleTarget(ObjectList::GetAnimals()));
        });
    fleeSequence_.AddChild([this]()->NodeStatus
        {
            return Flee();
        });
    chaseSequence_.AddChild([this]()->NodeStatus
        {
            return HasFoundEnemy(
                Animal::FindNearestVisibleTarget(ObjectList::GetAnimals()));
        });
    chaseSequence_.AddChild([this]()->NodeStatus
        {
            return Chase();
        });

    eatSequence_.AddChild([this]()->NodeStatus
        {
            return IsHealthBelowHalf();
        });
    eatSequence_.AddChild([this]()->NodeStatus
        {
            return HasFoundFood(
                Animal::FindNearestVisibleTarget(ObjectList::GetFoods()));
        });
    eatSequence_.AddChild([this]()->NodeStatus
        {
            return Eat();
        });

    //ルートへの登録
    root_.AddChild([this]()->NodeStatus
        {
            return deathSequence_.UpdateNode();
        });

    root_.AddChild([this]()->NodeStatus
        {
            return fleeSequence_.UpdateNode();
        });

    root_.AddChild([this]()->NodeStatus
        {
            return chaseSequence_.UpdateNode();
        });

    root_.AddChild([this]()->NodeStatus
        {
            return Wander();
        });
}

void Bear::Update()
{
    timer_++;
    root_.UpdateNode();

    Animal::SnapToGround(height_);

    if (transform_.position_.x > MapWidth) transform_.position_.x = MapWidth;
    if (transform_.position_.x < -MapWidth) transform_.position_.x = -MapWidth;
    if (transform_.position_.z > MapDepth) transform_.position_.z = MapDepth;
    if (transform_.position_.z < -MapDepth) transform_.position_.z = -MapDepth;

    if (isDead_)
    {
        meat = Instantiate<Meat>(GetParent());
        meat->SetPosition(Bear::GetPosition());
        KillMe();
    }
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

void Bear::OnCollision(GameObject* target)
{
    if (target->GetObjectName() == "Arrow")
    {
        // 当たった時の処理
        hp_ = hp_ - 50;
        target->KillMe();
    }
}

NodeStatus Bear::Die()
{
    isDead_ = true;
	return NodeStatus();
}

NodeStatus Bear::Flee()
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

NodeStatus Bear::Chase()
{
    Animal::DecideDirection(targetEnemy_);
    Animal::Move(moveSpeed_ * 2);
    return NodeStatus::Running;
}

NodeStatus Bear::Eat()
{
    return NodeStatus::Success;
}

NodeStatus Bear::Wander()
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

NodeStatus Bear::IsDead()
{
    if (hp_ <= 0)
    {
        return NodeStatus::Success;
    }

    return NodeStatus::Failure;
}

NodeStatus Bear::IsHealthBelowHalf()
{
    if (hp_ / startHp_ <= 0.5)
    {
        return NodeStatus::Success;
    }

    return NodeStatus::Failure;
}

NodeStatus Bear::HasFoundEnemy(GameObject* targetEnemy)
{
    targetEnemy_ = targetEnemy;

    if (targetEnemy_ != nullptr)
    {
        return NodeStatus::Success;
    }

    return NodeStatus::Failure;
}

NodeStatus Bear::HasFoundFood(GameObject* targetFood)
{
    targetFood_ = targetFood;

    if (targetFood_ != nullptr)
    {
        return NodeStatus::Success;
    }

    return NodeStatus::Failure;
}

NodeStatus Bear::IsTargetInAttackRange(GameObject* targetAnimal)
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
