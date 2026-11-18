#include "Meat.h"
#include "Engine/Model.h"

Meat::Meat(GameObject* pParent)
{
}

Meat::~Meat()
{
}

void Meat::Initialize()
{
	hModel_ = Model::Load("Meat.fbx");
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
