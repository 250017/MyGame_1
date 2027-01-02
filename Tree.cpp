#include "Tree.h"
#include "Engine/Model.h"

Tree::Tree(GameObject* parent)
{}

Tree::~Tree()
{}

void Tree::Initialize()
{
	hModel_ = Model::Load("Tree/BirchTree_1.fbx");
	transform_.position_ = XMFLOAT3(0.0f, 0.0f, 0.0f);
	transform_.rotate_ = XMFLOAT3(270.0f, 0.0f, 00.0f);
	transform_.scale_ = XMFLOAT3(20.0f, 20.0f, 20.0f);
}

void Tree::Update()
{}

void Tree::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Tree::Release()
{}
