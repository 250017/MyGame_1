#include "ObjectList.h"

void ObjectList::AddAnimal(GameObject* obj)
{
	if (obj != nullptr && obj)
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
