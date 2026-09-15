#include<iostream>
#include"MyString.h"
using namespace std;

int main() {
	MyString mystring;

	mystring.Value = "mohamed";

	cout <<"string value1 " << mystring.Value<<endl;

	mystring.Value = "ahmed";
	cout <<"string value2 " << mystring.Value<<endl;

	mystring.Value = "omar";
	cout <<"string value2 " << mystring.Value<<endl;



	cout << "\nafter 1 undo \n";
	mystring.Undo();
	cout << "string value : " << mystring.Value;
	cout << "\nafter 2 undo \n";
	mystring.Undo();
	cout << "string value : " << mystring.Value;
	cout << "\nafter 3 undo \n";
	mystring.Undo();
	cout << "string value : " << mystring.Value;

	cout << "\n\nafter 1 redo \n";
	mystring.Redo();
	cout << "string value : " << mystring.Value;
	cout << "\nafter 2 redo \n";
	mystring.Redo();
	cout << "string value : " << mystring.Value;
	cout << "\nafter 3 redo \n";
	mystring.Redo();
	cout << "string value : " << mystring.Value;





	return 0;
}