//#pragma once
//#include "Animal.h"
//#include "BehaviorTree.h"
//#include "Meat.h"
//
//
//class Bear :
//    public Animal
//{
//public:
//    Bear(GameObject* parent);
//    ~Bear();
//    void Initialize() override;
//    void Update() override;
//    void Draw() override;
//    void Release() override;
//    void OnCollision(GameObject* target) override;
//
//    NodeStatus Die();
//    NodeStatus Flee();
//    NodeStatus Chase();
//    NodeStatus Eat();
//    NodeStatus Wander();
//
//    NodeStatus IsDead();
//    NodeStatus IsHealthBelowHalf();
//    NodeStatus HasFoundEnemy(GameObject* targetEnemy);
//    NodeStatus HasFoundFood(GameObject* targetFood);
//    NodeStatus IsTargetInAttackRange(GameObject* targetAnimal);
//    NodeStatus IsTargetInEatRange(GameObject* targetFood);
//
//private:
//    XMFLOAT3 distinationPos_;
//
//    //selector
//    Selector* selector_ = new Selector();
//    //sequence
//    Sequence* sequence_ = new Sequence();
//
//    //セレクターのルート
//    Selector root_;
//    //死亡処理
//    Sequence deathSequence_;
//    //敵の発見と逃走処理
//    Sequence fleeSequence_;
//    Sequence chaseSequence_;
//    //回復条件と食事処理
//    Sequence eatSequence_;
//
//
//    //見つけたターゲット
//    GameObject* targetEnemy_;
//    GameObject* targetFood_;
//
//
//    Meat* meat;
//
//    int hModel_2;
//};
//
