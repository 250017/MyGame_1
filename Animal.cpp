#include "Animal.h"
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

Animal::Animal(GameObject* pParent, const std::string& name, ObjectType type)
	: GameObject(pParent, name, type)
{
}

Animal::~Animal()
{}

void Animal::Initialize()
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

void Animal::Update()
{
}

void Animal::Draw()
{
}

void Animal::Release()
{}

//void Animal::OnCollision(GameObject* pTarget)
//{
//	if (pTarget->GetObjectName() == "Arrow")
//	{
//		// 当たった時の処理
//		KillMe();
//		pTarget->KillMe();
//	}
//}

bool Animal::IsFindTarget(GameObject* pTarget)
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

bool Animal::IsTargetNearby(GameObject* pTarget)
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

bool Animal::IsDead()
{
	if (IsDead_) return true;
	return false;
}

void Animal::CanDelete_()
{
	canDelete_ = true;
}

void Animal::MoveToTarget(GameObject* pTarget, float moveSpeed)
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

void Animal::DisideDirection(GameObject* pTarget)
{
	if (pTarget != nullptr)
	{
		XMFLOAT3 pTargetPos = pTarget->GetPosition();	//対象の座標
		float Rad = atan2(pTargetPos.x - transform_.position_.x, pTargetPos.z - transform_.position_.z);	//対象への向き（ラジアン）
		float Deg = XMConvertToDegrees(Rad);	//対象への向き（度）
		transform_.rotate_.y = Deg;
	}
}

void Animal::DisideEscapeDirection(GameObject* pTarget)
{
	if (pTarget != nullptr)
	{
		XMFLOAT3 pTargetPos = pTarget->GetPosition();	//対象の座標
		float Rad = atan2(pTargetPos.x - transform_.position_.x, pTargetPos.z - transform_.position_.z);	//対象への向き（ラジアン）
		float Deg = XMConvertToDegrees(Rad);	//対象への向き（度）
		transform_.rotate_.y = Deg + 180;
	}
}


void Animal::DisideDirectionRandom()
{
	transform_.rotate_.y = rand() % 360 - 180;
}

void Animal::Move(float moveSpeed)
{
	XMVECTOR vPos = XMLoadFloat3(&transform_.position_);//XMVECTORへの読み
	XMMATRIX matRot = XMMatrixRotationRollPitchYaw(0, XMConvertToRadians(transform_.rotate_.y), 0);
	XMVECTOR vMove = XMVector3TransformCoord(vFront, matRot);
	vPos = vPos + moveSpeed * vMove;
	XMStoreFloat3(&transform_.position_, vPos);
}

void Animal::SnapToGround(float height)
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

float Animal::GetDistance(GameObject* pTarget)
{
	XMFLOAT3 targetPos = pTarget->GetPosition();
	float distance = (targetPos.x - transform_.position_.x) * (targetPos.x - transform_.position_.x)
		+ (targetPos.z - transform_.position_.z) * (targetPos.z - transform_.position_.z);
	return distance;
}

GameObject* Animal::FindNearestVisibleTarget(vector<GameObject*> objectList)
{
	vector<GameObject*> viewObjectList = {};//まず見えているオブジェクトをまとめる
	GameObject* object = nullptr; 
	if (!objectList.empty())
	{
		for (int i = 0; i < objectList.size(); i++)
		{
			if (objectList[i] == this) break;
			//見えている時だけ追加
			if (Animal::IsFindTarget(objectList[i]))
				viewObjectList.push_back(objectList[i]);
			//見えていない時は何もしない
		}
	}
	//見えているオブジェクトの中で自分から一番距離が近いものを見つける
	if (!viewObjectList.empty())
	{
		object = viewObjectList[0];//とりあえず一番最初を入れておく
		for (int i = 1; i < viewObjectList.size(); i++)
		{
			float distance_1 = Animal::GetDistance(object);//自分自身から比べるほうへの距離
			float distance_2 = Animal::GetDistance(viewObjectList[i]);	//自分自身から比べるほうへの距離
			if (distance_1 > distance_2) object = viewObjectList[i];	//近いほうを基準にする
		}
	}

	//プレイヤーとも判定する
	if (Animal::IsFindTarget(player) && object != nullptr)
	{
		XMFLOAT3 pPos = player->GetPosition();	//プレイヤーの座標
		XMFLOAT3 aPos = object->GetPosition();	//動物の座標
		float distance_p = Animal::GetDistance(player);	//自分自身からプレイヤーへの距離
		float distance_a = Animal::GetDistance(object);	//自分自身から一番近い動物への距離
		if (distance_p < distance_a) object = player;	//プレイヤーと動物の距離を比べて近いほうをオブジェクトに入れる
	}
	else if (Animal::IsFindTarget(player))

	return object;
}
