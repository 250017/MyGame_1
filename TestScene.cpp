#include "TestScene.h"
#include "Engine/Camera.h"
#include "Engine/Model.h"
#include "Player.h"
#include "Bear.h"
#include "Arrow.h"
#include "Ground.h"
#include "Grass.h"
#include "Rabbit.h"
#include "ObjectList.h"
#include "Engine/Input.h"
#include "Deer.h"
#include "Fox.h"
#include "Meat.h"

namespace
{
	int hModel_;
	//カメラの初期位置
	const XMFLOAT3 CAMERA_INIT_POS = { 0.0f, 5.0f, -10.0f };
	//カメラの注視点
	const XMFLOAT3 CAMERA_INIT_TARGET = { 0.0f, 0.0f, 0.0f };

	float timer = 0;

	GameObject* bear;
	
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
	Instantiate<Ground>(this);
//	ObjectList::AddList(Instantiate<Deer>(this));
//	ObjectList::AddList(Instantiate<Deer>(this));
	ObjectList::AddList(Instantiate<Fox>(this));
	ObjectList::AddList(Instantiate<Fox>(this));
	ObjectList::AddList(Instantiate<Meat>(this));
	for (int i = 0; i < 5; i++) ObjectList::AddList(Instantiate<Grass>(this));
	//ObjectList::AddAnimal(Instantiate<Rabbit>(this));

	//ObjectList::AddAnimal(Instantiate<Bear>(this));
	
	hModel_ = Model::Load("Tree/Trees.fbx");
}

//更新
void TestScene::Update()
{
	timer++;
	if (timer > 600)
	{
		//ObjectList::AddPlant(Instantiate<Grass>(this));
	//	ObjectList::AddAnimal(Instantiate<Rabbit>(this));
		timer = 0;
	}
	//if (Input::IsKeyDown(DIK_T))
	//{
	//	bear = Instantiate<Bear>(this);
	//	ObjectList::AddAnimal(bear);
	//}
	//if (Input::IsKeyDown(DIK_Y))
	//{
	//	ObjectList::RemoveObject(bear);
	//	bear->KillMe();
	//}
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

