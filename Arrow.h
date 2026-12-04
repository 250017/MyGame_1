#pragma once
#pragma once
#include "Engine/GameObject.h"


class Arrow : public GameObject
{
public:
	Arrow(GameObject* pParent);
	~Arrow();
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;

	void SetMoveVector(XMFLOAT3 move) { move_ = move; }
private:
	float timer_;
	int hModel_;
	Transform arrowTransform;
	XMFLOAT3 move_;

	bool canMove_;
};