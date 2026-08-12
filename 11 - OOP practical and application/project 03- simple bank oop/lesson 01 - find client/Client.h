#pragma once
#include<iostream>
#include"Person.h"
#include"clsString.h"
#include<fstream>
#include<vector>
#include<string>

using namespace std;
class Client : Person
{
private:
	enum ClientMode { emptyMode = 0, updateMode = 1 };

	string _accountNumber;
	string _pincode;
	double _balance;
	ClientMode _clientMode;

	bool IsEmptyClient() {
		return _clientMode == ClientMode::emptyMode;
	}

	static Client _ConvertRecordStringToClientObject(string line) {
		vector<string> parts = clsString::SplitString(line, "#//#");

		Client client(updateMode, parts[0], parts[1], parts[2], parts[3], parts[4], parts[5], stod(parts[6]));

		return client;
		
	}

	static vector<Client> _LoadClientsFromFile() {
		fstream myfile;
		string line = "";
		vector<Client> clients;
		
		myfile.open("ClientsData.txt", ios::in);

		if (myfile.is_open()) {

			while (getline(myfile, line)) {
				Client client = _ConvertRecordStringToClientObject(line);
				clients.push_back(client);
			}
			myfile.close();
		}

		return clients;
	}

	static Client GetEmptyClient() {
		return Client(emptyMode, "", "", "", "", "", "", 0);
	}

public :

	Client(ClientMode cm, string firstName, string lastName, string phone, string email, string accountNumber, string pincode, double balance)
		:Person(firstName, lastName, phone, email)
	{
		_accountNumber = accountNumber;
		_pincode = pincode;
		_balance = balance;
		_clientMode = cm;

	}




	static Client FindClient(string accountNumber) {
		vector<Client> clients = _LoadClientsFromFile();
		
		for (Client c : clients) {
			if (c._accountNumber == accountNumber)
				return c;
		}

		return GetEmptyClient();

	}

	static Client FindClient(string accountNumber,string pincode) {
		vector<Client> clients = _LoadClientsFromFile();
		
		for (Client c : clients) {
			if (c._accountNumber == accountNumber && c._pincode == pincode)
				return c;
		}

		return GetEmptyClient();

	}


	void Print() override {
		cout << "=================================\n";
		cout << "first name       : " << FirstName << endl;
		cout << "Last name        : " << LastName << endl;
		cout << "full name        : " << FullName() << endl;
		cout << "phone            : " << Phone << endl;
		cout << "email            : " << Email << endl;
		cout << "Account nuumber  : " << _accountNumber << endl;
		cout << "pincode          : " << _pincode << endl;
		cout << "balance          : " << _balance << endl;
		cout << "=================================\n";
	}

	static bool DoesClientExist(string accountNumber) {
		Client c = FindClient(accountNumber);

		
		return !c.IsEmptyClient();
	}
	

};

