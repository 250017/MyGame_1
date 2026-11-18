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

class Sequence : public BTNode
{

	vector <function<NodeStatus>> children_;

	NodeStatus Tick() override
	{
		for (int i = 0; i < children_.size(); i++)
		{
			auto&chiled = children_[i];
			//NodeStatus status = children_->Tick();
		}
	}
	
};