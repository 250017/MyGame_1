#pragma once
#pragma once
#include "Engine/GameObject.h"
#include "Player.h"
#include <string>


class Enemy : public GameObject
{
public:
	Enemy(GameObject* parent, const std::string& name, ObjectType type);;
	~Enemy();
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;
	bool IsFindTarget(GameObject* pTarget);
	bool IsTargetNearby(GameObject* pTarget);
	bool IsDead();
	void CanDelete_();//消せるようにする
protected:
	void MoveToTarget(GameObject* pTarget, float moveSpeed); //対象まで移動する関数
	void DisideDirection(GameObject* pTarget);	//目的のオブジェクトへの方向を決定
	void DisideEscapeDirection(GameObject*pTarget);
	void DisideDirectionRandom();	//ランダムに方向を設定
	void Move(float moveSpeed);
	void SnapToGround(float height);

	float timer_;
	int HP;
	bool DisidedDirection_;

	bool IsDead_; //死んでいるか
	bool canDelete_; //消せるか
private:
	const XMVECTOR vFront = { 0, 0, 1, 0 };//前ベクトル

	Player* player;

	
	bool IsArriveTarget;
	bool IsMove;

};