#include "Enemy.h"
#include "Engine/Model.h"
#include "Engine/SphereCollider.h"
#include "Ground.h"
#include <stdlib.h>
#include <time.h>
#include <math.h>

using namespace std;

namespace
{
	
}

Enemy::Enemy(GameObject* pParent, const std::string& name, ObjectType type)
	: GameObject(pParent, name, type)
{
}

Enemy::~Enemy()
{}

void Enemy::Initialize()
{	
	
	//transform_.position_ = XMFLOAT3(0.0f, 0.0f, 15.0f);
	//transform_.scale_ = XMFLOAT3(1.0f, 1.0f, 1.0f);
	//SphereCollider* collider = new SphereCollider({ 0.0f, 0.0f, 0.0f }, 1.0f);
	//AddCollider(collider)
	 
	//時刻で初期化
	srand((unsigned int)time(NULL));

	player = nullptr;
	player = static_cast<Player*>(FindObject("Player"));

	IsDead_ = false;
	canDelete_ = false;

	IsArriveTarget = false;
	IsMove = false;
}

void Enemy::Update()
{
}

void Enemy::Draw()
{
}

void Enemy::Release()
{}

//void Enemy::OnCollision(GameObject* pTarget)
//{
//	if (pTarget->GetObjectName() == "Arrow")
//	{
//		// 当たった時の処理
//		KillMe();
//		pTarget->KillMe();
//	}
//}

bool Enemy::IsFindTarget(GameObject* pTarget)
{
	if (pTarget != nullptr)
	{
		XMFLOAT3 pTargetPos = pTarget->GetPosition();
		float ToTarget = XMConvertToDegrees(atan2(pTargetPos.x - transform_.position_.x, pTargetPos.z - transform_.position_.z));
		float modifyDirection = ToTarget - transform_.rotate_.y;
		if (modifyDirection > 180.0f) modifyDirection = (modifyDirection - 360.0f);
		if (modifyDirection < -180.0f) modifyDirection = (modifyDirection + 360.0f);
		if (abs(modifyDirection) < halfViewAngle_)  return true;
		else return false;
	}
	else return false;
}

bool Enemy::IsTargetNearby(GameObject* pTarget)
{
	if (pTarget != nullptr)
	{
		XMFLOAT3 pTargetPos = pTarget->GetPosition();
		float distance = (pTargetPos.x - transform_.position_.x) * (pTargetPos.x - transform_.position_.x) +
			(pTargetPos.z - transform_.position_.z) * (pTargetPos.z - transform_.position_.z);
		if (distance < viewDistance_) return true;
		else return false;
	}
	else return false;
}

bool Enemy::IsDead()
{
	if (IsDead_) return true;
	return false;
}

void Enemy::CanDelete_()
{
	canDelete_ = true;
}

void Enemy::MoveToTarget(GameObject* pTarget, float moveSpeed)
{	
	if (pTarget != nullptr)
	{
		XMFLOAT3 pTargetPos = pTarget->GetPosition();
		if (abs(pTargetPos.x - transform_.position_.x) < 2.0f && abs(pTargetPos.z - transform_.position_.z) < 2.0f)
		{
			IsArriveTarget = true;
		}
		else IsArriveTarget = false;
		//目的地に到達していなければ移動する
		if (!IsArriveTarget)
		{
			XMVECTOR vPos = XMLoadFloat3(&transform_.position_);//XMVECTORへの読み
			float ToDestinationRad = atan2(pTargetPos.x - transform_.position_.x, pTargetPos.z - transform_.position_.z);
			float ToDestinationDeg = XMConvertToDegrees(ToDestinationRad);
			transform_.rotate_.y = ToDestinationDeg;
			XMMATRIX matRot = XMMatrixRotationRollPitchYaw(0, XMConvertToRadians(transform_.rotate_.y), 0);
			XMVECTOR vMove = XMVector3TransformCoord(vFront, matRot);
			vPos = vPos + moveSpeed * vMove;
			XMStoreFloat3(&transform_.position_, vPos);//ストア：書き込み
		}
	}
}

void Enemy::DisideDirection(GameObject* pTarget)
{
	if (pTarget != nullptr)
	{
		XMFLOAT3 pTargetPos = pTarget->GetPosition();	//対象の座標
		float Rad = atan2(pTargetPos.x - transform_.position_.x, pTargetPos.z - transform_.position_.z);	//対象への向き（ラジアン）
		float Deg = XMConvertToDegrees(Rad);	//対象への向き（度）
		transform_.rotate_.y = Deg;
	}
}

void Enemy::DisideEscapeDirection(GameObject* pTarget)
{
	if (pTarget != nullptr)
	{
		XMFLOAT3 pTargetPos = pTarget->GetPosition();	//対象の座標
		float Rad = atan2(pTargetPos.x - transform_.position_.x, pTargetPos.z - transform_.position_.z);	//対象への向き（ラジアン）
		float Deg = XMConvertToDegrees(Rad);	//対象への向き（度）
		transform_.rotate_.y = Deg + 180;
	}
}


void Enemy::DisideDirectionRandom()
{
	transform_.rotate_.y = rand() % 360 - 180;
}

void Enemy::Move(float moveSpeed)
{
	XMVECTOR vPos = XMLoadFloat3(&transform_.position_);//XMVECTORへの読み
	XMMATRIX matRot = XMMatrixRotationRollPitchYaw(0, XMConvertToRadians(transform_.rotate_.y), 0);
	XMVECTOR vMove = XMVector3TransformCoord(vFront, matRot);
	vPos = vPos + moveSpeed * vMove;
	XMStoreFloat3(&transform_.position_, vPos);
}

void Enemy::SnapToGround(float height)
{
	//地面との当たり判定
	//レイキャストして、浮いてたら、地面まで落とす
	RayCastData data;
	data.start = transform_.position_;
	data.start.y = data.start.y + height;//自分の足元より高い位置から
	data.dir = { 0, -1, 0 }; //真下にレイを飛ばす

	Ground* pGround = (Ground*)FindObject("Ground");//groundオブジェクトを探す

	int hGroundModel = pGround->GetModelHandle();//groundオブジェクトのモデルのハンドルを得る
	Model::RayCast(hGroundModel, &data);//

	if (data.hit == true)
	{
		transform_.position_.y = transform_.position_.y + (height - data.dist);
		//レイの発射位置から、地面までの距離を引く
	}
}

GameObject* Enemy::FindNearestVisibleTarget(vector<GameObject*> objectList)
{
	vector<GameObject*> viewObjectList = {};//まず見えているオブジェクトをまとめる
	GameObject* object = nullptr; 
	if (objectList.empty()) return nullptr;
	for (int i = 0; i < objectList.size(); i++)
	{
		if (objectList[i] == this) break;
		//見えている時だけ追加
		if (Enemy::IsFindTarget(objectList[i]))
			viewObjectList.push_back(objectList[i]);
		//見えていない時は何もしない
	}
	//見えているオブジェクトの中で自分から一番距離が近いものを見つける
	if (viewObjectList.empty()) return nullptr;
	object = viewObjectList[0];//とりあえず一番最初を入れておく
	if (object != nullptr)
	{
		for (int i = 1; i < viewObjectList.size(); i++)
		{
			XMFLOAT3 pos_1 = object->GetPosition();
			XMFLOAT3 pos_2 = viewObjectList[i]->GetPosition();
			float distance_1 = (pos_1.x - transform_.position_.x) * (pos_1.x - transform_.position_.x)
				+ (pos_1.z - transform_.position_.z) * (pos_1.z - transform_.position_.z);
			float distance_2 = (pos_2.x - transform_.position_.x) * (pos_2.x - transform_.position_.x)
				+ (pos_2.z - transform_.position_.z) * (pos_2.z - transform_.position_.z);
			if (distance_1 > distance_2) object = viewObjectList[i];
		}
	}

	return object;
}
