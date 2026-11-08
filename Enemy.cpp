#include "Enemy.h"
#include "Engine/Model.h"

Enemy::Enemy(GameObject* pParent)
{}

Enemy::~Enemy()
{}

void Enemy::Initialize()
{	
	hModel_ = Model::Load("Enemy.fbx");
	enemyTransform.position_ = XMFLOAT3(0.0f, 0.0f, 5.0f);
	enemyTransform.scale_ = XMFLOAT3(1.0f, 1.0f, 1.0f);

}

void Enemy::Update()
{}

void Enemy::Draw()
{
	Model::SetTransform(hModel_, enemyTransform);
	Model::Draw(hModel_);
}

void Enemy::Release()
{}
