#pragma once
#pragma once
#include "Engine/GameObject.h"


class Enemy : public GameObject
{
public:
	Enemy(GameObject* pParent);
	~Enemy();
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;
	void OnCollision(GameObject* pTarget) override;
	bool IsFindPlayer();
private:
	void Move();
	int hModel_;

	//移動関係
	float moveSpeed_;

	const XMVECTOR vFront = { 0, 0, 1, 0 };//前ベクトル

	bool IsArriveDistination;
	bool IsMove;

};