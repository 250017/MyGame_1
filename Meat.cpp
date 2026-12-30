#include "Meat.h"
#include "Engine/Model.h"

Meat::Meat(GameObject* pParent)
	:GameObject(pParent, "Meat", ObjectType::Food)
{
}

Meat::~Meat()
{
}

void Meat::Initialize()
{
	hModel_ = Model::Load("Meat.fbx");
	transform_.scale_ = XMFLOAT3{ 8.0f, 8.0f, 8.0f };
}

void Meat::Update()
{
}

void Meat::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Meat::Release()
{
}

void Meat::OnCollision(GameObject* pTarget)
{
}
