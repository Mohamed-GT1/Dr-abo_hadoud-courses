#pragma once
#include<iostream>
#include"MyQueue.h"

using namespace std;
template <class t>
class MyStack : public MyQueue<t>
{
public:
	

	void Pop() {
		MyQueue<t>::linkedList.DeleteLastNode();
	}


	t Top() {
		return MyQueue<t>::Back();
	}

	t Bottom() {
		return MyQueue<t>::Front();
	}

	void InsertAtBottom(t value) {
		MyQueue<t>::InsertAtFront(value);
	}

	void InsertAtTop(t value) {
		MyQueue<t>::InsertAtBack(value);
	}

	

};

