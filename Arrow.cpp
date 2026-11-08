#include "Arrow.h"
#include "Engine/Model.h"

Arrow::Arrow(GameObject* pParent, XMFLOAT3 pos)
{
	arrowTransform.position_ = pos;
}

Arrow::~Arrow()
{}

void Arrow::Initialize()
{
	hModel_ = Model::Load("Bullet.fbx");
	//arrowTransform.position_ = XMFLOAT3(0.0f, 0.0f, 0.0f);
	arrowTransform.scale_ = XMFLOAT3(1.0f, 1.0f, 1.0f);
}

void Arrow::Update()
{
	arrowTransform.position_.z += 0.1f;
}

void Arrow::Draw()
{
	Model::SetTransform(hModel_, arrowTransform);
	Model::Draw(hModel_);
}

void Arrow::Release()
{}
