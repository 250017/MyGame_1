#include "Enemy.h"
#include "Engine/Model.h"
#include "Engine/SphereCollider.h"
#include "Ground.h"

Enemy::Enemy(GameObject* pParent)
{}

Enemy::~Enemy()
{}

void Enemy::Initialize()
{	
	hModel_ = Model::Load("Enemy.fbx");
	enemyTransform.position_ = XMFLOAT3(0.0f, 0.0f, 5.0f);
	enemyTransform.scale_ = XMFLOAT3(1.0f, 1.0f, 1.0f);
	SphereCollider* collider = new SphereCollider({ 0.0f, 0.0f, 0.0f }, 1.0f);
	AddCollider(collider);
}

void Enemy::Update()
{
	//地面との当たり判定
	RayCastData data;
	data.start = transform_.position_;
	data.start.y = 0.0f;//地面は
	data.dir = { 0, -1, 0 }; //真下にレイを飛ばす

	Ground* pGround = (Ground*)FindObject("Ground");//groundオブジェクトを探す

	int hGroundModel = pGround->GetModelHandle();//groundオブジェクトのモデルのハンドルを得る
	Model::RayCast(hGroundModel, &data);//

	if (data.hit == true)
	{
		transform_.position_.y = 0 - data.dist;
		//レイの発射位置から、地面までの距離を引く
	}
}

void Enemy::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
	CollisionDraw();
}

void Enemy::Release()
{}

void Enemy::OnCollision(GameObject* pTarget)
{
	if (pTarget->GetObjectName() == "Arrow")
	{
		// 当たった時の処理
		KillMe();
	}
}
