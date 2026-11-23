#include "ObjectList.h"

vector<GameObject*> ObjectList::animals_;
vector<GameObject*> ObjectList::plants_;
vector<GameObject*> ObjectList::foods_;

void ObjectList::AddAnimal(GameObject* obj)
{
	if (obj != nullptr)
		animals_.push_back(obj);
}

void ObjectList::AddPlant(GameObject* obj)
{
	if (obj != nullptr)
		plants_.push_back(obj);
}

void ObjectList::AddFood(GameObject* obj)
{
	if (obj != nullptr)
		foods_.push_back(obj);
}
