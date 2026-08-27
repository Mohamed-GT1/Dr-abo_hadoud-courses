#pragma once
#include<iostream>
using namespace std;

class Screen
{

protected:

	static void DrawHeader() {
		cout << "============================================\n";
		cout << "\t\t Bank system";
		cout << "\n============================================\n\n\n";

	}

	static void DrawHeader(string message) {
		
			cout << "============================================\n";
			cout << "\t\t " << message;
			cout << "\n============================================\n\n\n";
	}

public:

	

};

