#pragma once
#include<iostream>
#include"Client.h"
#include"Screen.h"
#include"clsInputValidate.h"
using namespace std;

class TransactionsScreen : public Screen
{
private:

public:
	enum TransactionMenu {
		Deposit = 1,
		Withdraw = 2,
		TotalBalance = 3,
		Exit = 4

	};

	void GoToTransactionsMenu(vector<Client>& clients) {

		TransactionMenu choice;

		do {
			system("cls");
			//ShowTransactionMenu();
			//choice = (TransactionMenu)MyLib::ReadNumberInRange("enter which transaction option you want to perfrom? 1-4", 1, 4);
			system("cls");
			switch (choice) {
			case TransactionMenu::Deposit: //could replace this part with a separate function called perfromtransactionmenu
				//DepositAccount(clients);	//like how i did it for the main menu 
				break;
			case TransactionMenu::Withdraw:
				//WithdrawAccount(clients);
				break;
			case TransactionMenu::TotalBalance:
				//ShowTotalBalances(clients);
				break;
			case TransactionMenu::Exit:
				return;

			}

		} while (choice != TransactionMenu::Exit);


	}

	static TransactionMenu ReadTransactionMenuOptions(int from , int to) {
		int num = clsInputValidate::ReadIntNumberBetween(from, to);
		return (TransactionMenu)num;
	}
	static void ShowDepositScreen() {
		cout << "deposit here \n";
	}
	static void ShowWithDrawScreen() {
		cout << "withdraw here \n";
	}
	static void ShowTotalBalancesScreen() {
		cout << "total balances here \n";
	}

	static void PerformTransactionMenuOption(TransactionMenu option) {
		system("cls");

		switch (option) {
		case (TransactionMenu::Deposit):
			ShowDepositScreen();
			break;
		case (TransactionMenu::Withdraw):
			ShowWithDrawScreen();
			break;
		case(TransactionMenu::TotalBalance):
			ShowTotalBalancesScreen();
			break;
		case(TransactionMenu::Exit):
			return;
		}

		cout << "press any key to go back . . . ";
		system("pause>nul");

	}
	static void ShowTransactionMenuScreen() {
		
		TransactionMenu option;

		do {
			system("cls");
			DrawHeader("Transactions screen ");

			cout << "=======================================\n";
			cout << "\tTransaction Menu \n";
			cout << "=======================================\n";
			cout << "\t" << "[1] Deposit.\n";
			cout << "\t" << "[2] Withdraw.\n";
			cout << "\t" << "[3] Total Balances.\n";
			cout << "\t" << "[4] Exit.\n";
			cout << "=======================================\n";

			 option = ReadTransactionMenuOptions(1, 4);

			PerformTransactionMenuOption(option);
		} while (option != TransactionMenu::Exit);

	}
};

