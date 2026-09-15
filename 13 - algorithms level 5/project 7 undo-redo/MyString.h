#pragma once
#include<iostream>
#include"MyStack.h"
using namespace std;

class MyString
{
	string value;
	MyStack<string> undoStack;
	MyStack<string> redoStack;

public:
	
	__declspec(property(put = SetValue, get = GetValue)) string Value;

	void SetValue(string value) {
		undoStack.Push(this->value);

		this->value = value;
	}

	string GetValue() {
		return value;
	}

	


	void Undo() {
		if (undoStack.Size() == 0)
			return;

		redoStack.Push(this->Value);
		this->value = undoStack.Top();
		undoStack.Pop();
	}

	void Redo() {
		if (redoStack.Size() == 0)
			return;
		undoStack.Push(this->value);
		this->value = redoStack.Top();
		redoStack.Pop();
	}
};

