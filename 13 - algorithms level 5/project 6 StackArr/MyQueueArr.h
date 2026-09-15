#pragma once
#include<iostream>
#include"MyDynamicArray.h"

using namespace std;

template<class t>
class MyQueueArr
{
	private:
		MyDynamicArray<t> dynamicArr;

	public:

		void Push(t value) {
			dynamicArr.InsertAtEnd(value);
		}

		void Pop() {
			dynamicArr.DeleteFirstItem();
		}

		void Print() {
			dynamicArr.Print();
		}

		int Size() {
			return dynamicArr.Size();
		}

		t Front() {
			return dynamicArr.GetItem(0);
		}

		t Back() {
			return dynamicArr.GetItem(Size() - 1);
		}

		t GetItemOfIndex(int index) {
			return dynamicArr.GetItem(index);
		}

		void Reverse() {
			dynamicArr.Reverse();
		}

		void UpdateItemOfIndex(int index, t value) {
			dynamicArr.SetItem(index, value);
		}

		void InsertAfter(int index, t value) {
			dynamicArr.InsertAfter(index, value);
		}

		void InsertAtFront(t value) {
			dynamicArr.InsertAtBeginning(value);
		}
		void InsertAtBack(t value) {
			dynamicArr.InsertAtEnd(value);
		}

		void Clear() {
			dynamicArr.Clear();
		}
	};
