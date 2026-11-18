#include "Mushroom.h"
#include "Engine/Model.h"
#include "Engine/SphereCollider.h"

Mushroom::Mushroom(GameObject* pParent)
	:GameObject(pParent, "Mushroom")
{
}

Mushroom::~Mushroom()
{
}

void Mushroom::Initialize()
{
	hModel_ = Model::Load("Kinoko.fbx");
	MushroomHeight_ = 1.0f;
	Collider* collider = new SphereCollider({ 0.0f, MushroomHeight_, 0.0f }, 1.0f);
	AddCollider(collider);//コライダーに追加
}

void Mushroom::Update()
{
}

void Mushroom::Draw()
{
	Model::Draw(hModel_);
}

void Mushroom::Release()
{
}

void Mushroom::OnCollision(GameObject* pTarget)
{
	if (pTarget->GetObjectName() == "Bear")
	{
		// 当たった時の処理
		KillMe();
	}
}

