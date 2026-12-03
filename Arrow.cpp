#include "Arrow.h"
#include "Engine/Model.h"
#include "Engine/Collider.h"
#include "Bear.h"
#include "Engine/Input.h"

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

	timer_ = 0.0f;
	canMove_ = false;
}

void Arrow::Update()
{
	timer_ += 1.0f / 60.0f;
	if (timer_ > 0.6f) transform_.position_.y -= 0.1f;
	XMVECTOR vPos = XMLoadFloat3(&transform_.position_);//ロード：読み込み
	XMVECTOR vMove = XMLoadFloat3(&move_);//ロード：読み込み

	//キーを離したら矢を進ませる
	if (Input::IsKeyUp(DIK_SPACE)) canMove_ = true;
	if (canMove_) 
	{
		vPos = XMVectorAdd(vPos, vMove);
		XMStoreFloat3(&transform_.position_, vPos);//ストア：書き込み
	}
	

	OnCollision(FindObject("Bear"));

	if (timer_ > 5.0f) KillMe();
}

void Arrow::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Arrow::Release()
{}
