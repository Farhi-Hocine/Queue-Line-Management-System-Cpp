#pragma once
#include <fstream>
#include <string>
#include <vector>

enum enMenuOptions
{
	eShowClientList = 1,
	eAddNewClient = 2,
	eDeleteClient = 3,
	eUpdateClientInfo = 4,
	eFindClient = 5,
	eTransaction = 6,
	eManageUsers = 7,
	eLogout = 8
};
enum enTransactionOptions
{
	eDeposit = 1,
	eWithDraw = 2,
	eTotalBalances = 3,
	eMainMenu = 4
};
enum enManageUsersOptions
{
	eUserList = 1,
	eAddNewUser = 2,
	eDeleteUser = 3,
	eUpdateUserInfo = 4,
	eFindUser = 5,
	eMainMenue = 6
};
enum enMainMenuePermissions {
	eAll = -1, pListClients = 1, pAddNewClient = 2, pDeleteClient = 4,
	pUpdateClients = 8, pFindClient = 16, pTranactions = 32,
	pManageUsers = 64
};
enum enATMMenu 
{
	enQuickWithDraw = 1,
	enNormalWithDraw = 2,
	enDeposit = 3,
	enCheckBalance = 4,
	enLogout = 5

};
enum enDrawSuggestions {

	e20 = 20, e50 = 50, e100 = 100, e200 = 200, e400 = 400,
	e800 = 800, e1000 = 1000, eExit = 9

};
struct sClient
{
	std::string AccountNumber;
	std::string PinCode;
	std::string Name;
	std::string Phone;
	double AccountBalance;
};
struct sUser
{
	std::string UserName;
	std::string PassWord;
	short Permissions;
};

extern sUser CurrentUser;
extern std::vector <sUser> vUsers;

sClient CurrentClient;
extern std::vector <sClient> vClients;


namespace BankLib
{
	bool IsAllowToAccess(enMainMenuePermissions Permission);
	std::string ConvertRecordToLine(sClient Client, std::string Seperator = "#//#");
	sClient ConvertLineToRecord(std::string stClientRecord, std::string Seperator = "#//#");
	void SaveClientsToFile(std::vector <sClient>& Clients);
	void SaveClientToFile(std::string File, const std::string& Line);
	std::vector <sClient> LoadClientsDataFromFile(std::string FileName);

	void PrintClientCard(sClient Client);
	void PrintHeader(short ClientsNumber);
	void ShowClient(sClient Client);
	void ShowGoBackMessage();
	short ReadUserChoice(std::string Message);

	//------------------------ Add / Read Clients ------------------------
	bool FindClientByAccountNumber(std::vector<sClient>& Clients, std::string AccountNumber);
	bool FindClientByAccountNumber(std::vector<sClient>& Clients, std::string AccountNumber, sClient& Client, short& pos);

	sClient ReadNewClient(std::vector<sClient>& vClients);
	std::string ReadClientPinCode();
	std::string ReadClientAccountNumber();

	//------------------------ Add / Save ------------------------
	void AddNewClientToFile(std::string FileName, std::vector<sClient>& vClients);
	void PerformAddNewClientOption(std::string FileName, std::vector<sClient>& vClients);

	//------------------------ Show Clients ------------------------
	void PrintClients(std::vector<sClient>& Clients);
	void PerformShowClientListOption(std::vector<sClient> vClients);

	//------------------------ Find Client ------------------------
	void PerformFindClientByAccountNumberOption(std::vector<sClient>& Clients);

	//------------------------ Delete Client ------------------------
	bool ConfirmDeletOperation(sClient Client);
	void DeletClientByAccountNumberOption(std::vector<sClient>& Clients);

	//------------------------ Update Client ------------------------
	bool ConfirmUpdateOperation(sClient Client);
	void UpdateInfo(std::vector<sClient>& vClients, short pos);
	void PerformUpdateClientByAccountNumberOption(std::vector<sClient>& Clients);

	//------------------------ Deposit ------------------------
	void ShowDepositScreen();
	void DepositByAccountNumber(std::vector<sClient>& vClients, short pos, double Amount);
	void DepositFromClientAccount(std::vector<sClient>& vClients);
	void PerformDepositOption(std::vector<sClient>& vClients);

	//------------------------ Withdraw ------------------------
	void ShowWithDrawScreen();
	void DrawFromClientAccount(std::vector<sClient>& vClients);
	void PerformWithDrawOption(std::vector<sClient>& vClients);

	//------------------------ Balances ------------------------
	void ShowClientBalance(sClient Client);
	void PrintClientsBalance(std::vector<sClient>& Clients);
	void PrintClientsBalances(std::vector<sClient>& vClients);
	void PerformTotalBalancesOption(std::vector<sClient>& vClients);

	//------------------------ Menus ------------------------
	void DisplayMenu();
	void DisplayTransactionMenu();

	//------------------------ Transactions ------------------------
	void PerformTransactionOperations(enTransactionOptions Option, std::vector<sClient>& vClients);
	void PerformTransactionOption(std::vector<sClient>& vClients);

	//------------------------ Bank System ------------------------


	//------------------------ User's Functiions ------------------
	void PrintRestrictedMessage();
	void DisplayManageUsersMenu();
	void PrintUserCard(sUser User);
	void PrintUserHeader(short UsersNumber);
	void ShowUser(sUser User);
	void PrintUsers();

	std::string ReadPassword();
	std::string ReadUserName();

	std::string ConvertUserRecordToLine(sUser User, std::string Seperator = "#//#");
	sUser ConvertUserLineToRecord(std::string stUserRecord, std::string Seperator = "#//#");
	void SaveUsersToFile();
	void SaveUserToFile(std::string File, const std::string& Line);
	std::vector<sUser> LoadUsersDataFromFile(std::string FileName);

	void PerformUserListOption();

	bool FindUserByName(const std::string& UserName, sUser& User, short& pos);
	bool FindUserByName(const std::string& UserName, sUser& User);

	short SetUpAccessRigths();
	sUser ReadNewUser();
	void AddNewUserToFile(std::string FileName);
	void PerformAddNewUserOption(std::string FileName);

	void PerformFindUserOption();

	bool ConfirmDeletUserOperation(const sUser& User);
	void PerformDeleteUserOption();

	bool ConfirmUpdateUserOperation(sUser User);
	void UpdateUserInfo(short pos);
	void PerformUpdateUserInfoOption();

	void PerformManageUsersOperations(enManageUsersOptions Option);
	void PerformManageUsersOption();

	void PerformBankOperations(enMenuOptions Option, std::string FileName);
	void StartBankSystem();

	bool FindUserByNameAndPassword(const std::string& UserName, const std::string& Password, sUser& User);
	void PrintLoginScreen();

}

