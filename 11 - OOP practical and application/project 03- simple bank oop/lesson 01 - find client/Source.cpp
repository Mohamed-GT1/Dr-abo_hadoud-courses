#include<iostream>
#include"Person.h"
#include"Client.h"

using namespace std;

int main() {
	
	Client c = Client::FindClient("AS100");
	c.Print();

	cout<<Client::DoesClientExist("AS1000");
	return 0;
}