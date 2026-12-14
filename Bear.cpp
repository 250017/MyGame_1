//#include "Bear.h"
//#include "Engine/Model.h"
//#include <DirectXMath.h>
//#include "Player.h"
//#include "Meat.h"
//#include "ObjectList.h"
//#include "time.h"
//
////デバック用
//#include "Engine/Input.h"
//
//Bear::Bear(GameObject* parent)
//    : Animal(parent, "Bear", ObjectType::Animal,
//        2.0f, 100.0f, 120.0f, 70.0f, 400.0f, 25.0f, 25.0f)
//{
//}
//
//Bear::~Bear()
//{
//}
//
//void Bear::Initialize()
//{
//    Animal::Initialize();
//
//    transform_.position_ = XMFLOAT3{
//        static_cast<float>(rand() % 50 - 25),
//        StartY,
//        static_cast<float>(rand() % 50 - 25)
//    };
//    transform_.scale_ = XMFLOAT3(2.0f, 2.0f, 2.0f);
//
//    hModel_ = Model::Load("Bear_1.fbx");
//    hModel_2 = Model::Load("Bear_2.fbx");
//
//    hp_ = StartHp;
//    moveSpeed_ = 0.2;
//
//    fleeTimer_ = FleeTime;
//
//    targetEnemy_ = nullptr;
//    targetFood_ = nullptr;
//
//    isEating_ = false;
//
//    meat = nullptr;
//
//    Collider* collider = new SphereCollider(
//        { 0.0f, Height, 0.0f },
//        3.0f);
//
//    AddCollider(collider); //コライダーに追加
//
//    //ビヘイビアツリーへの登録
//    deathSequence_.AddChild([this]()->NodeStatus
//        {
//            return IsDead();
//        });
//    deathSequence_.AddChild([this]()->NodeStatus
//        {
//            return Die();
//        });
//
//    fleeSequence_.AddChild([this]()->NodeStatus
//        {
//            if (isFleeing_)
//            {
//                eatTimer_ = 0;
//                isEating_ = false;
//                targetFood_ = nullptr;
//                return NodeStatus::Success;
//            }
//            if (hp_ / StartHp > 0.5) return NodeStatus::Failure;
//            float distance = 200;
//            if (targetEnemy_ != nullptr) distance = Animal::GetDistance(targetEnemy_);
//            if (distance >= 16) return NodeStatus::Failure;    //近くに敵がいない
//            return HasFoundEnemy(
//                Animal::FindNearestVisibleTarget(ObjectList::GetAnimals()));
//        });
//    fleeSequence_.AddChild([this]()->NodeStatus
//        {
//            return Flee();
//        });
//
//    eatSequence_.AddChild([this]()->NodeStatus
//        {
//            if (isEating_) return NodeStatus::Success;
//            if (IsHealthBelowHalf() == NodeStatus::Failure) return NodeStatus::Failure;
//            return IsTargetInEatRange(targetFood_);
//        });
//    eatSequence_.AddChild([this]()->NodeStatus
//        {
//            return Eat();
//        });
//
//    chaseSequence_.AddChild([this]()->NodeStatus
//        {
//            if (hp_ / StartHp > 0.5)
//            return HasFoundEnemy(
//                Animal::FindNearestVisibleTarget(ObjectList::GetAnimals()));
//            return HasFoundFood(
//                Animal::FindNearestVisibleTarget(ObjectList::GetFoods()));
//        });
//    chaseSequence_.AddChild([this]()->NodeStatus
//        {
//            return Chase();
//        });
//
//   
//
//    //ルートへの登録
//    root_.AddChild([this]()->NodeStatus
//        {
//            return deathSequence_.UpdateNode();
//        });
//
//    root_.AddChild([this]()->NodeStatus
//        {
//            return fleeSequence_.UpdateNode();
//        });
//
//    root_.AddChild([this]()->NodeStatus
//        {
//            return eatSequence_.UpdateNode();
//        });
//    root_.AddChild([this]()->NodeStatus
//        {
//            return chaseSequence_.UpdateNode();
//        });
//
//    root_.AddChild([this]()->NodeStatus
//        {
//            return Wander();
//        });
//}
//
//void Bear::Update()
//{
//    timer_++;
//    root_.UpdateNode();
//
//    if (Input::IsKeyDown(DIK_B)) Animal::DecideDirection(player_);
//    
//    Animal::Update();
//
//}
//
//void Bear::Draw()
//{
//    Model::SetTransform(hModel_, transform_);
//    Model::SetTransform(hModel_2, transform_);
//    if (hp_ / StartHp < 0.5) Model::Draw(hModel_2);
//    else Model::Draw(hModel_);
//    CollisionDraw();
//}
//
//void Bear::Release()
//{
//}
//
//void Bear::OnCollision(GameObject* target)
//{
//    if (target->GetObjectName() == "Arrow")
//    {
//        // 当たった時の処理
//        hp_ = hp_ - 40;
//        target->KillMe();
//    }
//}
//
//NodeStatus Bear::Die()
//{
//    isDead_ = true;
//	return NodeStatus();
//}
//
//NodeStatus Bear::Flee()
//{
//    if (!isFleeing_)
//    {
//        //最初の方向に逃げ続ける
//        //Animal::DecideEscapeDirection(targetEnemy_);
//        isFleeing_ = true;
//    }
//
//    fleeTimer_--;
//    Animal::Move(moveSpeed_ * 2);
//
//    Animal::DecideEscapeDirection(targetEnemy_);
//
//    if (fleeTimer_ < 0)
//    {
//        isFleeing_ = false;
//        fleeTimer_ = FleeTime;
//    }
//
//    return NodeStatus::Running;
//}
//
//NodeStatus Bear::Chase()
//{
//    if (hp_ / StartHp > 0.5) Animal::DecideDirection(targetEnemy_);
//    else Animal::DecideDirection(targetFood_);
//    Animal::Move(moveSpeed_ * 1.3);
//    return NodeStatus::Running;
//}
//
//NodeStatus Bear::Eat()
//{
//    if (eatTimer_ == 0)
//    {
//        isEating_ = true;
//    }
//    eatTimer_++;
//    if (eatTimer_ > 180 || targetFood_ == nullptr)
//    {
//        isEating_ = false;
//        eatTimer_ = 0;
//        hp_ += 30;
//        targetFood_->KillMe();
//        return NodeStatus::Success;
//    }
//
//    return NodeStatus::Running;
//}
//
//NodeStatus Bear::Wander()
//{
//    if (timer_ / 60 < 2)
//    {
//        hasDecidedDirection_ = false;
//    }
//    else if (timer_ / 60 < 8)
//    {
//        if (!hasDecidedDirection_)
//        {
//            Animal::DecideRandomDirection();
//            hasDecidedDirection_ = true;
//        }
//
//        Animal::Move(moveSpeed_);
//    }
//    else
//    {
//        timer_ = 0;
//    }
//
//    return NodeStatus::Running;
//}
//
//NodeStatus Bear::IsDead()
//{
//    if (hp_ <= 0)
//    {
//        return NodeStatus::Success;
//    }
//
//    return NodeStatus::Failure;
//}
//
//NodeStatus Bear::IsHealthBelowHalf()
//{
//    if (hp_ / StartHp <= 0.5)
//    {
//        return NodeStatus::Success;
//    }
//
//    return NodeStatus::Failure;
//}
//
//NodeStatus Bear::HasFoundEnemy(GameObject* targetEnemy)
//{
//    targetEnemy_ = targetEnemy;
//
//    if (targetEnemy_ != nullptr)
//    {
//        return NodeStatus::Success;
//    }
//
//    return NodeStatus::Failure;
//}
//
//NodeStatus Bear::HasFoundFood(GameObject* targetFood)
//{
//    targetFood_ = targetFood;
//
//    if (targetFood_ != nullptr)
//    {
//        return NodeStatus::Success;
//    }
//
//    return NodeStatus::Failure;
//}
//
//NodeStatus Bear::IsTargetInAttackRange(GameObject* targetAnimal)
//{
//    targetEnemy_ = targetAnimal;
//
//    XMFLOAT3 position = targetEnemy_->GetPosition();
//
//    float distance =
//        (position.x - transform_.position_.x) * (position.x - transform_.position_.x) +
//        (position.z - transform_.position_.z) * (position.z - transform_.position_.z);
//
//    if (targetEnemy_ != nullptr && distance <= AttackDistance)
//    {
//        return NodeStatus::Success;
//    }
//
//    return NodeStatus::Failure;
//}
//
//NodeStatus Bear::IsTargetInEatRange(GameObject* targetFood)
//{
//    if (targetFood == nullptr) return NodeStatus::Failure;
//    float distance = Animal::GetDistance(targetFood);
//
//    if (distance <= EatDistance)
//    {
//        return NodeStatus::Success;
//    }
//
//    return NodeStatus::Failure;
//}
