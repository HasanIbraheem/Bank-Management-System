#include <iostream>
#include <iomanip>
#include <ctime>
#include <cstdlib>
#include<string>
#include<vector>
#include<fstream>
#include<limits>
using namespace std;

const string ClientFileName = "Clients.txt";

enum enChoose
{
	ShowClientList = 1, AddClient = 2, DeleteClient = 3, UpdateClient = 4, FindClient = 5, Exit = 6
};





struct stClient {
	string AccountNumber;
	string PinCode;
	string Name;
	string PhoneNumber;
	double AccountBalance;
	bool MarkForDelet = false;
};

stClient ReadClientInfo() {
	stClient client;
	cout << "Please enter a new client:\n\n";
	cout << "Enter Account Number ? ";
	getline(cin >> ws, client.AccountNumber);
	cout << "Enter Pin Code ? ";
	getline(cin, client.PinCode);
	cout << "Enter Client Name ? ";
	getline(cin, client.Name);
	cout << "Enter Phone number ? ";
	getline(cin, client.PhoneNumber);
	cout << "Enter Account balance ? ";
	cin >> client.AccountBalance;
	return client;
}

string ConvertRecordToLine(stClient client, string delim = "#//#") {
	string stClientRecord = "";

	stClientRecord += client.AccountNumber + delim;
	stClientRecord += client.PinCode + delim;
	stClientRecord += client.Name + delim;
	stClientRecord += client.PhoneNumber + delim;
	stClientRecord += to_string(client.AccountBalance);

	return stClientRecord;
}

vector<string>SplitString(string line, string delim) {
	vector<string>v1;
	int pos = 0;
	string word;
	while ((pos = line.find(delim)) != string::npos) {
		word = line.substr(0, pos);
		if (word != "")
			v1.push_back(word);
		line.erase(0, pos + delim.length());
	}
	if (line != "")
		v1.push_back(line);
	return v1;
}

stClient ConvertLineToRecord(string line, string delim = "#//#") {
	stClient client;
	vector<string>vClientData;
	vClientData = SplitString(line, delim);

	client.AccountNumber = vClientData[0];
	client.PinCode = vClientData[1];
	client.Name = vClientData[2];
	client.PhoneNumber = vClientData[3];
	client.AccountBalance = stod(vClientData[4]);

	return client;
}

void PrintClientsRecord(stClient client) {

	cout << "| " << setw(15) << left << client.AccountNumber;
	cout << "| " << setw(10) << left << client.PinCode;
	cout << "| " << setw(40) << left << client.Name;
	cout << "| " << setw(15) << left << client.PhoneNumber;
	cout << "| " << setw(10) << left << client.AccountBalance;

}

void PrintClientCard(stClient client) {

	cout << "\nAccount Number = " << setw(15) << left << client.AccountNumber << endl;
	cout << "Pin code =  " << setw(15) << left << client.PinCode << endl;
	cout << "Client name = " << setw(15) << left << client.Name << endl;
	cout << "Phone Number = " << setw(15) << left << client.PhoneNumber << endl;
	cout << "Account Balance = " << setw(15) << left << client.AccountBalance << endl;

}

void AddDataLineToFile(string FileName, string stData) {
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);
	if (MyFile.is_open()) {
		MyFile << stData << endl;
		MyFile.close();
	}
}
void AddNewClient() {
	stClient client;
	client = ReadClientInfo();
	AddDataLineToFile(ClientFileName, ConvertRecordToLine(client));
}
void AddClients() {

	char answer = 'Y';

	do {
		system("cls");

		cout << "Adding new client:\n\n";
		AddNewClient();

		cout << "\n\nClient Added succesfully, Do you want to add more clients? ";

		cin >> answer;

	} while (answer == 'Y' || answer == 'y');
}

vector<stClient>LoadClientsDataFromFile(string FileName) {
	vector<stClient>vClient;
	fstream MyFile;
	MyFile.open(FileName, ios::in);
	if (MyFile.is_open()) {
		string line;
		stClient client;
		while (getline(MyFile, line)) {
			client = ConvertLineToRecord(line);
			vClient.push_back(client);

		}
		MyFile.close();
	}
	return vClient;
}

void PrintAllClientData(vector<stClient>v1) {

	cout << "\n\n\t\t\t\tClient List " << (v1.size()) << " client(s)\t\t\t\t\n\n";
	cout << "_________________________________________________________________________________________________________\n\n";
	cout << "| " << setw(15) << left << "Account Number";
	cout << "| " << setw(10) << left << "Pin Code";
	cout << "| " << setw(40) << left << "Client Name";
	cout << "| " << setw(15) << left << "Phone Number";
	cout << "| " << setw(10) << left << "Account Balance";
	cout << "\n_________________________________________________________________________________________________________\n";
	for (stClient& Client : v1) {
		cout << endl;
		PrintClientsRecord(Client);
		cout << endl;
	}
	cout << "_________________________________________________________________________________________________________\n";
}


bool FindClientByAccountNumber(string AccountNumber, vector<stClient>& vClient, stClient& Client) {


	for (stClient& c : vClient) {
		if (c.AccountNumber == AccountNumber) {
			Client = c;
			return true;
		}
	}
	return false;
}

bool MarkClientForDelet(string AccountNumber, vector<stClient>& vClient) {
	for (stClient& c : vClient) {
		if (c.AccountNumber == AccountNumber) {
			c.MarkForDelet = true;
			return true;
		}
	}
	return false;
}
stClient ChangeClientRecord(string AccountNumber) {
	stClient Client;
	Client.AccountNumber = AccountNumber;
	cout << "\n\nEnter pin Code ? ";
	getline(cin >> ws, Client.PinCode);
	cout << "Enter Client Name ? ";
	getline(cin, Client.Name);
	cout << "Enter Client Phone Number ? ";
	getline(cin, Client.PhoneNumber);
	cout << "Enter Account Balance ?  ";
	cin >> Client.AccountBalance;
	return Client;
}
vector<stClient>SaveClientsDataToFile(string FileName, vector<stClient>vClient) {
	fstream MyFile;

	MyFile.open(FileName, ios::out);
	string DataLink;
	if (MyFile.is_open()) {
		for (stClient C : vClient) {
			if (C.MarkForDelet == false) {
				DataLink = ConvertRecordToLine(C);
				MyFile << DataLink << endl;
			}
		}
		MyFile.close();
	}
	return vClient;
}

bool DeleteClientByAccountNumber(string AccountNumber, vector<stClient>& vClient) {
	stClient Client;
	char answer = 'Y';
	if (FindClientByAccountNumber(AccountNumber, vClient, Client)) {
		PrintClientCard(Client);
		cout << "\n\nAre You sure you want to delete this Client ? ";
		cin >> answer;
		if (answer == 'Y' || answer == 'y') {
			MarkClientForDelet(AccountNumber, vClient);
			SaveClientsDataToFile(ClientFileName, vClient);

			vClient = LoadClientsDataFromFile(ClientFileName);

			cout << "\n\nClient Deleted Succesfully\n";
			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
		return false;
	}
}

bool UpdateClientByAccountNumber(string AccountNumber, vector<stClient>& vClient) {
	stClient Client;
	char answer = 'Y';
	if (FindClientByAccountNumber(AccountNumber, vClient, Client)) {
		PrintClientCard(Client);
		cout << "\n\nAre You sure you want to update this Client ? ";
		cin >> answer;
		if (answer == 'Y' || answer == 'y') {
			for (stClient& C : vClient) {
				if (C.AccountNumber == AccountNumber) {
					C = ChangeClientRecord(AccountNumber);
					break;
				}
			}
			SaveClientsDataToFile(ClientFileName, vClient);

			vClient = LoadClientsDataFromFile(ClientFileName);

			cout << "\n\nClient Updated Succesfully\n";
			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
		return false;
	}
}

string ReadAccountNumber() {
	string AccountNumber = "";
	cout << "\nPlease Enter Account Number ? ";
	cin >> AccountNumber;
	return AccountNumber;
}

void PrintMainMenue() {
	system("cls");
	cout << "\n";
	cout << "=============================================================\n";
	cout << setw(40) << right << "Main Menu Screen\n";
	cout << "=============================================================\n";
	cout << setw(35) << left << "[1] Show All Clients" << "\n";
	cout << setw(35) << left << "[2] Add New Client" << "\n";
	cout << setw(35) << left << "[3] Delete Client" << "\n";
	cout << setw(35) << left << "[4] Update Client" << "\n";
	cout << setw(35) << left << "[5] Find Client" << "\n";
	cout << setw(35) << left << "[6] Exit" << "\n";
	cout << "=============================================================\n";
	cout << "Choose what you want to do [1 to 6]: ";
}

void PrintProgramEnd() {
	system("cls");
	cout << "\n";
	cout << "=============================================================\n";
	cout << setw(40) << right << "Program End\n";
	cout << "=============================================================\n";
	cout << "\nThank you for using our system.\n";
	cout << "=============================================================\n\n";
}

enChoose MainMenueScreen() {
	int answer;
	stClient Client;
	vector<stClient> v1;

	enChoose choose;

	do {
		system("cls");
		PrintMainMenue();
		cin >> answer;

		choose = (enChoose)answer;
		system("cls"); 

		
		v1 = LoadClientsDataFromFile(ClientFileName);

		switch (choose) {
		case ShowClientList:
			PrintAllClientData(v1);
			break;

		case AddClient:
			AddClients();
			break;

		case DeleteClient: {
			string AccountNumber = ReadAccountNumber();
			DeleteClientByAccountNumber(AccountNumber, v1);
			break;
		}

		case UpdateClient: {
			string AccountNumber = ReadAccountNumber();
			UpdateClientByAccountNumber(AccountNumber, v1);
			break;
		}

		case FindClient: {
			string AccountNumber = ReadAccountNumber();
			if (FindClientByAccountNumber(AccountNumber, v1, Client))
				PrintClientCard(Client);
			else
				cout << "\nClient Not Found!\n";
			break;
		}

		case Exit: {
			char confirm;
			cout << "\nAre you sure you want to exit? (Y/N): ";
			cin >> confirm;
			if (tolower(confirm) == 'y') {
				PrintProgramEnd();
				return Exit;
			}
			else {
				choose = ShowClientList; 
				break;
			}
		}

		default:
			cout << "\nInvalid choice, please try again.\n";
			break;
		}

		cout << "\n\nPress any key to return to main menu...";
		system("pause>0");

	} while (choose != Exit);

	return choose;
}



int main() {

	MainMenueScreen();
	
	
	system("pause>0");

	return 0;
}