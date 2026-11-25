#pragma once
#include "Animal.h"
#include "BehaviorTree.h"

class Rabbit :
    public Animal
{
public:
    Rabbit(GameObject* pParent);
    ~Rabbit();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
    void OnCollision(GameObject* pTarget) override;

    NodeStatus Die();
    NodeStatus Flee();
    NodeStatus Eat();
    NodeStatus Wander();

    NodeStatus IsDead();
    NodeStatus IsHealthBelowHalf();
    NodeStatus HasFoundAnimal(GameObject* pTarget_Animal);
    NodeStatus HasFoundFood(GameObject* pTarget_Food);
    NodeStatus IsTargetInAttackRange(GameObject* pTarget_Animal);

private:
    int hModel_;
    float moveSpeed_;
    float RabbitHeight_;
    bool findPlayer_;
    bool nearPlayer_;
    bool nearBear_;
    bool findBear_;

    XMFLOAT3 distinationPos_;
    const XMVECTOR vFront = { 0, 0, 1, 0 };//前ベクトル



    bool IsArriveDistination;
    bool IsMove;

    //selector
    Selector* selector_ = new Selector();
    //sequence
    Sequence* sequence_ = new Sequence();

    //セレクターのルート
    Selector root_;
    //死亡処理
    Sequence dethSequence_;
    //敵の発見と逃走処理
    Sequence fleeSequence_;
    //回復条件と食事処理
    Sequence eatSuquence_;


    //見つけたターゲット
    GameObject* pTargetAnimal_;
    GameObject* pTargetFood_;


};

