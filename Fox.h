#pragma once
#include "Animal.h"

class Fox :
    public Animal
{
public:
    Fox(GameObject* pParent);
    ~Fox();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
    AnimalSettings GetSettings();

    //行動
    NodeStatus Attack();
    NodeStatus MoveToPlant();
    NodeStatus Eat();
    NodeStatus Idle();
    NodeStatus Wander();

    //条件
    NodeStatus CanAttackEnemy() override;
    NodeStatus CanChaseEnemy() override;
    NodeStatus CanFlee() override;

private:
    XMFLOAT3 distinationPos_;

    //selector
    Selector* selector_ = new Selector();
    //sequence
    Sequence* sequence_ = new Sequence();

    //セレクターのルート
    Selector root_;
    //攻撃処理
    Sequence attackSequence_;
    //敵を追う処理
    Sequence chaseEnemySequence_;
    //植物の発見とそこに向かう処理
    Sequence chasePlantSequence_;
    //回復条件と食事処理
    Sequence eatSequence_;

    Meat* meat;


    //アニメーションの番号
    int ANIM_ATTACK = 0;           // 攻撃
    int ANIM_DEATH = 1;            // 死亡
    int ANI_EAT = 2;              // 食事
    int ANIM_CHASE = 3;            // 追跡
    int ANIM_JUMP = 4;             // ジャンプ
    int ANIM_IDLE_1 = 5;           // 待機1
    int ANIM_IDLE_2 = 6;           // 待機2
    int ANIM_IDLE_3 = 7;           // 待機3
    int ANIM_HIT_RECOIL_LEFT = 8;  // 被弾して左にのけぞる
    int ANIM_HIT_RECOIL_RIGHT = 9; // 被弾して右にのけぞる
    int ANIM_JUMP_IN_PLACE = 10;   // その場でジャンプ
    int ANIM_WALK = 11;            // 歩行

};

