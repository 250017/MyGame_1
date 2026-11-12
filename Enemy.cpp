#include "Enemy.h"
#include "Engine/Model.h"
#include "Engine/SphereCollider.h"
#include "Ground.h"
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <DirectXMath.h>
#include "Player.h"

using namespace std;

namespace
{
	XMFLOAT3 destinationPoint;//目的地の座標
	Player* player(nullptr);
}

Enemy::Enemy(GameObject* pParent)
{}

Enemy::~Enemy()
{}

void Enemy::Initialize()
{	
	//自国で初期化
	srand((unsigned int)time(NULL));

	player = static_cast<Player*>(FindObject("Player"));

	hModel_ = Model::Load("Enemy.fbx");
	transform_.position_ = XMFLOAT3(0.0f, 0.0f, 15.0f);
	transform_.scale_ = XMFLOAT3(1.0f, 1.0f, 1.0f);
	SphereCollider* collider = new SphereCollider({ 0.0f, 0.0f, 0.0f }, 1.0f);
	AddCollider(collider);

	IsArriveDistination = false;
	IsMove = false;
	moveSpeed_ = 0.1f;
}

void Enemy::Update()
{
	//地面との当たり判定
	//レイキャストして、浮いてたら、地面まで落とす
	RayCastData data;
	data.start = transform_.position_;
	data.start.y = data.start.y + 1.0f;//自分の足元より高い位置から
	data.dir = { 0, -1, 0 }; //真下にレイを飛ばす

	Ground* pGround = (Ground*)FindObject("Ground");//groundオブジェクトを探す

	int hGroundModel = pGround->GetModelHandle();//groundオブジェクトのモデルのハンドルを得る
	Model::RayCast(hGroundModel, &data);//

	if (data.hit == true)
	{
		transform_.position_.y = transform_.position_.y + (1.5f - data.dist);
		//レイの発射位置から、地面までの距離を引く
	}

	//移動処理
	Enemy::Move();
}

void Enemy::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Enemy::Release()
{}

void Enemy::OnCollision(GameObject* pTarget)
{
	if (pTarget->GetObjectName() == "Arrow")
	{
		// 当たった時の処理
		KillMe();
		pTarget->KillMe();
	}
}

bool Enemy::IsFindPlayer()
{
	XMFLOAT3 playerPos = player->GetPosition();
	float ToPlayer = XMConvertToDegrees(atan2(playerPos.x - transform_.position_.x, playerPos.z - transform_.position_.z));
	if (abs(ToPlayer) < 90.0f)  return true;
	else return false;
}

void Enemy::Move()
{

	//とりあえず座標はランダム
	if (!IsMove)
	{
		destinationPoint = { transform_.position_.x + (rand() % 50 - 25), transform_.position_.y, transform_.position_.z + (rand() % 50 - 25) };
		IsMove = true;
		IsArriveDistination = false;
	}
	if (Enemy::IsFindPlayer())destinationPoint = player->GetPosition();
	

	if (abs(destinationPoint.x - transform_.position_.x) < 2.0f && abs(destinationPoint.z - transform_.position_.z) < 2.0f) 
	{
		IsArriveDistination = true;
		IsMove = false;
	}
	if (!IsArriveDistination)
	{
		XMVECTOR vPos = XMLoadFloat3(&transform_.position_);//XMVECTORへの読み
		float ToDestinationRad = atan2(destinationPoint.x - transform_.position_.x, destinationPoint.z - transform_.position_.z);
		float ToDestinationDeg = XMConvertToDegrees(ToDestinationRad);
		transform_.rotate_.y = ToDestinationDeg;
		XMMATRIX matRot = XMMatrixRotationRollPitchYaw(0, XMConvertToRadians(transform_.rotate_.y), 0);
		XMVECTOR vMove = XMVector3TransformCoord(vFront, matRot);
		vPos = vPos + moveSpeed_ * vMove;
		XMStoreFloat3(&transform_.position_, vPos);//ストア：書き込み
	}
}