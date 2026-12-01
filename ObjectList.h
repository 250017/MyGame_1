#pragma once
#include "Engine/GameObject.h"
#include <vector>

using namespace std;


//ゲームオブジェクトをリストにまとめて持っておくクラス
class ObjectList
{
public:

	//リストを渡す
	static vector<GameObject*> GetAnimals() { return animals_; }
	static vector<GameObject*> GetPlants() { return plants_; }
	static vector<GameObject*> GetFoods() { return foods_; }


	//種類に分けて追加
	static void AddAnimal(GameObject* obj);
	static void AddPlant(GameObject* obj);
	static void AddFood(GameObject* obj);

	static void RemoveObject(GameObject* obj);

private:
	static vector<GameObject*> animals_;
	static vector<GameObject*> plants_;
	static vector<GameObject*> foods_;
};


