#include "TestScene.h"
#include "Engine/Camera.h"
#include "Engine/Model.h"

namespace
{
	int hModel_;
	//カメラの初期位置
	const XMFLOAT3 CAMERA_INIT_POS = { 0.0f, 5.0f, -10.0f };
	//カメラの注視点
	const XMFLOAT3 CAMERA_INIT_TARGET = { 0.0f, 0.0f, 0.0f };
}


//コンストラクタ
TestScene::TestScene(GameObject * parent)
	: GameObject(parent, "TestScene")
{
}

//初期化
void TestScene::Initialize()
{
	hModel_ = Model::Load("Ground.fbx");
	Camera::SetPosition(CAMERA_INIT_POS);
	Camera::SetTarget(CAMERA_INIT_TARGET);
}

//更新
void TestScene::Update()
{
}

//描画
void TestScene::Draw()
{
	Model::Draw(hModel_);
}

//開放
void TestScene::Release()
{
}
