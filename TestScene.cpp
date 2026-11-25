#include "TestScene.h"
#include "Engine/Camera.h"
#include "Engine/Model.h"
#include "Player.h"
#include "Bear.h"
#include "Arrow.h"
#include "Ground.h"
#include "Mushroom.h"
#include "Rabbit.h"
#include "ObjectList.h"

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
	//時刻で初期化
	srand((unsigned int)time(NULL));
	Instantiate<Player>(this);
	//ObjectList::AddAnimal(Instantiate<Bear>(this));
	Instantiate<Ground>(this);
	ObjectList::AddFood(Instantiate<Mushroom>(this));
	ObjectList::AddAnimal(Instantiate<Rabbit>(this));
	ObjectList::AddAnimal(Instantiate<Rabbit>(this));
	ObjectList::AddAnimal(Instantiate<Rabbit>(this));
	
	hModel_ = Model::Load("Tree/Trees.fbx");
}

//更新
void TestScene::Update()
{
	
}

//描画
void TestScene::Draw()
{
	Model::Draw(hModel_, 1);
	
}

//開放
void TestScene::Release()
{
}

