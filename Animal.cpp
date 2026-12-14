#include "Animal.h"
#include "Engine/Model.h"
#include "Engine/SphereCollider.h"
#include "Ground.h"
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "ObjectList.h"

using namespace std;

namespace
{

}

Animal::Animal(GameObject* parent, const std::string& name, ObjectType type,
    float height, float startHp, float fleeTime, float halfViewAngle, 
    float viewDistance, float attackDistance, float eatDistance)
    : GameObject(parent, name, type)
    , Height(height), StartHp(startHp), FleeTime(fleeTime), HalfViewAngle(halfViewAngle),
    ViewDistance(viewDistance),AttackDistance(attackDistance), EatDistance(eatDistance)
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

    timer_ = 0;

    player_ = nullptr;
    player_ = static_cast<Player*>(FindObject("Player"));

    isDead_ = false;
    canDelete_ = false;

    hasDecidedDirection_ = false;

    isFleeing_ = false;
    
    hasArrivedAtTarget_ = false;

    isMoving_ = false;

    isEating_ = false;

    eatTimer_ = 0;

    meat_ = nullptr;

    deathSequence_.AddChild([this]()->NodeStatus
        {
            return IsDead();
        });
    deathSequence_.AddChild([this]()->NodeStatus
        {
            return Die();
        });
}

void Animal::Update()
{
    Animal::SnapToGround(Height);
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
        ObjectList::AddFood(meat_);
        ObjectList::RemoveObject(this);
        KillMe();
    }
}

void Animal::Draw()
{
}

void Animal::Release()
{
}

//void Animal::OnCollision(GameObject* target)
//{
//    if (target->GetObjectName() == "Arrow")
//    {
//        // 当たった時の処理
//        KillMe();
//        target->KillMe();
//    }
//}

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

        if (abs(modifyDirection) < HalfViewAngle)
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

        if (distance < ViewDistance)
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

void Animal::MoveToTarget(GameObject* target, float moveSpeed)
{
    if (target != nullptr)
    {
        XMFLOAT3 targetPos = target->GetPosition();

        if (abs(targetPos.x - transform_.position_.x) < 2.0f &&
            abs(targetPos.z - transform_.position_.z) < 2.0f)
        {
            hasArrivedAtTarget_ = true;
        }
        else
        {
            hasArrivedAtTarget_ = false;
        }

        //目的地に到達していなければ移動する
        if (!hasArrivedAtTarget_)
        {
            XMVECTOR position = XMLoadFloat3(&transform_.position_);//XMVECTORへの読み

            float toDestinationRad = atan2(
                targetPos.x - transform_.position_.x,
                targetPos.z - transform_.position_.z
            );

            float toDestinationDeg = XMConvertToDegrees(toDestinationRad);
            transform_.rotate_.y = toDestinationDeg;

            XMMATRIX rotationMatrix = XMMatrixRotationRollPitchYaw(
                0,
                XMConvertToRadians(transform_.rotate_.y),
                0
            );

            XMVECTOR moveDirection = XMVector3TransformCoord(Front, rotationMatrix);
            position = position + moveSpeed * moveDirection;

            XMStoreFloat3(&transform_.position_, position);//ストア：書き込み
        }
    }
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

void Animal::ResetActionState()
{
    isWiting_ = false;
    isWalking_ = false;
    isEating_ = false;
    isFleeing_ = false;
    isMoving_ = false;
    isActionFinished_ = false;

    eatTimer_ = 0;
    idleTimer_ = 0;
    walkingTimer_ = 0;
}

float Animal::GetDistance(GameObject* target)
{
    XMFLOAT3 targetPos = target->GetPosition();

    float distance =
        (targetPos.x - transform_.position_.x) * (targetPos.x - transform_.position_.x) +
        (targetPos.z - transform_.position_.z) * (targetPos.z - transform_.position_.z);

    return distance;
}

GameObject* Animal::FindNearestVisibleTarget(vector<GameObject*> objectList)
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

    //プレイヤーとも判定する
    if (Animal::IsFindTarget(player_) && object != nullptr)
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
    else if (Animal::IsFindTarget(player_))
    {
        object = player_;
    }

    return object;
}

NodeStatus Animal::Die()
{
    isDead_ = true;
    return NodeStatus::Success;
}

NodeStatus Animal::IsDead()
{
    if (hp_ <= 0)
    {
        return NodeStatus::Success;
    }

    return NodeStatus::Failure;
}

NodeStatus Animal::IsHealthBelowHalf()
{
    if (hp_ / StartHp <= 0.5)
    {
        return NodeStatus::Success;
    }

    return NodeStatus::Failure;
}

NodeStatus Animal::HasFoundEnemy(GameObject* targetEnemy)
{
    targetEnemy_ = targetEnemy;
    if (targetEnemy_ != nullptr)
    {
        return NodeStatus::Success;
    }

    return NodeStatus::Failure;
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

NodeStatus Animal::IsTargetInEatRange(GameObject* targetFood)
{
    if (targetFood == nullptr) return NodeStatus::Failure;
    float distance = Animal::GetDistance(targetFood);

    if (distance <= EatDistance)
    {
        return NodeStatus::Success;
    }

    return NodeStatus::Failure;
}
