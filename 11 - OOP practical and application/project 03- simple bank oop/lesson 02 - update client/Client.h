#pragma once
#include<iostream>
#include"Person.h"
#include"clsString.h"
#include<fstream>
#include<vector>
#include<string>
#include"clsInputValidate.h"

using namespace std;
class Client : public Person
{
private:
	enum ClientMode { emptyMode = 0, updateMode = 1 };
	enum SaveResult { FailedEmpty = 0, SuccessFull = 1 };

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

	static string ConvertClientToRecordString(Client client) {
		string line = "";
		line += client.FirstName+"#//#";
		line += client.LastName+"#//#";
		line += client.Phone + "#//#";
		line += client.Email+"#//#";
		line += client._accountNumber+"#//#";
		line += client._pincode+"#//#";
		line += to_string(client._balance);

		return line;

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

	void _UpdateSystem() {


		vector<Client> clients = _UpdateClientVector();


		_UpdateFile(clients);

	}

	void _UpdateFile(const vector<Client>& clients) {

		fstream myfile;

		myfile.open("ClientsData.txt", ios::out);

		if (myfile.is_open()) {

			for (const Client& c : clients) {

				myfile << ConvertClientToRecordString(c) << endl;

			}
			myfile.close();

		}

	}

	vector<Client> _UpdateClientVector() {

		vector<Client> clients = _LoadClientsFromFile();

		for (Client& c : clients) {
			if (c.AccountNumber == this->AccountNumber) {
				c = *this;
			}
		}

		return clients;

	}

	static void _UpdateClientFromUser(Client& client) {
		cout << "updating client . . . \n";
		client.FirstName = clsInputValidate::ReadString("enter the first name :");
		client.LastName = clsInputValidate::ReadString("enter the last name :");
		client.Phone = clsInputValidate::ReadString("enter Phone number :");
		client.Email = clsInputValidate::ReadString("enter email :");
		client.Pincode = clsInputValidate::ReadString("enter pincode :");
		client.Balance = clsInputValidate::ReadDoubleNumber("enter Balance :");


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

	void SetPincode(string pincode) {
		_pincode = pincode;
	}

	string GetPincode() {
		return _pincode;
	}

	__declspec( property(get = GetPincode, put = SetPincode)) string Pincode;

	void SetBalance(double balance) {
		_balance = balance;
	}

	double GetBalance() {
		return _balance;
	}

	__declspec( property(get = GetBalance, put = SetBalance)) double Balance;

	string GetAccountNumber() {
		return _accountNumber;
	}

	__declspec( property(get = GetAccountNumber)) string AccountNumber;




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

	
	
	

	 SaveResult Save() {

		 switch (_clientMode) {

		 case(ClientMode::emptyMode):
				 return SaveResult::FailedEmpty;
			 
		 case(ClientMode::updateMode):
			 _UpdateSystem();
			 return SaveResult::SuccessFull;

		 default:
			 return SaveResult::FailedEmpty;
		 }

	}
	static void UpdateClient(string accountNumber) {
		Client client = FindClient(accountNumber);
		while (client.IsEmptyClient())
		{
			cout << "account number does not exist , choose another one \n";
			getline(cin, accountNumber);
			client = FindClient(accountNumber);
		}

		_UpdateClientFromUser(client);

		SaveResult saveResult;

		saveResult = client.Save();

		switch (saveResult) {
		case(SaveResult::FailedEmpty):
			cout << "error updating the client\n";
			break;
		case(SaveResult::SuccessFull):
			cout << "updated successfully \n";
			client.Print();
			break;
		}
	}
};

