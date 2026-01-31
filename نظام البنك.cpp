#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Account {
	string FullName;
	long long ID;
	long long accountNumber;
	string TelephoneNumber;
	string Password;
	string Email;
	double Balance;
	bool isLoggedIn = false;
	bool exists = false;
};

struct Transaction {
	string typeOf_process;
	double amount;
	double balanceAfter_process;
};

vector<Transaction> transactions;
Account client;
long long GenerateAccountNumber(long long userID) {
	if (to_string(userID).length() != 14) {
		return 0;
	}
	long long lastFiveDigits = userID % 100000;
	long long specialNumber = 5587;
	long long accountNumber = lastFiveDigits * 10000 + specialNumber;

	return accountNumber;
}
void CreateAccount() {
	if (client.exists) {
		cout << "An account already exists! You can't create another one .\n";
		return;
	}
	cout << "Enter Your Full Name : ";
	cin.ignore();
	getline(cin, client.FullName);
	do {
		cout << "Enter Your Telephone Number : ";
		cin >> client.TelephoneNumber;
		if ((client.TelephoneNumber).length() != 11) {
			cout << "Please enter a correct telephone number\n";
		}
	} while ((client.TelephoneNumber).length() != 11);

	cout << "Enter Your Email : ";
	cin >> client.Email;

	while (true) {
		cout << "Enter Your ID: ";
		cin >> client.ID;

		client.accountNumber = GenerateAccountNumber(client.ID);

		if (client.accountNumber != 0) {
			break;
		}
		else {
			cout << "Invalid ID! Please enter a valid 14-digit ID.\n";
		}
	}
	cout << "Enter Your Balance : ";
	cin >> client.Balance;
	while (client.Balance < 0) {

		cout << "Invalid Balance number,Please enter a positive numper : ";
		cin >> client.Balance;
	}
	cout << "Enter Password : ";
	cin >> client.Password;
	client.exists = true;
	cout << "Account Created Successfully !\n";
}
bool Login() {
	if (!client.exists) {
		cout << "No account found !\nPlease create an account first.\n";
		return false;
	}
	string pass;
	string mail;
	cout << "Enter Password : ";
	cin >> pass;
	cout << "Enter Your Email : ";
	cin >> mail;
	if (pass == client.Password && mail == client.Email) {
		cout << "Successful Login...\n";
		client.isLoggedIn = true;
		return true;
	}
	else {
		cout << "Your Password or Email may be Wrong!!!.Please Tray again\n";
		return false;

	}
}


void Logout() {
	cout << "Successful Logout..Goodbye!\n";
	client.isLoggedIn = false;
}
double Deposit(double balance)
{
	double deposit;
	cout << "Your balance is : " << balance << endl;
	cout << "Enter the amount you want to deposit : ";
	cin >> deposit;
	if (deposit >= 50 && deposit <= 30000) {
		balance += deposit;
		cout << "Deposit Successful!\nNew balance is : " << balance << " EGP " << endl;
		Transaction newTransaction = { "Deposit",deposit,balance };
		transactions.push_back(newTransaction);
	}
	else {
		cout << "Invalid amount! Deposit must be greater than or equal 50 EGP and less than or equal 30000 EGP." << endl;
	}
	return balance;
}
void ViewAccountDetails() {

	if (!client.exists) {
		cout << "No account found !\nPlease create an account first.\n";
		return;
	}
	cout << "Your FullName: " << client.FullName << endl;
	cout << "Your Email: " << client.Email << endl;
	cout << "Your Balance: " << client.Balance << " EGP" << endl;
	cout << "Your ID: " << client.ID << endl;
	cout << "Your Account Number: " << client.accountNumber << endl;
}
double Withdrawal(double balance)
{
	double withdrawal;
	if (balance == 0) {
		cout << "Warning!\nThere is no balance in your account";
		return balance;
	}
	else if (balance < 50) {
		cout << "Warning!\nThere is less than 50 EGP in your account";
		return balance;
	}

	cout << "Your balance is : " << balance << endl;
	cout << "Enter the amount you want to withdrawal : ";
	cin >> withdrawal;
	if ((withdrawal >= 50) && (withdrawal <= balance)) {
		balance -= withdrawal;
		cout << "Withdrawal Successful!\nNew balance is : " << balance << " EGP " << endl;
		Transaction newTransaction = { "Withdrawal",withdrawal,balance };
		transactions.push_back(newTransaction);
	}
	else if (withdrawal < 50 || withdrawal > 30000) {
		cout << "Invalid amount! withdrawal must be greater than or equal 50 and less than or equal 30000 ." << endl;
	}
	else if (withdrawal > balance) {
		cout << "You can't withdrawal more than " << balance << " EGP at a time ! " << endl;
	}
	return balance;
}
void showTransaction()
{
	cout << "\n********** YOUR TRANSACTION **********\n";
	if (transactions.empty()) {
		cout << "No transaction yet. \n";
	}
	else {
		for (size_t i = 0; i < transactions.size(); i++) {
			cout << transactions[i].typeOf_process << " : ";
			if (transactions[i].typeOf_process == "Deposit") {
				cout << "+" << transactions[i].amount << " | Balance after : " << transactions[i].balanceAfter_process << " EGP\n";
			}
			else {
				cout << "-" << transactions[i].amount << " | Balance after : " << transactions[i].balanceAfter_process << " EGP\n";
			}
		}
	}
	cout << "\n";

}
void account_closure()
{
	if (!client.exists) {
		cout << "No account found !\nPlease create an account first.\n";
		return;
	}
	string pass, mail;
	cout << "Please Enter your email to close your account : ";
	cin >> mail;
	cout << "Enter your password : ";
	cin >> pass;

	if (mail != client.Email || pass != client.Password) {
		cout << "Your Password or Email may be Wrong!!!.Please Try again\n";
		return;
	}
	int choice;
	cout << "Are you want to close your account ?\n";
	cout << "1-Yes\n";
	cout << "2-No\n";
	cin >> choice;
	if (choice == 1)
	{
		cout << "Do you want to :\n";
		cout << "1:Transfer balance \n";
		cout << "2:withdrawal balance\n";
		cout << "3:close account without any change\n";
		cin >> choice;
		switch (choice)
		{
		case 1:
		{
			string number_accont;
			cout << "Enter the account number to transfer the balance:\n";
			cin >> number_accont;
			int amount_of_money;
			cout << "Enter the amount of money you want to transfer\n";
			cin >> amount_of_money;
			cout << "Transfered money " << amount_of_money << " EGP to account " << number_accont << endl;
			cout << "The transfer process was successful\n";
			cout << "Your account has been closed successfully\n";
			break;
		}

		case 2:
		{
			int amount_of__money;
			cout << "Enter the amount of money you want to Withdraw:\n";
			cin >> amount_of__money;
			cout << " the money you Withdraw : " << amount_of__money << endl;
			cout << "Your account has been closed successfully\n";
			break;
		}
		case 3:
		{
			cout << "close account without any change\n";
			cout << "Your account has been closed successfully!\n";
			break;

		}
		default:
		{
			cout << " the input is incorrect\n";
			cout << "Please , enter a valid number \n";

		}
		}
		client = { "",0,0,"","","",0.0,false,false };
		transactions.clear();
		client.exists = false;

	}
	else {
		cout << "Account closure process has been cancelled.\n";
	}
}void TransactionMenu() {
	int choice;
	do {
		cout << "\n********** TRANSACTION MENU **********\n";
		cout << "1: Deposit\n";
		cout << "2: Withdrawal\n";
		cout << "3: Show Transactions\n";
		cout << "4: Logout\n";
		cout << "Enter your choice: ";
		cin >> choice;

		switch (choice) {
		case 1:
			client.Balance = Deposit(client.Balance);
			break;
		case 2:
			client.Balance = Withdrawal(client.Balance);
			break;
		case 3:
			showTransaction();
			break;
		case 4:
			Logout();
			return;
		default:
			cout << "Invalid choice! Please enter a number between 1 and 4.\n";
		}
	} while (client.isLoggedIn);
}
int main() {
	int choice;
	do {
		cout << "\n********** MAIN MENU **********\n";
		cout << "1: Create Account\n";
		cout << "2: View account details\n";
		cout << "3: Login\n";
		cout << "4: Close Account\n";
		cout << "5: Exit\n";

		cout << "Enter your choice: ";
		cin >> choice;

		switch (choice) {
		case 1:
			CreateAccount();
			break;
		case 2:
			ViewAccountDetails();
			break;
		case 3:
			if (Login()) {
				TransactionMenu();
			}
			break;
		case 4:
			account_closure();
			break;
		case 5:
			cout << "Thank you for using our system bank.\n";
			break;

		default:
			cout << "Invalid choice! Please enter a number between 1 and 5.\n";
		}
	} while (choice != 5);

	return 0;
}

