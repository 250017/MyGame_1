#pragma once
#pragma once
#include "Engine/GameObject.h"


class Arrow : public GameObject
{
public:
	Arrow(GameObject* pParent, XMFLOAT3 pos);
	~Arrow();
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;
private:
	int hModel_;
	Transform arrowTransform;
};