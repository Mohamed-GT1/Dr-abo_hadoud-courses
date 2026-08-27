#pragma once
#include<iostream>
using namespace std;

class Screen
{

protected:

	

	static void DrawHeader(string title,string subtitle="") {
		
			cout << "======================================================================================================\n";
			cout << "\t\t\t\t\t " << title;
			if (subtitle != "")
				cout << "\n\t\t\t\t\t " << subtitle;
			cout << "\n======================================================================================================\n\n\n";
	}

public:

	

};

