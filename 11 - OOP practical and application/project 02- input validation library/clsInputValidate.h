#pragma once
#include<iostream>
#include"Date.h"

using namespace std;

class clsInputValidate
{
public:

	static bool IsNumberBetween(int num, int begin, int end) {
		return(num > begin && num < end);
	}

	static bool IsNumberBetween(double num, double begin, double end) {
		return(num > begin && num < end);
	}

	static bool IsDateBetween(Date date, Date dateBegin, Date dateEnd) {
		return Date::IsDateBetween(date, dateBegin, dateEnd);
	}

	static int ReadIntNumber(string message) {
		int num;
		cout << message << endl;
		cin >> num;

		while (cin.fail()) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			cout << "invalid number, try again : ";
			cin >> num;
		}

		return num;
		
	}

	static int ReadIntNumberBetween(int from, int to) {
		int num = ReadIntNumber("enter number between " + to_string(from) + " and " + to_string(to));
		while (num < from || num > to)
		{
			num = ReadIntNumber("invalid, number out of range, try again");
		}
		
		return num;
	}
	static double ReadDoubleNumberBetween(double from, double to) {
		int num = ReadDoubleNumber("enter number between " + to_string(from) + " and " + to_string(to));
		while (num < from || num > to)
		{
			num = ReadIntNumber("invalid, number out of range, try again");
		}

		return num;
	}

	static double ReadDoubleNumber(string message) {
		double num;
		cout << message << endl;
		cin >> num;

		while (cin.fail()) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			cout << "invalid number, try again \n";
			cin >> num;
		}

		return num;

	}

	static bool IsValideDate(Date date) {
		return Date::IsValideDate(date);
	}


};

