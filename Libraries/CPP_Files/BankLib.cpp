#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include "MyStringLib.h"
#include "BankLibh.h"
using namespace std;
const string ClientsFile = "Clients_Lists.txt";
const string UsersFile = "Users_Lists.txt";


namespace BankLib
{
	//--------------------Functions-----------------------

	string ConvertRecordToLine(sClient Client, string Seperator)
	{
		string stClientRecord = "";

		stClientRecord += MyStringLib::Trim2(Client.AccountNumber) + Seperator;
		stClientRecord += MyStringLib::Trim2(Client.PinCode) + Seperator;
		stClientRecord += MyStringLib::Trim2(Client.Name) + Seperator;
		stClientRecord += MyStringLib::Trim2(Client.Phone) + Seperator;
		stClientRecord += MyStringLib::Trim2(to_string(Client.AccountBalance));
		return stClientRecord;
	}
	sClient ConvertLineToRecord(string stClientRecord, string Seperator )
	{
		sClient Client;
		vector <string> vClientRecord;
		vClientRecord = MyStringLib::SplitString(stClientRecord, Seperator);
		Client.AccountNumber = vClientRecord[0];
		Client.PinCode = vClientRecord[1];
		Client.Name = vClientRecord[2];
		Client.Phone = vClientRecord[3];
		Client.AccountBalance = stod(vClientRecord[4]);//cast string to double

		return Client;
	}
	void SaveClientsToFile(vector <sClient>& Clients)
	{
		fstream file;
		file.open(ClientsFile, ios::out);
		if (file.is_open())
		{
			for (sClient& Client : Clients)
			{
				file << ConvertRecordToLine(Client);
				file << endl;
			}
		}
		else
		{
			cout << "\nThe FILE ERROR";
		}
		file.close();
	}
	void SaveClientToFile(string File, const string& Line)
	{
		fstream file;
		file.open(File, ios::out | ios::app);
		if (file.is_open())
		{
			file << Line << endl;
			cout << "\nThe data is saved Succesfuly";
		}
		else
		{
			cout << "\nThe data does not be saved .";
		}
		file.close();
	}
	vector <sClient> LoadClientsDataFromFile(string FileName)
	{
		fstream file;
		vector <sClient> Clients;
		string Line;
		file.open(FileName, ios::in);
		if (file.is_open())
		{
			while (getline(file, Line))
			{
				Clients.push_back(ConvertLineToRecord(Line));
			}
			file.close();
			return Clients;
		}
		file.close();
	}
	void PrintClientCard(sClient Client)
	{
		cout << "\nThe following are Client Details :";
		cout << "\nAccount Number :" << Client.AccountNumber;
		cout << "\nPinCode        :" << Client.PinCode;
		cout << "\nName           :" << Client.Name;
		cout << "\nPhone          :" << Client.Phone;
		cout << "\nAccountBalance :" << Client.AccountBalance;
	}
	void PrintHeader(short ClientsNumber)
	{
		cout << "\n\t\t\t\t\tClient List (" << ClientsNumber << ")Client(s).";
		cout << "\n_______________________________________________________";
		cout << "_________________________________________\n" << endl;
		cout << "| " << left << setw(15) << "Accout Number";
		cout << "| " << left << setw(10) << "Pin Code";
		cout << "| " << left << setw(40) << "Client Name";
		cout << "| " << left << setw(12) << "Phone";
		cout << "| " << left << setw(12) << "Balance";
		cout << "\n_______________________________________________________";
		cout << "_________________________________________\n" << endl;
	}
	void ShowClient(sClient Client)
	{
		cout << "| " << setw(15) << left << Client.AccountNumber;
		cout << "| " << setw(10) << left << Client.PinCode;
		cout << "| " << setw(40) << left << Client.Name;
		cout << "| " << setw(12) << left << Client.Phone;
		cout << "| " << setw(12) << left << Client.AccountBalance;
		cout << endl;
	}
	void ShowGoBackMessage()
	{
		cout << "\n\nPress any key to go back to Menu ...";
		system("pause>0");
	}
	short ReadUserChoice(string Message)
	{
		short choice = 0;
		cout << Message;
		cin >> choice;
		return choice;
	}
	bool IsAllowToAccess(enMainMenuePermissions Permission)
	{
		if (CurrentUser.Permissions == enMainMenuePermissions::eAll)
			return true;
		if ((CurrentUser.Permissions & Permission) == Permission)
			return true;
		return false;
	}
	void PrintRestrictedMessage();
	//------------------------Add New Client Operation--------------------
	bool FindClientByAccountNumber(vector <sClient>& Clients, string AccountNumber);
	sClient ReadNewClient(vector <sClient>& vClients)
	{
		sClient Client;
		cout << "\nEnter Account Number? ";
		getline(cin >> ws, Client.AccountNumber);
		while (FindClientByAccountNumber(vClients, Client.AccountNumber))
		{
			cout << "\nClient with [" << Client.AccountNumber << "] already exists, Enter another Account Number? ";
			getline(cin >> ws, Client.AccountNumber);
		}

		cout << "\nEnter PinCode? ";
		getline(cin, Client.PinCode);
		cout << "\nEnter Name? ";
		getline(cin, Client.Name);
		cout << "\nEnter Phone? ";
		getline(cin, Client.Phone);
		cout << "\nEnter AccountBalance? ";
		cin >> Client.AccountBalance;
		return Client;
	}

	void AddNewClientToFile(string FileName, vector <sClient>& vClients)
	{
		cout << "\nAdding new client : \n";
		string Line = ConvertRecordToLine(ReadNewClient(vClients));
		SaveClientToFile(FileName, Line);
	}
	void PerformAddNewClientOption(string FileName, vector <sClient>& vClients)
	{
		if (!IsAllowToAccess(enMainMenuePermissions::pAddNewClient))
		{
			PrintRestrictedMessage();
			ShowGoBackMessage();
			return;
		}
		char C1 = 'Y';
		do
		{
			system("cls");
			AddNewClientToFile(FileName, vClients);
			cout << " .Do you Want to add more clients ?";
			cin >> C1;

		} while (toupper(C1) == 'Y');
		ShowGoBackMessage();

	}

	void PrintClients(vector <sClient>& Clients)
	{

		for (sClient& Client : Clients)
		{
			ShowClient(Client);
		}
	}
	void PerformShowClientListOption(vector <sClient> vClients)
	{
		if (!IsAllowToAccess(enMainMenuePermissions::pListClients))
		{
			PrintRestrictedMessage();
			ShowGoBackMessage();
			return;
		}

		PrintHeader(vClients.size());
		PrintClients(vClients);
		ShowGoBackMessage();
	}

	string ReadClientPinCode()
	{
		string PinCode = "";
		cout << "\nPlease enter PinCode? ";
		cin >> PinCode;
		return PinCode;
	}
	string ReadClientAccountNumber()
	{
		string AccountNumber = "";
		cout << "\nPlease enter AccountNumber? ";
		cin >> AccountNumber;
		return AccountNumber;
	}
	bool FindClientByAccountNumber(vector <sClient>& Clients, string AccountNumber, sClient& Client, short& pos)
	{
		for (short i = 0; i < Clients.size(); i++)
		{
			if (Clients[i].AccountNumber == AccountNumber)
			{
				Client = Clients[i];
				pos = i;
				return true;
			}
		}
		return false;
	}
	bool FindClientByAccountNumber(vector <sClient>& Clients, string AccountNumber)
	{
		for (short i = 0; i < Clients.size(); i++)
		{
			if (Clients[i].AccountNumber == AccountNumber)
				return true;
		}
		return false;
	}
	void PerformFindClientByAccountNumberOption(vector <sClient>& Clients)
	{
		if (!IsAllowToAccess(enMainMenuePermissions::pFindClient))
		{
			PrintRestrictedMessage();
			ShowGoBackMessage();
			return;
		}
		short pos = 0;
		sClient Client;
		string AccountNumber = ReadClientAccountNumber();

		if (FindClientByAccountNumber(Clients, AccountNumber, Client, pos))
			PrintClientCard(Client);
		else
			cout << "\nThe Client is not found!!";

		ShowGoBackMessage();
	}

	bool ConfirmDeletOperation(sClient Client)
	{
		char res = 'n';
		cout << "\nAre you sure to Delet this account ?\n ";
		PrintClientCard(Client);
		cout << "\n\nY/N : ";
		cin >> res;
		return toupper(res) == 'Y';
	}
	void DeletClientByAccountNumberOption(vector <sClient>& Clients)
	{
		if (!IsAllowToAccess(enMainMenuePermissions::pDeleteClient))
		{
			PrintRestrictedMessage();
			ShowGoBackMessage();
			return;
		}
		short pos = 0;
		sClient Client;
		string AccountNumber = ReadClientAccountNumber();
		if (FindClientByAccountNumber(Clients, AccountNumber, Client, pos))
		{
			if (ConfirmDeletOperation(Client))
			{
				Clients.erase(Clients.begin() + pos);
				SaveClientsToFile(Clients);
			}
			else
				cout << "\nThe Client is not been deleted";
		}
		else
			cout << "\nNo Client found";
		ShowGoBackMessage();

	}

	bool ConfirmUpdateOperation(sClient Client)
	{
		char res = 'n';
		cout << "\nAre you sure to Update ? ";
		PrintClientCard(Client);
		cout << "\n\nY/N  : ";
		cin >> res;
		return toupper(res) == 'Y';
	}
	void UpdateInfo(vector <sClient>& vClients, short pos)
	{
		cout << "\nEnter PinCode :";
		getline(cin >> ws, vClients[pos].PinCode);

		cout << "\nEnter Name :";
		getline(cin >> ws, vClients[pos].Name);

		cout << "\nEnter Phone :";
		getline(cin >> ws, vClients[pos].Phone);

		cout << "\nEnter Account Balance :";
		cin >> vClients[pos].AccountBalance;
	}
	void PerformUpdateClientByAccountNumberOption(vector <sClient>& Clients)
	{
		if (!IsAllowToAccess(enMainMenuePermissions::pUpdateClients))
		{
			PrintRestrictedMessage();
			ShowGoBackMessage();
			return;
		}
		short pos = 0;
		sClient Client;
		string AccountNumber = ReadClientAccountNumber();

		if (FindClientByAccountNumber(Clients, AccountNumber, Client, pos))
		{
			if (ConfirmUpdateOperation(Client))
			{
				UpdateInfo(Clients, pos);
				SaveClientsToFile(Clients);
			}
			else
				cout << "\nThe Client is not been Updated";
		}
		else
			cout << "\nNo Client found";
		ShowGoBackMessage();

	}

	void ShowDepositScreen()
	{
		cout << "===========================================\n";
		cout << "           Deposit Screen\n";
		cout << "===========================================\n";
	}
	void DepositByAccountNumber(vector <sClient>& vClients, short pos, double Amount)
	{
		vClients[pos].AccountBalance = vClients[pos].AccountBalance + Amount;
		cout << "\nDone with successfully . your New balance :" << vClients[pos].AccountBalance;
		SaveClientsToFile(vClients);
	}
	void DepositFromClientAccount(vector <sClient>& vClients)
	{
		sClient Client;
		short pos;
		double DepositAmount;
		char isAgree = 'n';
		cout << "\nEnter Account Number? ";
		getline(cin >> ws, Client.AccountNumber);
		while (!FindClientByAccountNumber(vClients, Client.AccountNumber, Client, pos))
		{
			cout << "\nClient with [" << Client.AccountNumber << "] does not exists, Enter another Account Number? ";
			getline(cin >> ws, Client.AccountNumber);
		}
		PrintClientCard(Client);

		DepositAmount = (double)ReadUserChoice("\nPlease Enter deposit Amount :");
		cout << "\n\nAre you sure you want perform this transaction ? ";
		cin >> isAgree;

		if (toupper(isAgree) == 'Y')
		{
			DepositByAccountNumber(vClients, pos, DepositAmount);
		}
		else
		{
			cout << "\nNothing is happen .";
		}

	}
	void PerformDepositOption(vector <sClient>& vClients)
	{
		ShowDepositScreen();
		DepositFromClientAccount(vClients);
		ShowGoBackMessage();
	}

	void ShowWithDrawScreen()
	{
		cout << "===========================================\n";
		cout << "           WithDraw Screen\n";
		cout << "===========================================\n";
	}
	void DrawFromClientAccount(vector <sClient>& vClients)
	{
		sClient Client;
		short pos;
		double DrawAmount;
		char isAgree = 'n';
		cout << "\nEnter Account Number? ";
		getline(cin >> ws, Client.AccountNumber);
		while (!FindClientByAccountNumber(vClients, Client.AccountNumber, Client, pos))
		{
			cout << "\nClient with [" << Client.AccountNumber << "] does not exists, Enter another Account Number? ";
			getline(cin >> ws, Client.AccountNumber);
		}
		PrintClientCard(Client);
		DrawAmount = (double)ReadUserChoice("\nPlease Enter WidthDraw Amount :");

		while (DrawAmount > Client.AccountBalance)
		{
			cout << "\nAmount Exceeds the balance .";
			DrawAmount = (double)ReadUserChoice("\nPlease Enter WidthDraw Amount :");
		}

		cout << "\n\nAre you sure you want perform this transaction ? ";
		cin >> isAgree;
		if (toupper(isAgree) == 'Y')
		{
			DepositByAccountNumber(vClients, pos, DrawAmount * (-1));
		}
		else
		{
			cout << "\nNothing is happen .";
		}
	}
	void PerformWithDrawOption(vector <sClient>& vClients)
	{
		ShowWithDrawScreen();
		DrawFromClientAccount(vClients);
		ShowGoBackMessage();

	}

	void ShowClientBalance(sClient Client)
	{
		cout << "| " << setw(20) << left << Client.AccountNumber;
		cout << "| " << setw(45) << left << Client.Name;
		cout << "| " << setw(17) << left << Client.AccountBalance;
		cout << endl;
	}
	void PrintClientsBalance(vector <sClient>& Clients)
	{
		double Total = 0;
		for (sClient& Client : Clients)
		{
			Total = Total + Client.AccountBalance;
			ShowClientBalance(Client);
		}
		cout << "\n\n\n                  Total Balance :" << Total;
	}
	void PrintClientsBalances(vector <sClient>& vClients)
	{
		cout << "\n\t\t\t\t\Balances List (" << vClients.size() << ")Client(s).";
		cout << "\n_______________________________________________________";
		cout << "_________________________________________\n" << endl;
		cout << "| " << left << setw(20) << "Accout Number";
		cout << "| " << left << setw(45) << "Client Name";
		cout << "| " << left << setw(17) << "Balance";
		cout << "\n_______________________________________________________";
		cout << "_________________________________________\n" << endl;
		PrintClientsBalance(vClients);

	}
	void PerformTotalBalancesOption(vector <sClient>& vClients)
	{
		PrintClientsBalances(vClients);
		ShowGoBackMessage();
	}

	void DisplayMenu()
	{
		cout << "===========================================\n";
		cout << "           Main Menu Screen\n";
		cout << "===========================================\n";
		cout << "[1] Show Client List.\n";
		cout << "[2] Add New Client.\n";
		cout << "[3] Delete Client.\n";
		cout << "[4] Update Client Info.\n";
		cout << "[5] Find Client.\n";
		cout << "[6] Transaction.\n";
		cout << "[7] Manage Users.\n";
		cout << "[8] Log out.\n";
		cout << "===========================================\n";
	}
	void DisplayTransactionMenu()
	{
		cout << "===========================================\n";
		cout << "           Transaction Screen\n";
		cout << "===========================================\n";
		cout << "[1] Deposit.\n";
		cout << "[2] WithDraw.\n";
		cout << "[3] Total Balances.\n";
		cout << "[4] Main Menu.\n";
		cout << "===========================================\n";
	}

	void PerformTransactionOperations(enTransactionOptions Option, vector <sClient>& vClients)
	{
		system("cls");

		switch (Option)
		{
		case enTransactionOptions::eDeposit:
			PerformDepositOption(vClients);
			break;
		case enTransactionOptions::eWithDraw:
			PerformWithDrawOption(vClients);
			break;
		case enTransactionOptions::eTotalBalances:
			PerformTotalBalancesOption(vClients);
			break;

		}
	}
	void PerformTransactionOption(vector <sClient>& vClients)
	{
		if (!IsAllowToAccess(enMainMenuePermissions::pTranactions))
		{
			PrintRestrictedMessage();
			ShowGoBackMessage();
			return;
		}
		enTransactionOptions UserChoice;
		do
		{
			system("cls");
			DisplayTransactionMenu();
			UserChoice = (enTransactionOptions)ReadUserChoice("\nChoose what do you want to do (1 to 4) : ");

			if (UserChoice != enTransactionOptions::eMainMenu)
				PerformTransactionOperations(UserChoice, vClients);
		} while (UserChoice != enTransactionOptions::eMainMenu);
	}

	//------------------------ User's Functiions ------------------

	void PrintRestrictedMessage()
	{
		cout << "\n--------------------------------------------";
		cout << "\nAccess Denied,";
		cout << "\nYou don't have permission to do this action,";
		cout << "\nContact your admin.";
		cout << "\n--------------------------------------------";
		ShowGoBackMessage();
	}

	//------------------------ I/O & Design ----------------------------

	void DisplayManageUsersMenu()
	{
		cout << "===========================================\n";
		cout << "         Manage Users Menu Screen\n";
		cout << "===========================================\n";
		cout << "[1] Show Users List.\n";
		cout << "[2] Add New User.\n";
		cout << "[3] Delete User.\n";
		cout << "[4] Update User Info.\n";
		cout << "[5] Find User.\n";
		cout << "[6] Main Menu.\n";
		cout << "===========================================\n";
	}
	void PrintUserCard(sUser User)
	{
		cout << "\n\nThe following are User Details :";
		cout << "\nUser Name    :" << User.UserName;
		cout << "\nPassWord      :" << User.PassWord;
		cout << "\nPermissions   :" << User.Permissions;

	}
	void PrintUserHeader(short UsersNumber)
	{
		cout << "\n\t\t\t\t\tClient List (" << UsersNumber << ")Users(s).";
		cout << "\n_______________________________________________________";
		cout << "_________________________________________\n" << endl;
		cout << "| " << left << setw(40) << "User Name";
		cout << "| " << left << setw(30) << "Password";
		cout << "| " << left << setw(20) << "Permissions";
		cout << "\n_______________________________________________________";
		cout << "_________________________________________\n" << endl;
	}
	void ShowUser(sUser User)
	{
		cout << "| " << setw(40) << left << User.UserName;
		cout << "| " << setw(30) << left << User.PassWord;
		cout << "| " << setw(20) << left << User.Permissions;
		cout << endl;
	}
	void PrintUsers()
	{

		for (sUser& User : vUsers)
		{
			ShowUser(User);
		}
	}

	string ReadPassword()
	{
		string Password;
		cout << "\nEnter Password  :";
		getline(cin >> ws, Password);
		return Password;
	}
	string ReadUserName()
	{
		string UserName;
		cout << "\nEnter User Name :";
		getline(cin >> ws, UserName);
		return UserName;
	}

	//----------------------------Loading and save Data files ----------------
	string ConvertUserRecordToLine(sUser User, string Seperator)
	{
		string stUserRecord = "";

		stUserRecord += MyStringLib::Trim2(User.UserName) + Seperator;
		stUserRecord += MyStringLib::Trim2(User.PassWord) + Seperator;
		stUserRecord += MyStringLib::Trim2(to_string(User.Permissions));
		return stUserRecord;
	}
	sUser ConvertUserLineToRecord(string stUserRecord, string Seperator)
	{
		sUser User;
		vector <string> vUserRecord;
		vUserRecord = MyStringLib::SplitString(stUserRecord, Seperator);
		User.UserName = vUserRecord[0];
		User.PassWord = vUserRecord[1];
		User.Permissions = stoi(vUserRecord[2]);

		return User;
	}
	void SaveUsersToFile()
	{
		fstream file;
		file.open(UsersFile, ios::out);
		if (file.is_open())
		{
			for (sUser& User : vUsers)
			{
				file << ConvertUserRecordToLine(User);
				file << endl;
			}
		}
		else
		{
			cout << "\nThe FILE ERROR";
		}
		file.close();
	}
	void SaveUserToFile(string File, const string& Line)
	{
		BankLib::SaveClientToFile(File, Line);
	}
	vector <sUser> LoadUsersDataFromFile(string FileName)
	{
		fstream file;
		vector <sUser> Users;
		string Line;
		file.open(FileName, ios::in);
		if (file.is_open())
		{
			while (getline(file, Line))
			{
				Users.push_back(ConvertUserLineToRecord(Line));
			}
			file.close();
			return Users;
		}
		file.close();
	}

	//------------------------Show List of User Operation--------------------

	void PerformUserListOption()
	{
		PrintUserHeader(vUsers.size());
		PrintUsers();
		BankLib::ShowGoBackMessage();
	}

	//------------------------Add New User Operation--------------------
	bool FindUserByName(const string& UserName, sUser& User, short& pos)
	{
		for (short i = 0; i < vUsers.size(); i++)
		{
			if (vUsers[i].UserName == UserName)
			{
				pos = i;
				User = vUsers[i];
				return true;
			}
		}
		return false;
	}
	bool FindUserByName(const string& UserName, sUser& User)
	{
		for (short i = 0; i < vUsers.size(); i++)
		{
			if (vUsers[i].UserName == UserName)
			{
				User = vUsers[i];
				return true;
			}
		}
		return false;
	}

	short SetUpAccessRigths()
	{
		char C;
		cout << "\n\nDo you want to give him full access Y/N ?";
		cin >> C;
		if (toupper(C) == 'Y')
			return -1;

		short Counter = 0;
		cout << "\nDo you want to give access to :\n";

		cout << "\nShow Client list ?";
		cin >> C;
		if (toupper(C) == 'Y')
			Counter = 1;

		cout << "\nAdd new client ?";
		cin >> C;
		if (toupper(C) == 'Y')
			Counter += 2;

		cout << "\nDelete Client ?";
		cin >> C;
		if (toupper(C) == 'Y')
			Counter += 4;

		cout << "\nUpdate Client ?";
		cin >> C;
		if (toupper(C) == 'Y')
			Counter += 8;

		cout << "\nFind Client ?";
		cin >> C;
		if (toupper(C) == 'Y')
			Counter += 16;

		cout << "\nTransactions ?";
		cin >> C;
		if (toupper(C) == 'Y')
			Counter += 32;

		cout << "\nManage Users ?";
		cin >> C;
		if (toupper(C) == 'Y')
			Counter += 64;

		return Counter;

	}
	sUser ReadNewUser()
	{
		sUser User;
		cout << "\nEnter User Name ? ";
		getline(cin >> ws, User.UserName);
		while (FindUserByName(User.UserName, User))
		{
			cout << "\nUser with [" << User.UserName << "] already exists, Enter another User Name? ";
			getline(cin >> ws, User.UserName);
		}

		cout << "\nEnter Password? ";
		getline(cin >> ws, User.PassWord);

		User.Permissions = SetUpAccessRigths();
		vUsers.push_back(User);

		return User;
	}
	void AddNewUserToFile(string FileName)
	{
		cout << "\nAdding new User : \n";
		string Line = ConvertUserRecordToLine(ReadNewUser());
		SaveUserToFile(FileName, Line);
	}
	void PerformAddNewUserOption(string FileName)
	{
		char C1 = 'Y';
		do
		{
			system("cls");
			AddNewUserToFile(FileName);
			cout << " .Do you Want to add more Users ?";
			cin >> C1;

		} while (toupper(C1) == 'Y');
		BankLib::ShowGoBackMessage();

	}

	//---------------------------Find User ----------------------------------

	void PerformFindUserOption()
	{
		short pos = 0;
		sUser User;
		string UserName = ReadUserName();

		if (FindUserByName(UserName, User))
			PrintUserCard(User);
		else
			cout << "\nThe User is not found!!";

		BankLib::ShowGoBackMessage();
	}
	//---------------------------Delet User Option --------------------------

	bool ConfirmDeletUserOperation(const sUser& User)
	{
		char res = 'n';
		cout << "\nAre you sure to Delet this User ?\n ";
		PrintUserCard(User);
		cout << "\n\nY/N : ";
		cin >> res;
		return toupper(res) == 'Y';
	}
	void PerformDeleteUserOption()
	{
		short pos;
		sUser User;
		string UserName = ReadUserName();
		if (UserName == "Admin")
		{
			cout << "\n\n You can not delet Admin";
		}
		else
		{
			if (FindUserByName(UserName, User, pos))
			{
				if (ConfirmDeletUserOperation(User))
				{
					vUsers.erase(vUsers.begin() + pos);
					SaveUsersToFile();
					cout << "\ndone successfully.";
				}
				else
					cout << "\nThe User is not been deleted";
			}
			else
				cout << "\nNo Client found";
		}


		BankLib::ShowGoBackMessage();

	}

	//---------------------- Update User Info ------------------------------

	bool ConfirmUpdateUserOperation(sUser User)
	{
		char res = 'n';
		cout << "\nAre you sure to Update ? ";
		PrintUserCard(User);
		cout << "\n\nY/N  : ";
		cin >> res;
		return toupper(res) == 'Y';
	}
	void UpdateUserInfo(short pos)
	{
		cout << "\nEnter Password :";
		getline(cin >> ws, vUsers[pos].PassWord);
		vUsers[pos].Permissions = SetUpAccessRigths();
		cout << endl;
		if (vUsers[pos].UserName == CurrentUser.UserName)
			CurrentUser = vUsers[pos];

	}
	void PerformUpdateUserInfoOption()
	{
		short pos;
		sUser User;
		string Name = ReadUserName();

		if (FindUserByName(Name, User, pos))
		{
			if (ConfirmUpdateUserOperation(User))
			{
				UpdateUserInfo(pos);
				SaveUsersToFile();
			}
			else
				cout << "\nThe User is not been Updated";
		}
		else
			cout << "\nNo User found";
		BankLib::ShowGoBackMessage();

	}


	//------------------------Bank System--------------------

	void PerformManageUsersOperations(enManageUsersOptions Option)
	{
		system("cls");

		switch (Option)
		{
		case enManageUsersOptions::eUserList:
			PerformUserListOption();
			break;
		case enManageUsersOptions::eAddNewUser:
			PerformAddNewUserOption(UsersFile);
			break;
		case enManageUsersOptions::eDeleteUser:
			PerformDeleteUserOption();
			break;
		case enManageUsersOptions::eUpdateUserInfo:
			PerformUpdateUserInfoOption();
			break;
		case enManageUsersOptions::eFindUser:
			PerformFindUserOption();
			break;

		}
	}
	void PerformManageUsersOption()
	{
		if (!BankLib::IsAllowToAccess(enMainMenuePermissions::pManageUsers))
		{
			BankLib::PrintRestrictedMessage();
			BankLib::ShowGoBackMessage();
			return;
		}
		enManageUsersOptions UserChoice;
		do
		{
			system("cls");
			DisplayManageUsersMenu();
			UserChoice = (enManageUsersOptions)BankLib::ReadUserChoice("\nEnter your choice 1 to 6 : ");

			if (UserChoice != enManageUsersOptions::eMainMenue)
				PerformManageUsersOperations(UserChoice);
		} while (UserChoice != enManageUsersOptions::eMainMenue);
	}
	void PerformBankOperations(enMenuOptions Option, string FileName)
	{
		system("cls");
		vector <sClient> vClients = BankLib::LoadClientsDataFromFile(ClientsFile);

		switch (Option)
		{
		case enMenuOptions::eShowClientList:
			BankLib::PerformShowClientListOption(vClients);//Already Done
			break;
		case enMenuOptions::eAddNewClient:
			BankLib::PerformAddNewClientOption(FileName, vClients);//Already Done
			break;
		case enMenuOptions::eDeleteClient:
			BankLib::DeletClientByAccountNumberOption(vClients);//Already Done
			break;
		case enMenuOptions::eUpdateClientInfo:
			BankLib::PerformUpdateClientByAccountNumberOption(vClients);//Already Done
			break;
		case enMenuOptions::eFindClient:
			BankLib::PerformFindClientByAccountNumberOption(vClients);//Already Done
			break;
		case enMenuOptions::eTransaction:
			BankLib::PerformTransactionOption(vClients);
			break;
		case enMenuOptions::eManageUsers:
			PerformManageUsersOption();
		}

	}
	void StartBankSystem()
	{
		enMenuOptions UserChoice;
		do
		{
			system("cls");
			BankLib::DisplayMenu();
			UserChoice = (enMenuOptions)BankLib::ReadUserChoice("\nChoose what do you want to do (1 to 8) : ");

			if (UserChoice != enMenuOptions::eLogout)
				PerformBankOperations(UserChoice, ClientsFile);
		} while (UserChoice != enMenuOptions::eLogout);
	}

	//------------------------Login Operation--------------------

	bool FindUserByNameAndPassword(const string& UserName, const string& Password, sUser& User)
	{
		for (short i = 0; i < vUsers.size(); i++)
		{
			if (vUsers[i].UserName == UserName && vUsers[i].PassWord == Password)
			{
				User = vUsers[i];
				return true;
			}

		}
		return false;
	}
	void PrintLoginScreen()
	{
		system("cls");
		cout << "\n------------------------------";
		cout << "\n          Login Screen        ";
		cout << "\n------------------------------";
	}

}