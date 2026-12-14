#include "Deer.h"
#include "Engine/Model.h"
#include <DirectXMath.h>
#include "Player.h"
#include "ObjectList.h"
#include "time.h"
#include "Engine/Debug.h"


Deer::Deer(GameObject* pParent)
	:Animal(pParent, "Deer", ObjectType::Animal, 
        3.0f, 50.0f, 600.0f, 70, 400, 225, 225)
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
	Model::SetAnimSpeed(hModel_, 0.5f);
	Model::SetAnimNum(hModel_, 5);

    hp_ = StartHp;

    moveSpeed_ = 0.1;

   
    fleeTimer_ = 0;

    targetEnemy_ = nullptr;
    targetFood_ = nullptr;

    animationNum_ = 0;
    oldAnimationNum_ = 0;
    animationStartFrame_ = 0;

    //行動タイマー
    idleTimer_ = 0;
    eatTimer_ = 0;
    walkingTimer_ = 0;

    isMoveToPlant = false;


    //行動中か
    isWiting_ = false;
    isWalking_ = false;

	isActionFinished_ = true;

    meat = nullptr;


    actionRoll_ = 0;

    Collider* collider = new SphereCollider(
        { 0.0f, Height, 0.0f },
        2.0f);
    AddCollider(collider);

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
                targetFood_ = nullptr;
                return NodeStatus::Success;
            }
            return HasFoundEnemy(
                Animal::FindNearestVisibleTarget(ObjectList::GetAnimals()));
        });
    fleeSequence_.AddChild([this]()->NodeStatus
        {
            Animal::ResetActionState();
            return Flee();
        });
    eatSequence_.AddChild([this]()->NodeStatus
        {
            return Eat();
        });
    goToSequence_.AddChild([this]()->NodeStatus
        {
			if (isMoveToPlant) return NodeStatus::Success;
            return HasFoundFood(
                Animal::FindNearestVisibleTarget(ObjectList::GetPlants()));
        });
	goToSequence_.AddChild([this]()->NodeStatus
		{
			return MoveToPlant();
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
			if (actionRoll_ >= EatRate) return NodeStatus::Failure;
            return eatSequence_.UpdateNode();
        });
	root_.AddChild([this]()->NodeStatus
		{
			if (actionRoll_ >= EatRate) return NodeStatus::Failure;
			return goToSequence_.UpdateNode();
		});
    root_.AddChild([this]()->NodeStatus
        {
			//乱数がEatなのに、食べる対象がない場合は失敗にする
			if (actionRoll_ >= EatRate + IdleRate || actionRoll_ < EatRate) 
                return NodeStatus::Failure;
            return Idle();
        });
    root_.AddChild([this]()->NodeStatus
        {
            return Wander();
        });
}

void Deer::Update()
{
    timer_++;
    if (isActionFinished_)
    {
        actionRoll_ = rand() % 100;
		isActionFinished_ = false;
    }
    root_.UpdateNode();

	Debug::Log("actionRoll_:" + std::to_string(actionRoll_), true);

	Animal::Update();
}

void Deer::Draw()
{
    if (oldAnimationNum_ != animationNum_)
    {
        Model::SetAnimNum(hModel_, animationNum_);
        oldAnimationNum_ = animationNum_;
    }
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_, Model::GetAnimName(hModel_, animationNum_));
    CollisionDraw();
}

void Deer::Release()
{}

void Deer::OnCollision(GameObject * target)
{
    if (target->GetObjectName() == "Arrow")
    {
        // 当たった時の処理
        hp_ = hp_ - 50;
        target->KillMe();
    }
}

NodeStatus Deer::Die()
{
    isDead_ = true;
    return NodeStatus::Success;
}

NodeStatus Deer::Flee()
{
    if (!isFleeing_)
    {
        //最初の方向に逃げ続ける
        Animal::DecideEscapeDirection(targetEnemy_);
        isFleeing_ = true;
        animationNum_ = 4;
    }
    Animal::DecideEscapeDirection(targetEnemy_);
    fleeTimer_++;
    Animal::Move(moveSpeed_ * 4);

    if (fleeTimer_ > FleeTime)
    {
        isFleeing_ = false;
        fleeTimer_ = 0;
        isActionFinished_ = true;
    }
    return NodeStatus::Running;
}

NodeStatus Deer::MoveToPlant()
{
	if (!isMoveToPlant)
	{
		isMoveToPlant = true;
        Animal::DecideDirection(targetFood_);
        animationNum_ = 12;
	}
    Animal::Move(moveSpeed_ * 2);
    Debug::Log("gotoPlant", true);
    return NodeStatus::Running;
}

NodeStatus Deer::Eat()
{
    if (eatTimer_ == 0)
    {
        isEating_ = true;
        isMoveToPlant = false;
        animationNum_ = 3;
    }
    eatTimer_++;
    if (eatTimer_ > EatTime || targetFood_ == nullptr)
    {
        isEating_ = false;
        eatTimer_ = 0;
        ObjectList::RemoveObject(targetFood_);
		isActionFinished_ = true;
		if (targetFood_ != nullptr) targetFood_->KillMe();
        return NodeStatus::Success;
    }
    return NodeStatus::Running;
}

NodeStatus Deer::Idle()
{
    if (idleTimer_ == 0)
    {
        isWiting_ = true;
        animationNum_ = rand() % 3 + 6;
    }
    else if (Model::IsFinishAnimation(hModel_)) animationNum_ = rand() % 3 + 6;
    idleTimer_++;
    if (idleTimer_ > IdleTime)
    {
		isActionFinished_ = true;
    }
    return NodeStatus::Running;
}

NodeStatus Deer::Wander()
{
    animationNum_ = 12;
    if (walkingTimer_ == 0)
    {
        hasDecidedDirection_ = false;
        isWalking_ = true;
    }
    if (!hasDecidedDirection_)
    {
        Animal::DecideRandomDirection();
        hasDecidedDirection_ = true;
    }
    walkingTimer_++;
    Animal::Move(moveSpeed_);
    if (walkingTimer_ > WalkingTime)
    {
        isWalking_ = false;
        walkingTimer_ = 0;
		isActionFinished_ = true;
    }

    return NodeStatus::Running;
}

NodeStatus Deer::IsDead()
{
    if (hp_ <= 0)
    {
        return NodeStatus::Success;
    }

    return NodeStatus::Failure;
}

NodeStatus Deer::IsHealthBelowHalf()
{
    if (hp_ / StartHp <= 0.5)
    {
        return NodeStatus::Success;
    }

    return NodeStatus::Failure;
}

NodeStatus Deer::HasFoundEnemy(GameObject* targetEnemy)
{
    targetEnemy_ = targetEnemy;
    if (targetEnemy_ != nullptr)
    {
        return NodeStatus::Success;
    }

    return NodeStatus::Failure;
}

NodeStatus Deer::HasFoundFood(GameObject* targetFood)
{
    targetFood_ = targetFood;

    if (targetFood_ != nullptr)
    {
        return NodeStatus::Success;
    }

    return NodeStatus::Failure;
}

NodeStatus Deer::IsTargetInEatRange(GameObject* targetFood)
{
    if (targetFood == nullptr) return NodeStatus::Failure;
    float distance = Animal::GetDistance(targetFood);

    if (distance <= EatDistance)
    {
        return NodeStatus::Success;
    }

    return NodeStatus::Failure;
}
