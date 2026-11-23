#pragma once
#pragma once
#include "Engine/GameObject.h"
#include "Player.h"
#include <string>
#include <vector>

using namespace std;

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

	//受け取ったリストを調査して視界に入っている一番距離が近いオブジェクトのポインタを返す
	GameObject* FindNearestVisibleTarget(vector<GameObject*> objectList);

	float timer_;
	float startHP;
	float HP;
	bool DisidedDirection_;

	bool IsDead_; //死んでいるか
	bool canDelete_; //消せるか

	float halfViewAngle_; //視野角の半分
	float viewDistance_; //見える距離
	float atackDixtance_; //攻撃出来る距離
private:
	const XMVECTOR vFront = { 0, 0, 1, 0 };//前ベクトル

	Player* player;

	
	bool IsArriveTarget;
	bool IsMove;

};