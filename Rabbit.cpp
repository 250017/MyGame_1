//#include "Rabbit.h"
//#include "Engine/Model.h"
//#include <DirectXMath.h>
//#include "Player.h"
//#include "ObjectList.h"
//#include "time.h"
//#include "Engine/Debug.h"
//
//namespace
//{
//   
//}
//
//Rabbit::Rabbit(GameObject* parent)
//    : Animal(parent, "Rabbit", ObjectType::Animal, 
//        1.0f, 50.0f, 120.0f, 70, 400, 25, 25)
//{
//}
//
//Rabbit::~Rabbit()
//{
//}
//
//void Rabbit::Initialize()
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
//    hModel_ = Model::Load("Rabbit.fbx");
//
//    hp_ = StartHp;
//    moveSpeed_ = 0.1;
//
//    fleeTimer_ = FleeTime;
//
//    targetEnemy_ = nullptr;
//    targetFood_ = nullptr;
//
//    meat = nullptr;
//
//    isMoveToPlant = false;
//
//    Collider* collider = new SphereCollider(
//        { 0.0f, Height, 0.0f },
//        1.0f);
//
//    AddCollider(collider);//コライダーに追加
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
//                isMoveToPlant = false;
//                targetFood_ = nullptr;
//                return NodeStatus::Success;
//            }
//
//            return HasFoundEnemy(
//                Animal::FindNearestVisibleTarget(ObjectList::GetAnimals()));
//        });
//    fleeSequence_.AddChild([this]()->NodeStatus
//        {
//            return Flee();
//        });
//
//    //eatSequence_.AddChild([this]()->NodeStatus
//    //    {
//    //        return HasFoundEnemy(
//    //            Animal::FindNearestVisibleTarget(ObjectList::GetPlants()));
//    //    });
//    eatSequence_.AddChild([this]()->NodeStatus
//        {
//            if (isEating_) return NodeStatus::Success;
//            if (isMoveToPlant) return IsTargetInEatRange(targetFood_);
//            return NodeStatus::Failure;
//        });
//    eatSequence_.AddChild([this]()->NodeStatus
//        {
//            return Eat();
//        });
//    goToSequence_.AddChild([this]()->NodeStatus
//        {
//            if (isEating_) return NodeStatus::Failure;
//            return HasFoundFood(
//                Animal::FindNearestVisibleTarget(ObjectList::GetPlants()));
//        });
//    goToSequence_.AddChild([this]()->NodeStatus
//        {
//            return MoveToPlant();
//        });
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
//            return goToSequence_.UpdateNode();
//        });
//
//    root_.AddChild([this]()->NodeStatus
//        {
//            return Wander();
//        });
//}
//
//void Rabbit::Update()
//{
//    timer_++;
//    root_.UpdateNode();
//
//    Animal::Update();
//}
//
//void Rabbit::Draw()
//{
//    Model::SetTransform(hModel_, transform_);
//    Model::Draw(hModel_);
//    CollisionDraw();
//}
//
//void Rabbit::Release()
//{
//}
//
//void Rabbit::OnCollision(GameObject* target)
//{
//    if (target->GetObjectName() == "Arrow")
//    {
//        // 当たった時の処理
//        hp_ = hp_ - 50;
//        target->KillMe();
//    }
//
//    if (target->GetObjectName() == "Bear")
//    {
//        hp_ = hp_ - 50;
//    }
//}
//
//NodeStatus Rabbit::Die()
//{
//    isDead_ = true;
//    return NodeStatus::Success;
//}
//
//NodeStatus Rabbit::Flee()
//{
//    if (!isFleeing_)
//    {
//        //最初の方向に逃げ続ける
//        //Animal::DecideEscapeDirection(targetEnemy_);
//        isFleeing_ = true;
//    }
//    Animal::DecideEscapeDirection(targetEnemy_);
//    fleeTimer_--;
//    Animal::Move(moveSpeed_ * 3);
//
//    if (fleeTimer_ < 0)
//    {
//        isFleeing_ = false;
//        fleeTimer_ = FleeTime;
//    }
//    Debug::Log("逃げる", true);
//    return NodeStatus::Running;
//}
//
//NodeStatus Rabbit::MoveToPlant()
//{
//    Animal::DecideDirection(targetFood_);
//    Animal::Move(moveSpeed_ * 2);
//    Debug::Log("植物にむかう", true);
//    return NodeStatus::Running;
//}
//
//
//NodeStatus Rabbit::Eat()
//{
//    if (eatTimer_ == 0)
//    {
//        isEating_ = true;
//        isMoveToPlant = false;
//    }
//    eatTimer_++;
//    if (eatTimer_ > 180 || targetFood_ == nullptr)
//    {
//        isEating_ = false;
//        eatTimer_ = 0;
//        ObjectList::RemoveObject(targetFood_);
//        targetFood_->KillMe();
//        return NodeStatus::Success;
//    }
//    Debug::Log("食べる", true);
//    return NodeStatus::Running;
//}
//
//NodeStatus Rabbit::Idle()
//{
//
//    return NodeStatus::Running;
//}
//
//NodeStatus Rabbit::Wander()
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
//        Animal::Move(moveSpeed_ / 3);
//    }
//    else
//    {
//        timer_ = 0;
//    }
//    Debug::Log("はいかい", true);
//    return NodeStatus::Running;
//}
//
//NodeStatus Rabbit::IsDead()
//{
//    if (hp_ <= 0)
//    {
//        return NodeStatus::Success;
//    }
//
//    return NodeStatus::Failure;
//}
//
//NodeStatus Rabbit::IsHealthBelowHalf()
//{
//    if (hp_ / StartHp <= 0.5)
//    {
//        return NodeStatus::Success;
//    }
//
//    return NodeStatus::Failure;
//}
//
//NodeStatus Rabbit::HasFoundEnemy(GameObject* targetEnemy)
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
//NodeStatus Rabbit::HasFoundFood(GameObject* targetFood)
//{
//    targetFood_ = targetFood;
//    
//    if (targetFood_ != nullptr)
//    {
//        isMoveToPlant = true;
//        return NodeStatus::Success;
//    }
//
//    return NodeStatus::Failure;
//}
//
//NodeStatus Rabbit::IsTargetInEatRange(GameObject* targetFood)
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