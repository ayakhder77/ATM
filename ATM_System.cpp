#include<iostream>
#include<fstream>
#include<vector>
#include<string>
#include<iomanip>
using namespace std;
struct StClientData
{
	string accountNumber;
	string pincode;
	string phone;
	string name;
	double balance;
};
enum enChoice
{
	quickWithdraw = 1, normalWithdraw = 2, deposit = 3, checkBalance = 4, sendMoney = 5, logout = 6
};
vector<string> SplitLine(string line,string separator="*//*")
{
	int pos;
	vector<string>v;
	while ((pos = line.find(separator)) != string::npos)
	{
		v.push_back(line.substr(0, pos));
		line.erase(0, pos + separator.length());
	}
	v.push_back(line);
	return v;
}
StClientData CopyToStClient(string line)
{
	vector<string>spliteedLine = SplitLine(line);
	StClientData client;
	if (spliteedLine.size() == 5)
	{
		client.accountNumber = spliteedLine[0];
		client.pincode = spliteedLine[1];
		client.phone = spliteedLine[2];
		client.name = spliteedLine[3];
		client.balance = stod(spliteedLine[4]);
	}
	return client;
}
vector<StClientData>LoadClientsDataFromFile()
{
	vector<StClientData>clientsV;
	fstream ClientsData;
	ClientsData.open("clientsData.txt", ios::in);
	string line;
	if (ClientsData.is_open())
	{
		while (getline(ClientsData, line))
		{
			if (line.empty())
				continue;
			clientsV.push_back( CopyToStClient(line));
		}
	}
	else
		cout << "Error: Could not open the file! Check file path." << endl;
	ClientsData.close();
	return clientsV;
}
int IsFound(string accountNumber,vector<StClientData>cliensV)
{
	for (int i = 0;i < cliensV.size();i++)
	{
		if (accountNumber == cliensV[i].accountNumber)
			return i;
	}
	return -1;
}
string ReadData(string msg)
{
	cout <<msg;
	string info;
	cin >> info;
	return info;
}
int Login(vector<StClientData>clientsV)
{
	cout << "___________________________________________\n";
	cout << "\t\tLog in Screen\n";
	cout << "____________________________________________\n";
	string accountNumber;
	string pincode;
	int exist;
	if (clientsV.empty())
	{
		system("pause>0");
		cout << "No client data loaded. Exiting...\n";
		return -1;
	}
	do
	{
		accountNumber= ReadData("Enter Account Number: ");
		pincode = ReadData("Enter Pincode: ");
		 exist = IsFound(accountNumber, clientsV);
		 if(exist == -1 || (exist != -1 && clientsV[exist].pincode != pincode))
			 cout<<"Invalid Account_Number Or Pincode,Please Try Again\n";

	} while (exist==-1 || (exist != -1 && clientsV[exist].pincode!=pincode));
	system("cls");
	return exist;
}
void MainMenueScreen()
{
	cout << "==================================================\n";
	cout << "\t\tATM Main Menue Screen\n";
	cout << "==================================================\n";
	cout << "\t\t [1] Quick Withdraw\n";
	cout << "\t\t [2] Normal Withdraw\n";
	cout << "\t\t [3] Deposit\n";
	cout << "\t\t [4] Check Balance\n";
	cout << "\t\t [5] Send Money\n";
	cout << "\t\t [6] Log Out\n";
	cout << "==================================================\n";
}
int ReadChoice(string msg)
{
	cout << msg ;
	int answer;
	cin >> answer;
	return answer;
}
void QuickWithdrawScreen()
{
	cout << "\t\t________________________________________________________________________\n";
	cout << "\t\t\t\t\tQuick Withdraw Screen\n";
	cout << "\t\t________________________________________________________________________\n";
	cout << setw(18)<<"\t\t [1] 20" << setw(18) << "\t\t[2] 40\n"
		<< setw(18) <<"\t\t [3] 50" << setw(18) << "\t\t\t[4] 100\n"
		<< setw(18) <<"\t\t [5] 200" << setw(18) << "\t\t[6] 400\n"
		<< setw(18) <<"\t\t [7] 600" << setw(18) << "\t\t[8] 800\n"
		<< setw(18) <<"\t\t\t [9] 1000" << setw(24) << "\t\t[10] Exit\n";
}
void QuickWithdraw(int index,vector<StClientData>&clientsV)
{
	QuickWithdrawScreen();
	int arr[] = { 20,40,50,100,200,400,600,800,1000 };
	cout << "Your Balance Is " << clientsV[index].balance <<"\n";
	int answer = ReadChoice("Choose What Do You Want From 1 To 10: ");
	char isAgree;
	if (answer == 10)
		return;
	if ( answer>=1 &&answer<=9 && clientsV[index].balance >= arr[answer - 1])
	{
		cout << "Are You Sure You Want To Perform This Transaction Y || N: ";
		cin >> isAgree;
		if (isAgree == 'y' || isAgree == 'Y')
		{
			clientsV[index].balance -= arr[answer - 1];
			cout << "\n\nDone Successfully, Your New Balance Is " << clientsV[index].balance << "\n\n";
		}
	}
	else
	{
		cout << "Your Balance Is Less Than amount You Want To WithDraw"<<"\n";
		cout << "Press any key to continue...";
		system("pause>0");
	}
}
void NormalWithdrawScreen()
{
	cout << "\t\t________________________________________________________________________\n";
	cout << "\t\t\t\t\tNormal Withdraw Screen\n";
	cout << "\t\t________________________________________________________________________\n";
}
int ValidateAmount(int index, vector<StClientData>clientsV, string action)
{
	int amount;
	do
	{
		cout << "Enter amount You Want to " << action;
		cin >> amount;
		if (amount < 0)
			cout << "Amount must be positive\n";
		if (amount % 5 != 0)
			cout << "Amount must be multiple of 5\n ";
		if (amount > clientsV[index].balance)
			cout << "Amount exceed balance\n";
	} while (amount<0 || amount % 5 != 0 || amount>clientsV[index].balance);
	return amount;
}
int NormalWithdraw(int index,vector<StClientData>&clientsV)
{
	NormalWithdrawScreen();
	int  amount=ValidateAmount(index,clientsV,"Withdraw: ");
	char isAgree;

		cout << "Are You Sure You Want To Perform this Transaction Y || N: ";
		cin >> isAgree;
		if (isAgree == 'y' || isAgree == 'Y')
		{
			clientsV[index].balance -= amount;
			cout << "Done Successfully, Your New Balance Is " << clientsV[index].balance << "\n";
		}
		else
			cout << "Transaction Cancelled\n";
		return amount;
}
void DepositScreen()
{
	cout << "\t\t________________________________________________________________________\n";
	cout << "\t\t\t\t\tDeposit Screen\n";
	cout << "\t\t________________________________________________________________________\n";
}
void Deposit(int index, vector<StClientData>&clientsV)
{
	DepositScreen();
	double amount;
	char isAgree;
	do
	{
		cout << "Enter Amount You Want To Deposit it (Must Be Positive): ";
		cin >> amount;
	} while (amount < 0);
	cout << "Are You Sure You Want To Perform This Transaction Y || N: ";
	cin >> isAgree;
	if (isAgree == 'y' || isAgree == 'Y')
	{
		clientsV[index].balance += amount;
		cout << "Done Successfully, Your New Balance Is " << clientsV[index].balance << "\n";

	}
}
void CheckBalance(int index,vector<StClientData>clientsV)
{
	cout << "\t\t________________________________________________________________________\n";
	cout << "\t\t\t\t\tCheck Balance Screen\n";
	cout << "\t\t________________________________________________________________________\n";
	cout << "\nYour Balance Is " << clientsV[index].balance<<"\n";
}
void Logout()
{
	return;
}
int IsFoundByPhoneNumber(string phone,vector<StClientData>clientsV)
{
	for (int i = 0;i < clientsV.size();i++)
	{
		if (clientsV[i].phone == phone)
			return i;
	}
	return -1;
}

void SendMoneyScreen()
{
	cout << "\t\t________________________________________________________________________\n";
	cout << "\t\t\t\t\tSend Money Screen\n";
	cout << "\t\t________________________________________________________________________\n";
}

void SendMoneyToPerson(int index,vector<StClientData>&clientsV)
{
	SendMoneyScreen();
	int amount ;
	char isAgree;
	string targetPhoneNumber=ReadData("Please Enter phone Number You Want To Send Money To It: ");
	int receiverIndex = IsFoundByPhoneNumber(targetPhoneNumber, clientsV);
	if (receiverIndex != -1)
	{
		amount = ValidateAmount(index, clientsV, "send: ");
		cout << "Transferring money to " << clientsV[receiverIndex].name << "\n\n";
		cout << "Are You Sure To Do This Transaction Y || N: ";
		cin >> isAgree;
		if (toupper(isAgree) == 'Y')
		{
			clientsV[index].balance -= amount;
			clientsV[receiverIndex].balance += amount;
			cout << "\nDone Successfully\n\n";
		}
		else
			cout << "\nTransaction Canselledd\n\n";
	}
	else
		cout << "Phone Number Is Incorrect Or Not Exist\n";

}
void UpdateFileData(vector<StClientData>clientsV,string separator="*//*")
{
	fstream clientsData;
	clientsData.open("clientsData.txt", ios::out);
	string line;
	for (int i = 0;i < clientsV.size();i++)
	{
		line = clientsV[i].accountNumber + separator + clientsV[i].pincode + separator +
			clientsV[i].phone + separator + clientsV[i].name + separator + to_string(clientsV[i].balance);
		clientsData << line << "\n";
	}
}
void performMainMenueOperations()
{
	vector<StClientData>clientsData = LoadClientsDataFromFile();
	int index = Login(clientsData);
	int answer;
	do
	{
		MainMenueScreen();
		 answer=ReadChoice("Choose What Do You Want From 1 To 6: ");
		 system("cls");
		switch ((enChoice)answer)
		{
		case enChoice::quickWithdraw:
				QuickWithdraw(index, clientsData);
				break;
		case enChoice::normalWithdraw:
			NormalWithdraw(index, clientsData);
			break;
		case enChoice::deposit:
			Deposit(index, clientsData);
			break;
		case enChoice::checkBalance:
			CheckBalance(index, clientsData);
			break;
		case enChoice::sendMoney:
			SendMoneyToPerson(index, clientsData);
			break;
		case enChoice::logout:
			Logout();

		}
		if(answer!=4 && answer!=6)
		UpdateFileData(clientsData);
		if (answer != 6)
		{
			cout << "Press any key to go back main menue...";
			system("pause>0");
			system("cls");
		}
	} while (answer != 6);
}
int main()
{
	
	while (true)
	{
		performMainMenueOperations();
	}
}
