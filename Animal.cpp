#include "Animal.h"
#include "Engine/Model.h"
#include "Engine/SphereCollider.h"
#include "Ground.h"
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "ObjectList.h"
#include "Engine/Input.h"

using namespace std;

namespace
{

}

Animal::Animal(GameObject* parent, const std::string& name, ObjectType type,
    AnimalSettings settings)
    : GameObject(parent, name, type), Setting(settings)
{

}

Animal::~Animal()
{
}

void Animal::Initialize()
{
    //transform_.position_ = XMFLOAT3(0.0f, 0.0f, 15.0f);
    //transform_.scale_ = XMFLOAT3(1.0f, 1.0f, 1.0f);
    //SphereCollider* collider = new SphereCollider({ 0.0f, 0.0f, 0.0f }, 1.0f);
    //AddCollider(collider)
    state_ = State::Idle;

    timer_ = 0;

    player_ = nullptr;
    player_ = static_cast<Player*>(FindObject("Player"));

    isDeathAnimationPlaying_ = false;
    isDead_ = false;
    isAttack_ = false;
    canDelete_ = false;

    hasDecidedDirection_ = false;

    isFleeing_ = false;
    
    hasArrivedAtTarget_ = false;

    isMoving_ = false;
    isEating_ = false;

    eatTimer_ = 0;

    meat_ = nullptr;

    isMoveToTarget_ = false;

    deathSequence_.AddChild([this]()->NodeStatus
        {
            return IsDead();
        });
    deathSequence_.AddChild([this]()->NodeStatus
        {
            ChangeState(State::Dead);
            return Die();
        });
    fleeSequence_.AddChild([this]()->NodeStatus
        {
            if (isFleeing_) return NodeStatus::Success;
            if (isAttack_) return NodeStatus::Failure;
            return (CanFlee());
        });
    fleeSequence_.AddChild([this]()->NodeStatus
        {
            ChangeState(State::Flee);
            return Flee();
        });
    attackSequence_.AddChild([this]()->NodeStatus
        {
            if (isAttack_) return NodeStatus::Success;
            return CanAttackEnemy();
        });
    attackSequence_.AddChild([this]()->NodeStatus
        {
            ChangeState(State::Attack);
            return Attack();
        });
    chaseEnemySequence_.AddChild([this]()->NodeStatus
        {
            return CanChaseEnemy();
        });
    chaseEnemySequence_.AddChild([this]()->NodeStatus
        {
            ChangeState(State::Chase);
            return MoveToTarget(targetEnemy_);
        });
}

void Animal::Update()
{
    Animal::SnapToGround(Setting.Height);
    //移動制限処理
    if (transform_.position_.x > MapWidth)
    {
        transform_.position_.x = MapWidth;
        transform_.rotate_.y = transform_.rotate_.y + 180;
    }
    if (transform_.position_.x < -MapWidth)
    {
        transform_.position_.x = -MapWidth;
        transform_.rotate_.y = transform_.rotate_.y + 180;
    }
    if (transform_.position_.z > MapDepth)
    {
        transform_.position_.z = MapDepth;
        transform_.rotate_.y = transform_.rotate_.y + 180;
    }
    if (transform_.position_.z < -MapDepth)
    {
        transform_.position_.z = -MapDepth;
        transform_.rotate_.y = transform_.rotate_.y + 180;
    }

    if (isDead_)
    {
        meat_ = Instantiate<Meat>(this->GetParent());
        meat_->SetPosition(this->GetPosition());
        ObjectList::AddList(meat_);
        ObjectList::RemoveObject(this);
        KillMe();
    }
}

void Animal::Draw()
{
    Model::SetTransform(hModel_, transform_);
    Model::Draw(hModel_, Model::GetAnimName(hModel_, animationNum_));
}

void Animal::Release()
{
}

void Animal::OnCollision(GameObject* target)
{
    if (target->GetObjectName() == "Arrow")
    {
        // 当たった時の処理
        hasPendingHitFromPlayer_ = true;
        hp_ = hp_ - 30;
        target->KillMe();
    }
}

bool Animal::IsFindTarget(GameObject* target)
{
    if (target != nullptr)
    {
        XMFLOAT3 targetPos = target->GetPosition();
        float toTarget = XMConvertToDegrees(
            atan2(
                targetPos.x - transform_.position_.x,
                targetPos.z - transform_.position_.z
            )
        );

        float modifyDirection = toTarget - transform_.rotate_.y;

        if (modifyDirection > 180.0f)
        {
            modifyDirection = modifyDirection - 360.0f;
        }

        if (modifyDirection < -180.0f)
        {
            modifyDirection = modifyDirection + 360.0f;
        }

        if (abs(modifyDirection) < Setting.HalfViewAngle)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    else
    {
        return false;
    }
}

bool Animal::IsTargetNearby(GameObject* target)
{
    if (target != nullptr)
    {
        XMFLOAT3 targetPos = target->GetPosition();

        float distance =
            (targetPos.x - transform_.position_.x) * (targetPos.x - transform_.position_.x) +
            (targetPos.z - transform_.position_.z) * (targetPos.z - transform_.position_.z);

        if (distance < Setting.ViewDistance * Setting.ViewDistance)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    else
    {
        return false;
    }
}

void Animal::AllowDeletion()
{
    canDelete_ = true;
}

void Animal::DecideDirection(GameObject* target)
{
    if (target != nullptr)
    {
        XMFLOAT3 targetPos = target->GetPosition(); //対象の座標

        float rad = atan2(
            targetPos.x - transform_.position_.x,
            targetPos.z - transform_.position_.z
        ); //対象への向き（ラジアン）

        float deg = XMConvertToDegrees(rad); //対象への向き（度）
        transform_.rotate_.y = deg;
    }
}

void Animal::DecideEscapeDirection(GameObject* target)
{
    if (target != nullptr)
    {
        XMFLOAT3 targetPos = target->GetPosition(); //対象の座標

        float rad = atan2(
            targetPos.x - transform_.position_.x,
            targetPos.z - transform_.position_.z
        ); //対象への向き（ラジアン）

        float deg = XMConvertToDegrees(rad); //対象への向き（度）
        transform_.rotate_.y = deg + 180;
    }
}

void Animal::DecideRandomDirection()
{
    transform_.rotate_.y = rand() % 360 - 180;
}

void Animal::Move(float moveSpeed)
{
    XMVECTOR position = XMLoadFloat3(&transform_.position_);//XMVECTORへの読み

    XMMATRIX rotationMatrix = XMMatrixRotationRollPitchYaw(
        0,
        XMConvertToRadians(transform_.rotate_.y),
        0
    );

    XMVECTOR moveDirection = XMVector3TransformCoord(Front, rotationMatrix);
    position = position + moveSpeed * moveDirection;

    XMStoreFloat3(&transform_.position_, position);
}

void Animal::SnapToGround(float height)
{
    //地面との当たり判定
    //レイキャストして、浮いてたら、地面まで落とす
    RayCastData data;
    data.start = transform_.position_;
    data.start.y = data.start.y + height * 2;//自分の足元より高い位置から
    data.dir = { 0, -1, 0 }; //真下にレイを飛ばす

    Ground* ground = (Ground*)FindObject("Ground");//groundオブジェクトを探す

    int groundModelHandle = ground->GetModelHandle();//groundオブジェクトのモデルのハンドルを得る
    Model::RayCast(groundModelHandle, &data);//

    if (data.hit == true)
    {
        transform_.position_.y = transform_.position_.y + (height * 2 - data.dist);
        //レイの発射位置から、地面までの距離を引く
    }
}

void Animal::TakeDamageFrom(GameObject* attacker)
{
    if (attacker != player_) hasPendingHitFromAnimal_ = true;
    hp_ = hp_ - attacker->GetAttackPower();
}

void Animal::ChangeState(State state)
{
    if (state_ != state)
    {
        state_ = state;
        ResetActionState();
    }
}

void Animal::SetAnimation(int animationNum)
{
    animationNum_ = animationNum;
    Model::SetAnimNum(hModel_, animationNum_);
}

float Animal::GetAttackPower()
{
    return Setting.AttackPower;
}


void Animal::ResetActionState()
{
    isWiting_ = false;
    isWalking_ = false;
    isFleeing_ = false;
    eatTimer_ = 0;
    fleeTimer_ = 0;
    isEating_ = false;
    isMoving_ = false;
    isAttack_ = false;
    isActionFinished_ = false;
    isMoveToTarget_ = false;
}

float Animal::GetDistance(GameObject* target)
{
    XMFLOAT3 targetPos = target->GetPosition();

    float distance =
        (targetPos.x - transform_.position_.x) * (targetPos.x - transform_.position_.x) +
        (targetPos.z - transform_.position_.z) * (targetPos.z - transform_.position_.z);

    return distance;
}

GameObject* Animal::FindNearestVisibleTarget(vector<GameObject*> objectList, bool includePlayer)
{
    vector<GameObject*> viewObjectList = {};
    GameObject* object = nullptr;
    //まず見えているオブジェクトをまとめる
    if (!objectList.empty())
    {
        for (int i = 0; i < objectList.size(); i++)
        {
            if (objectList[i] == this || objectList[i]->GetObjectName() == this->GetObjectName())
            {
                continue; //自分自身と同じ種族は除外
            }

            //見えている時だけ追加
            if (Animal::IsFindTarget(objectList[i]))
            {
                viewObjectList.push_back(objectList[i]);
            }
            //見えていない時は何もしない
        }
    }

    //見えているオブジェクトの中で自分から一番距離が近いものを見つける
    if (!viewObjectList.empty())
    {
        object = viewObjectList[0];//とりあえず一番最初を入れておく

        for (int i = 1; i < viewObjectList.size(); i++)
        {
            float currentDistance = Animal::GetDistance(object);//自分自身から比べるほうへの距離
            float candidateDistance = Animal::GetDistance(viewObjectList[i]);//自分自身から比べるほうへの距離

            if (currentDistance > candidateDistance)
            {
                object = viewObjectList[i];//近いほうを基準にする
            }
        }
    }

    //プレイヤーとも判定
    if (includePlayer)
    {
        if (Animal::IsFindTarget(player_) && object != nullptr && Input::IsKey(DIK_P))
        {
            XMFLOAT3 playerPos = player_->GetPosition(); //プレイヤーの座標
            XMFLOAT3 animalPos = object->GetPosition(); //動物の座標

            float playerDistance = Animal::GetDistance(player_); //自分自身からプレイヤーへの距離
            float animalDistance = Animal::GetDistance(object); //自分自身から一番近い動物への距離

            if (playerDistance < animalDistance)
            {
                object = player_;//プレイヤーと動物の距離を比べて近いほうをオブジェクトに入れる
            }
        }
        //プレイヤーしかいなかった時はプレイヤーを入れる
        else if (Animal::IsFindTarget(player_))
        {
            object = player_;
        }
    }

    return object;
}

GameObject* Animal::NearestTarget(std::vector<GameObject*> objectList)
{
    if (objectList.empty()) return nullptr;
    vector<GameObject*> viewObjectList = objectList;
    GameObject* object = nullptr;

    for (int i = 0; i < viewObjectList.size(); i++)
    {
        if (objectList[i] == this || objectList[i]->GetObjectName() == this->GetObjectName())
        {
            continue; //自分自身と同じ種族は除外
        }
        object = objectList[i]; //自分自身と同じ種類を抜いた基準のオブジェクト
    }

    for (int i = 0; i < viewObjectList.size(); i++)
    {
        if (objectList[i] == this || objectList[i]->GetObjectName() == this->GetObjectName())
        {
            continue; //自分自身と同じ種族は除外
        }
        float currentDistance = Animal::GetDistance(object);//自分自身から比べるほうへの距離
        float candidateDistance = Animal::GetDistance(viewObjectList[i]);//自分自身から比べるほうへの距離

        if (currentDistance > candidateDistance)
        {
            object = viewObjectList[i];//近いほうを基準にする
        }
    }
    return object;
}

NodeStatus Animal::Die()
{
    if (!isDeathAnimationPlaying_)
    {
        SetAnimation(Setting.AnimDeath);
        isDeathAnimationPlaying_ = true;
    }
    if (Model::IsFinishAnimation(hModel_))
    {
        isDead_ = true;
        return NodeStatus::Success;
    }
    return NodeStatus::Running;
}

NodeStatus Animal::Flee()
{
    if (!isFleeing_)
    {
        //最初の方向に逃げ続ける
        Animal::DecideEscapeDirection(targetEnemy_);
        isFleeing_ = true;
        SetAnimation(Setting.AnimDash);
    }
    Animal::DecideEscapeDirection(targetEnemy_);
    fleeTimer_++;
    Animal::Move(moveSpeed_ * Setting.FleeSpeedMultiplier);

    if (fleeTimer_ > Setting.FleeTime * 60)
    {
        isActionFinished_ = true;
    }
    return NodeStatus::Running;
}

NodeStatus Animal::Attack()
{
    if (targetEnemy_ == player_);
    else if (!ObjectList::ContainsObject(targetEnemy_))
    {
        targetEnemy_ = nullptr;
        return NodeStatus::Failure;
    }

    if (!isAttack_)
    {
        isAttack_ = true;
        isMoveToEnemy_ = false;
        SetAnimation(Setting.AnimAttack);
    }
    Animal::DecideDirection(targetEnemy_);

    if (Model::IsFinishAnimation(hModel_))
    {
        isAttack_ = false;
        isActionFinished_ = true;
        targetEnemy_->TakeDamageFrom(this);

        
        return NodeStatus::Success;
    }
    return NodeStatus::Running;
}


NodeStatus Animal::MoveToTarget(GameObject* target)
{
    if (!isMoveToTarget_)
    {
        SetAnimation(Setting.AnimDash);
        isMoveToTarget_ = true;
    }
    Animal::DecideDirection(target);

    Animal::Move(moveSpeed_ * Setting.ChaceEnemySpeedMultiplier);
    return NodeStatus::Running;
}

NodeStatus Animal::IsDead()
{
    if (hp_ <= 0)
    {
        return NodeStatus::Success;
    }

    return NodeStatus::Failure;
}

NodeStatus Animal::CanAttackEnemy()
{
    return NodeStatus();
}

NodeStatus Animal::CanChaseEnemy()
{
    return NodeStatus();
}

NodeStatus Animal::CanFlee()
{
    return NodeStatus();
}



NodeStatus Animal::IsHealthBelowHalf()
{
    if (hp_ / Setting.StartHp <= 0.5)
    {
        return NodeStatus::Success;
    }

    return NodeStatus::Failure;
}

NodeStatus Animal::HasFoundEnemy(GameObject* targetEnemy)
{
    targetEnemy_ = targetEnemy;
    if (targetEnemy_ == nullptr)
    {
        return NodeStatus::Failure;
    }

    return NodeStatus::Success;
}

NodeStatus Animal::HasFoundFood(GameObject* targetFood)
{
    targetFood_ = targetFood;

    if (targetFood_ != nullptr)
    {
        return NodeStatus::Success;
    }

    return NodeStatus::Failure;
}

NodeStatus Animal::IsTargetInAttackRange(GameObject* targetEnemy)
{
    if (targetEnemy == nullptr) return NodeStatus::Failure;
    float distance = Animal::GetDistance(targetEnemy);
    if (distance <= Setting.AttackDistance * Setting.AttackDistance)
    {
        return NodeStatus::Success;
    }
    return NodeStatus::Failure;
}

NodeStatus Animal::IsTargetInEatRange(GameObject* targetFood)
{
    if (targetFood == nullptr) return NodeStatus::Failure;
    float distance = Animal::GetDistance(targetFood);

    if (distance <= Setting.EatDistance * Setting.EatDistance)
    {
        return NodeStatus::Success;
    }

    return NodeStatus::Failure;
}
