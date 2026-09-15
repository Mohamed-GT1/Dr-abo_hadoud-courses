#include <iostream>
#include"MyStack.h"
using namespace std;

int main() {
    
    MyStack<int> myStack;

    myStack.Push(10);
    myStack.Push(20);
    myStack.Push(30);
    myStack.Push(40);

    myStack.Print();

    myStack.Pop();

    cout << endl;
    myStack.Print();

    cout<<  "top : "<<myStack.Top()<<endl;
    cout << "bottom : " << myStack.Bottom() << endl;
    cout << "size : " << myStack.Size()<<endl;

    myStack.UpdateItemOfIndex(1, 800);

    cout << endl;
    cout << "stack after updating item 1 with 800";
    cout << endl;
    myStack.Print();

    cout << endl;
    myStack.Reverse();
    cout << "stack after reverse";
    cout << endl;
    myStack.Print();

    cout << endl;
    myStack.InsertAfter(1, 897);
    cout << "stack after inserting 897 after 1 ";
    cout << endl;
    myStack.Print();

    cout << endl;
    myStack.InsertAtTop(1);
    cout << "stack after inserting 1 at top";
    cout << endl;
    myStack.Print();

    cout << endl;
    myStack.InsertAtBottom(2);
    cout << "stack after inserting 2 at bottom";
    cout << endl;
    myStack.Print();

    return 0;
}
