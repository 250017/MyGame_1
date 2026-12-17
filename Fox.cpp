#include "Fox.h"
#include "Engine/Model.h"
#include <DirectXMath.h>
#include "Player.h"
#include "ObjectList.h"
#include "time.h"
#include "Engine/Debug.h"


//動物ごとの定数
AnimalSettings Fox::GetSettings()
{
    AnimalSettings setting{};
    setting.Height = 3.0f; //高さを設定する
    setting.StartHp = 100.0f; //基準のHPを設定する
    setting.FleeTime = 10.0f; //逃走時間を設定する
    setting.IdleTime = 15.0f; //待機時間
    setting.WalkingTime = 5.0f;
    setting.EatTime = 15.0f;
    setting.HalfViewAngle = 70.0f; //視野角の半分を設定する
    setting.ViewDistance = 20.0f; //索敵距離の判定値を設定する
    setting.AttackDistance = 15.0f; //攻撃距離の判定値を設定する
    setting.EatDistance = 10.0f; //食事距離の判定値を設定する
    setting.ChaceEnemySpeedMultiplier = 5.0f;
    setting.FleeSpeedMultiplier = 5.0f;

    setting.EatRate = 65.0f;
    setting.WanderRate = 5.0f;
    setting.IdleRate = 30.0f;

    setting.AnimDeath = 1;
    setting.AnimDash = 3;
    setting.AnimAttack = 0;

    return setting;
}

Fox::Fox(GameObject* pParent)
    :Animal(pParent, "Fox", ObjectType::Animal,
        GetSettings())
{
}

Fox::~Fox()
{
}

void Fox::Initialize()
{
    Animal::Initialize();

    AnimalSettings setting{};


    transform_.position_ = XMFLOAT3{
        static_cast<float>(rand() % 50 - 25),
        StartY,
        static_cast<float>(rand() % 50 - 25)
    };
    transform_.scale_ = XMFLOAT3(0.03f, 0.03f, 0.03f);

    hModel_ = Model::Load("Fox.fbx");
    Model::SetAnimSpeed(hModel_, 0.5f);
    Model::SetAnimNum(hModel_, 5);

    hp_ = Setting.StartHp;

    moveSpeed_ = 0.1;


    fleeTimer_ = 0;

    targetEnemy_ = nullptr;
    targetFood_ = nullptr;

    animationNum_ = ANIM_IDLE_1;
    oldAnimationNum_ = 0;
    animationStartFrame_ = 0;

    //行動タイマー
    idleTimer_ = 0;
    eatTimer_ = 0;
    walkingTimer_ = 0;

    isMoveToEnemy = false;
    isMoveToPlant = false;


    //行動中か
    isWiting_ = false;
    isWalking_ = false;

    isActionFinished_ = true;

    meat = nullptr;

    //攻撃を受けたか
    hasPendingHitFromAnimal_ = false;
    hasPendingHitFromPlayer_ = false;

    actionRoll_ = 0;

    Collider* collider = new SphereCollider(
        { 0.0f, Setting.Height * 2, 0.0f },
        3.0f);
    AddCollider(collider);

    //ビヘイビアツリーへの登録
    chaseEnemySequence_.AddChild([this]()->NodeStatus
        {
            if (isMoveToEnemy) return NodeStatus::Success;
            return CanChaseEnemy();
        });
    chaseEnemySequence_.AddChild([this]()->NodeStatus
        {
            return MoveToTarget(targetEnemy_);
        });
    eatSequence_.AddChild([this]()->NodeStatus
        {
            return IsTargetInEatRange(targetFood_);
        });
    eatSequence_.AddChild([this]()->NodeStatus
        {
            return Eat();
        });
    chasePlantSequence_.AddChild([this]()->NodeStatus
        {
            if (isMoveToPlant) return NodeStatus::Success;
            return HasFoundFood(
                Animal::FindNearestVisibleTarget(ObjectList::GetPlants()));
        });
    chasePlantSequence_.AddChild([this]()->NodeStatus
        {
            return MoveToPlant();
        });

    //ルートへの登録
    root_.AddChild([this]()->NodeStatus
        {
            return Animal::deathSequence_.UpdateNode();
        });
    root_.AddChild([this]()->NodeStatus
        {
            return Animal::fleeSequence_.UpdateNode();
        });
    root_.AddChild([this]()->NodeStatus
        {
            return Animal::attackSequence_.UpdateNode();
        });
    root_.AddChild([this]()->NodeStatus
        {
            return chaseEnemySequence_.UpdateNode();
        });
    root_.AddChild([this]()->NodeStatus
        {
            if (actionRoll_ >= Setting.EatRate) return NodeStatus::Failure;
            return eatSequence_.UpdateNode();
        });
    root_.AddChild([this]()->NodeStatus
        {
            if (actionRoll_ >= Setting.EatRate) return NodeStatus::Failure;
            return chasePlantSequence_.UpdateNode();
        });
    root_.AddChild([this]()->NodeStatus
        {
            //乱数がEatなのに、食べる対象がない場合は失敗にする
            if (actionRoll_ >= Setting.EatRate + Setting.IdleRate || actionRoll_ < Setting.EatRate)
                return NodeStatus::Failure;
            return Idle();
        });
    root_.AddChild([this]()->NodeStatus
        {
            return Wander();
        });
}

void Fox::Update()
{
    timer_++;
    if (isActionFinished_)
    {
        Animal::ResetActionState();
        actionRoll_ = rand() % 100;
        isActionFinished_ = false;
        Debug::Log("actionRoll_:" + std::to_string(actionRoll_), true);

    }
    root_.UpdateNode();


    Animal::Update();
}

void Fox::Draw()
{
    if (oldAnimationNum_ != animationNum_)
    {
        Model::SetAnimNum(hModel_, animationNum_);
        oldAnimationNum_ = animationNum_;
    }
    Model::SetTransform(hModel_, transform_);
    Model::Draw(hModel_, Model::GetAnimName(hModel_, animationNum_));
    //CollisionDraw();
}

void Fox::Release()
{
}

NodeStatus Fox::MoveToPlant()
{
    if (!isMoveToPlant)
    {
        isMoveToPlant = true;
        animationNum_ = ANIM_WALK;
    }
    Animal::DecideDirection(targetFood_);
    Animal::Move(moveSpeed_ * 3);
    return NodeStatus::Running;
}

NodeStatus Fox::Eat()
{
    if (eatTimer_ == 0)
    {
        isEating_ = true;
        isMoveToPlant = false;
        animationNum_ = ANI_EAT;
    }
    eatTimer_++;
    if (eatTimer_ > Setting.EatTime * 60 || targetFood_ == nullptr)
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

NodeStatus Fox::Idle()
{
    if (idleTimer_ == 0)
    {
        isWiting_ = true;
        animationNum_ = rand() % 3 + 5;
    }
    else if (Model::IsFinishAnimation(hModel_)) animationNum_ = rand() % 3 + 5;
    idleTimer_++;
    if (idleTimer_ > Setting.IdleTime * 60)
    {
        isActionFinished_ = true;
    }
    return NodeStatus::Running;
}

NodeStatus Fox::Wander()
{
    animationNum_ = ANIM_WALK;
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
    if (walkingTimer_ > Setting.WalkingTime * 60)
    {
        isWalking_ = false;
        walkingTimer_ = 0;
        isActionFinished_ = true;
    }

    return NodeStatus::Running;
}

NodeStatus Fox::CanAttackEnemy()
{
    if (Fox::CanChaseEnemy() == NodeStatus::Failure)
        return NodeStatus::Failure;
    if (IsTargetInAttackRange(targetEnemy_) == NodeStatus::Failure)
        return NodeStatus::Failure;

    return NodeStatus::Success;
}

NodeStatus Fox::CanChaseEnemy()
{
    if (hp_ / Setting.StartHp < 0.5)
        return NodeStatus::Failure;
    targetEnemy_ = Animal::FindNearestVisibleTarget(ObjectList::GetAnimals());
    if (hasPendingHitFromPlayer_) targetEnemy_ = player_;
    else if (hasPendingHitFromAnimal_)
        targetEnemy_ = Animal::NearestTarget(ObjectList::GetAnimals());
    if (targetEnemy_ == nullptr) return NodeStatus::Failure;
    return NodeStatus::Success;
}

NodeStatus Fox::CanFlee()
{
    if (Animal::IsHealthBelowHalf() == NodeStatus::Failure)
        return NodeStatus::Failure;
    if (!Animal::IsFindTarget(targetEnemy_))
        return NodeStatus::Failure;
    return NodeStatus::Success;
}