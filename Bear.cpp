//#include "Bear.h"
//#include "Engine/Model.h"
//#include <DirectXMath.h>
//#include "Player.h"
//#include "Rabbit.h"
//#include "Engine/Debug.h"
//
//
//
//Bear::Bear(GameObject* pParent) 
//	: Animal(pParent, "Bear", ObjectType::Animal)
//{
//}
//
//Bear::~Bear()
//{
//}
//
//void Bear::Initialize()
//{
//	Animal::Initialize();
//	transform_.position_ = { static_cast<float>(rand() % 50 - 25), 0, static_cast<float>(rand() % 50 - 25) };
//	hModel_1 = Model::Load("Bear_1.fbx");
//	hModel_2 = Model::Load("Bear_2.fbx");
//	moveSpeed_ = 0.2f;
//	bearHeight_ = 2.0f;
//	IsArriveDistination = false;
//	IsMove = false;
//	distinationPos_ = XMFLOAT3(0.0f, 0.0f, 0.0f);
//	findPlayer_ = false;
//	findRabbit_ = false;
//	nearPlayer_ = false;
//	nearRabbit_ = false;
//
//	timer_ = 0;
//	DisidedDirection_ = false;
//
//	HP = 100;
//
//	Collider* collider = new SphereCollider({ 0.0f, bearHeight_, 0.0f }, 1.8f);
//	AddCollider(collider);//コライダーに追加
//
//}
//
//void Bear::Update()
//{
//	timer_++;
//	if (FindObject("Player"))
//	{
//		if (Animal::IsFindTarget(FindObject("Player"))) findPlayer_ = true;
//		else findPlayer_ = false;
//		if (Animal::IsTargetNearby(FindObject("Player"))) nearPlayer_ = true;
//		else nearPlayer_ = false;
//	}
//	if (FindObject("Mushroom"))
//	{
//		if (Animal::IsFindTarget(FindObject("Mushroom"))) findMushroom_ = true;
//		else findMushroom_ = false;
//		if (Animal::IsTargetNearby(FindObject("Mushroom"))) nearMushroom_ = true;
//		else nearMushroom_ = false;
//	}
//	if (Animal::IsFindTarget(FindObject("Rabbit"))) findRabbit_ = true;
//	else findRabbit_ = false;
//	if (Animal::IsTargetNearby(FindObject("Rabbit"))) nearRabbit_ = true;
//	else nearRabbit_ = false;
//	Debug::Log(findRabbit_, true);
//	Debug::Log(nearRabbit_, true);
//	Debug::Log(nearPlayer_, true);
//	if (findMushroom_ && nearMushroom_ && HP <= 50)
//	{
//		Animal::MoveToTarget(FindObject("Mushroom"), moveSpeed_);
//	}
//	else if (findRabbit_ && nearRabbit_)
//	{
//		Animal::MoveToTarget(FindObject("Rabbit"), moveSpeed_);
//	}
//	else if (findPlayer_ && nearPlayer_)
//	{
//		Animal::MoveToTarget(FindObject("Player"), moveSpeed_);
//	}
//	else
//	{	
//		if (timer_ / 60 < 2)
//		{
//			DisidedDirection_ = false;
//		}
//		else if (timer_ / 60 < 8)
//		{
//			if (!DisidedDirection_)
//			{
//				Animal::DisideDirectionRandom();
//				DisidedDirection_ = true;
//			}
//			Animal::Move(moveSpeed_);
//		}
//		else timer_ = 0;
//
//	}
//	if (HP <= 0) KillMe();
//	Animal::SnapToGround(bearHeight_);
//}
//
//void Bear::Draw()
//{
//	Model::SetTransform(hModel_1, transform_);
//	Model::SetTransform(hModel_2, transform_);
//	if (HP > 50) Model::Draw(hModel_1);
//	else Model::Draw(hModel_2);
//	CollisionDraw();
//}
//
//void Bear::Release()
//{
//}
//
//void Bear::OnCollision(GameObject* pTarget)
//{
//	if (pTarget->GetObjectName() == "Arrow")
//	{
//		// 当たった時の処理
//		HP = HP - 50;
//		pTarget->KillMe();
//	}
//	if (pTarget->GetObjectName() == "Mushroom")
//	{
//		// 当たった時の処理
//		HP = HP + 50;
//		pTarget->KillMe();
//	}
//}
//
