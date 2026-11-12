#include "Mushroom.h"
#include "Engine/Model.h"

Mushroom::Mushroom(GameObject* pParent)
{
}

Mushroom::~Mushroom()
{
}

void Mushroom::Initialize()
{
	hModel_ = Model::Load("Kinoko.fbx");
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
