#pragma once
#include<iostream>
#include"Screen.h"
#include"clsInputValidate.h"
#include"Client.h"
using namespace std;

class MainScreen : Screen 
{
	enum MainMenuOptions {
		ShowAllClients = 1,
		AddNewClient,
		DeleteClient,
		UpdateClient,
		FindClient,
		TransactionsMenu,
		ManageUsersMenu,
		Logout

	};

	static void ClearScreen() {
		system("cls");
	}

	static MainMenuOptions ReadMainMenuOption(int from , int to) {
		int number = clsInputValidate::ReadIntNumberBetween(from, to);
		

		return (MainMenuOptions)number;
	}

	static void ShowAllClientsScreen() {
		cout << "the show all clients screen will be here soon ";
	}
	static void ShowAddNewClientScreen() {
		cout << "the add clients screen will be here soon ";
	}
	static void ShowDeleteClientScreen() {
		cout << "the delete clients screen will be here soon ";
	}
	static void ShowUpdateClientScreen() {
		cout << "the update clients screen will be here soon ";
	}
	static void ShowFindClientScreen() {
		cout << "the find clients screen will be here soon ";
	}
	static void ShowTransactionMenuScreen() {
		cout << "the transactions menu screen will be here soon ";
	}
	static void ShowManageUsersScreen() {
		cout << "the manage users screen will be here soon ";
	}
	static void LogUserOut() {
		cout << "logging out the user screen will be here soon ";
	}
	


	static void PerformMainMenuOption(MainMenuOptions option) {

		ClearScreen();

		switch (option) {

		case MainMenuOptions::ShowAllClients:
			ShowAllClientsScreen();
			//Client::ShowAllClients();
			break;

		case MainMenuOptions::AddNewClient:
			ShowAddNewClientScreen();
			//Client::AddNewClient();
			break;
		case MainMenuOptions::DeleteClient:
			ShowDeleteClientScreen();
			break;
		case MainMenuOptions::UpdateClient:
			ShowUpdateClientScreen();
			break;
		case MainMenuOptions::FindClient:
			ShowFindClientScreen();
			break;
		case MainMenuOptions::TransactionsMenu:
			ShowTransactionMenuScreen();
			break;
		case MainMenuOptions::ManageUsersMenu:
			ShowManageUsersScreen();
			break;

		case MainMenuOptions::Logout:
			LogUserOut();
			break;



		}



		cout << "\npress any key to go back . . . ";
		system("pause>nul");

	}

public:

	

	
	static void ShowMainMenu() {
		
		MainMenuOptions option;

		do {

			ClearScreen();
			DrawHeader();

			cout << "=======================================\n";
			cout << "\tMAIN MENU \n";
			cout << "=======================================\n";
			cout << "\t" << "[1] Show all clients.\n";
			cout << "\t" << "[2] Add new client.\n";
			cout << "\t" << "[3] Delete client.\n";
			cout << "\t" << "[4] Update client.\n";
			cout << "\t" << "[5] Find client.\n";
			cout << "\t" << "[6] Transactions.\n";
			cout << "\t" << "[7] Manage Users.\n";
			cout << "\t" << "[8] Logout.\n";
			cout << "=======================================\n";

			 option = ReadMainMenuOption(1,8);

			PerformMainMenuOption(option);

		} while (option !=MainMenuOptions::Logout);


	}
};

