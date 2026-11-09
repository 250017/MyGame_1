#include "Arrow.h"
#include "Engine/Model.h"
#include "Engine/Collider.h"
#include "Enemy.h"

namespace
{
	XMFLOAT3 move; //戻す用
}

Arrow::Arrow(GameObject* pParent)
	: GameObject(pParent, "Arrow"), hModel_(-1), move_({ 0.0f, 0.0f, 0.0f })
{
}

Arrow::~Arrow()
{}

void Arrow::Initialize()
{
	hModel_ = Model::Load("Arrow.fbx");
	assert(hModel_ >= 0);//モデルの読み込みに失敗していないか確認
	Collider* collider = new SphereCollider({ 0.0f, 0.0f, 0.0f }, 0.3f);
	AddCollider(collider);
	transform_.scale_ = XMFLOAT3(0.5f, 0.5f, 0.5f);
}

void Arrow::Update()
{
	XMVECTOR vPos = XMLoadFloat3(&transform_.position_);//ロード：読み込み
	XMVECTOR vMove = XMLoadFloat3(&move_);//ロード：読み込み
	vPos = vPos + vMove;//弾の進行方向に移動する
	XMStoreFloat3(&transform_.position_, vPos);//ストア：書き込み

	OnCollision(FindObject("Enemy"));
}

void Arrow::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Arrow::Release()
{}
