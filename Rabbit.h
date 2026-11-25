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
    NodeStatus HasFoundEnemy(GameObject* pTarget_Enmey);
    NodeStatus HasFoundFood(GameObject* pTarget_Food);
    NodeStatus IsTargetInAttackRange(GameObject* pTarget_Animal);

private:
    XMFLOAT3 distinationPos_;

    //selector
    Selector* selector_ = new Selector();
    //sequence
    Sequence* sequence_ = new Sequence();

    //セレクターのルート
    Selector root_;
    //死亡処理
    Sequence deathSequence_;
    //敵の発見と逃走処理
    Sequence fleeSequence_;
    //回復条件と食事処理
    Sequence eatSequence_;


    //見つけたターゲット
    GameObject* targetEnemy_;
    GameObject* targetFood_;


};

