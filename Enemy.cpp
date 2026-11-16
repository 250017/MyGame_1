#include "Enemy.h"
#include "Engine/Model.h"
#include "Engine/SphereCollider.h"
#include "Ground.h"
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "Player.h"

using namespace std;

namespace
{
	Player* player(nullptr);
}

Enemy::Enemy(GameObject* pParent)
{}

Enemy::~Enemy()
{}

void Enemy::Initialize()
{	
	
	//transform_.position_ = XMFLOAT3(0.0f, 0.0f, 15.0f);
	//transform_.scale_ = XMFLOAT3(1.0f, 1.0f, 1.0f);
	//SphereCollider* collider = new SphereCollider({ 0.0f, 0.0f, 0.0f }, 1.0f);
	//AddCollider(collider);

	IsArriveDistination = false;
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

bool Enemy::IsFindPlayer()
{
	player = static_cast<Player*>(FindObject("Player"));
	if (player != nullptr)
	{
		XMFLOAT3 playerPos = player->GetPosition();
		float ToPlayer = XMConvertToDegrees(atan2(playerPos.x - transform_.position_.x, playerPos.z - transform_.position_.z));
		if (abs(ToPlayer) < 90.0f)  return true;
		else return false;
	}
	else return false;
}

void Enemy::Move(XMFLOAT3 distinationPos, float moveSpeed)
{	

	if (abs(distinationPos.x - transform_.position_.x) < 2.0f && abs(distinationPos.z - transform_.position_.z) < 2.0f)
	{
		IsArriveDistination = true;
	}
	else IsArriveDistination = false;
	//目的地に到達していなければ移動する
	if (!IsArriveDistination)
	{
		XMVECTOR vPos = XMLoadFloat3(&transform_.position_);//XMVECTORへの読み
		float ToDestinationRad = atan2(distinationPos.x - transform_.position_.x, distinationPos.z - transform_.position_.z);
		float ToDestinationDeg = XMConvertToDegrees(ToDestinationRad);
		transform_.rotate_.y = ToDestinationDeg;
		XMMATRIX matRot = XMMatrixRotationRollPitchYaw(0, XMConvertToRadians(transform_.rotate_.y), 0);
		XMVECTOR vMove = XMVector3TransformCoord(vFront, matRot);
		vPos = vPos + moveSpeed * vMove;
		XMStoreFloat3(&transform_.position_, vPos);//ストア：書き込み
	}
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
