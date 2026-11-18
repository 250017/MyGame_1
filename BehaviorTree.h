#pragma once
#include <functional>
#include <vector>
#include <iostream>

using namespace std;




enum NodeStatus
{
	Success,
	Failure,
	Runnning
};

class BTNode
{
	public :
		virtual NodeStatus Tick();
		virtual ~BTNode();
};

vector <function<NodeStatus>> children_;

class Sequence
{
	for (int i = 0; i < children_.size(); i++)
	{

	}
};