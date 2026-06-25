#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include<fstream>
#include<string>
#include<ctime>
#include<stack>
#include<list>
using namespace std;
// Classes Declarations
class Account;
class BST;
class TransactionNode;
class TransactionHistory;
// Global Data structures
stack<string> senderStack;
stack<long long> positionStack;
list<long long> Deposithistory;

// Global Function Prototypes
void UserChoice(BST& ACC);
void createAccount(BST& ACC);
bool isCorrectPhone();
string encryptPassword(string password);
string generateStrongPassword();
void accountMenu(BST& ACC, Account* user);
void loginInterface(BST& ACC);
void loadFromFile(BST& ACC);
void deposit(BST& ACC, Account* user);
void sendMoney(BST& ACC, Account* sender);
void transferMoney(BST& ACC, Account* sender, Account* reciever, long long amount);
void UpdateFile(BST& ACC, Account* user);
void loadlastTransaction();
void undoLastTransaction(BST& ACC, Account* user);
void viewHistory(TransactionHistory& history, TransactionHistory& historydeposit);
//linklist node for transaction history
class TransactionNode {
public:
	string type;       // Deposit / Withdraw / Transfer
	long long amount;
	long long balanceAfter;
	string from;       // For transfers
	string to;         // For transfers
	string datetime;
	TransactionNode* next;

	TransactionNode(string t, long long amt, long long bal, string dt, string f = "", string r = "")
		: type(t), amount(amt), balanceAfter(bal), datetime(dt), from(f), to(r), next(nullptr) {
	}
};

// Linked list for user's transactions
class TransactionHistory {
private:
	TransactionNode* head;
public:
	TransactionHistory() { head = nullptr; }

	// Add a new transaction
	void addTransaction(string type, long long amount, long long balanceAfter, string datetime, string from = "", string to = "") {
		TransactionNode* newNode = new TransactionNode(type, amount, balanceAfter, datetime, from, to);
		if (!head) head = newNode;
		else {
			TransactionNode* temp = head;
			while (temp->next) temp = temp->next;
			temp->next = newNode;
		}
	}

	// Load deposit/withdraw from file (both types)
	void loadDepositWithdraw(string filename, string AccNo) {
		ifstream read(filename);
		if (!read.is_open()) return;

		string acc, type, ignore, datetime;
		long long amount, balanceAfter;
		while (read >> acc >> type >> amount >> ignore >> balanceAfter) {
			getline(read, datetime);  // Get the rest of line as datetime
			if (acc == AccNo) {
				addTransaction(type, amount, balanceAfter, datetime);
			}
		}
		read.close();
	}

	// Load transfer history (sender or receiver)
	void loadTransfers(string filename, string AccNo) {
		ifstream read(filename);
		if (!read.is_open()) return;

		string type, from, to, day, month, time;
		int date, year;
		long long amount;
		while (read >> type >> type >> from >> type >> to >> amount >> day >> month >> date >> time >> year) {
			if (from == AccNo || to == AccNo) {
				string datetime = day + " " + month + " " + to_string(date) + " " + time + " " + to_string(year);
				addTransaction("Transfer", amount, 0, datetime, from, to);
			}
		}
		read.close();
	}

	// Display all transactions
	void display() {
		if (!head) {
			cout << "No transactions found!" << endl;
			return;
		}
		TransactionNode* temp = head;
		cout << "---------------- Transaction History ----------------" << endl;
		while (temp) {
			if (temp->type == "Deposit" || temp->type == "withdraw") {
				cout << temp->type << " : " << temp->amount
					<< "  Balance After: " << temp->balanceAfter
					<< "  Date: " << temp->datetime << endl;
			}
			else { // Transfer
				cout << "Transfer: " << temp->amount
					<< " From: " << temp->from
					<< " To: " << temp->to
					<< " Date: " << temp->datetime << endl;
			}
			temp = temp->next;
		}
		cout << "-----------------------------------------------------" << endl;
	}
};

// class Account 
class Account {
public:
	string AccNo;
	string Fname;
	string Lname;
	string password;
	long long balance;
	Account* left;
	Account* right;
	Account(string AccNo, string Fname, string Lname, string password, long long balance) {
		this->AccNo = AccNo;
		this->Fname = Fname;
		this->Lname = Lname;
		this->password = password;
		this->balance = balance;
		left = right = nullptr;
	}
	void display() {
		cout << "Accno :" << this->AccNo << endl;
		cout << "Fname :" << this->Fname << endl;
		cout << "Lname :" << this->Lname << endl;
		cout << "password :" << this->password << endl;
		cout << "balance :" << this->balance << endl << endl;

	}
};

// Binary Search Tree to Access data efficiently
class BST {
private:
	Account* root;
public:
	BST() { root = nullptr; }
	// recursive insert of BST
	void insert(Account*& root, Account* user) {
		if (root == nullptr) {
			root = user;
			return;
		}
		else if (user->AccNo > root->AccNo) {
			insert(root->right, user);
		}
		else {
			insert(root->left, user);
		}
	}
	void Insert(Account* user) {
		insert(root, user);
	}
	//recursive display for BST
	void display(Account* tem) {
		if (!tem) return;
		tem->display();
		display(tem->left);
		display(tem->right);
	}
	void Display() {
		if (root == nullptr) return;
		display(root);
	}

	// Search of BST which returns the Account
	Account* searchAccount(string accNo, string password) {
		Account* current = root;
		while (current != nullptr) {
			if (current->AccNo == accNo && current->password == password) {
				return current;
			}
			else if (accNo > current->AccNo) {
				current = current->right;
			}
			else {
				current = current->left;
			}
		}
		return nullptr;
	}
	// Search Account by Account Number
	Account* searchAccountByNumber(string accNo) {
		Account* current = root;
		while (current != nullptr) {
			if (current->AccNo == accNo) {
				return current;
			}
			else if (accNo > current->AccNo) {
				current = current->right;
			}
			else {
				current = current->left;
			}
		}
		return nullptr;
	}
	// destroy the whole tree using recursion
	void destroy(Account* root) {
		if (root == nullptr) return;
		if (root->left == nullptr && root->right == nullptr) {
			delete root;
			return;
		}
		destroy(root->left);
		destroy(root->right);
	}
	void DestroyTree() {
		destroy(root);
	}
};

//this function generates Account No based on the provided input
string generateAccNo(string input) {
	int asciiSum = 0;

	for (int i = 0; i < input.length(); i++) {
		asciiSum += input[i];
	}
	string result = "IFA";
	int len = input.length();

	for (int i = 1; i <= 4; i++) {
		int digit = (asciiSum * i + len * 7) % 10;
		result += char('0' + digit);
	}
	return result;
}

//this function generates strong password
string generateStrongPassword() {
	string upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	string lower = "abcdefghijklmnopqrstuvwxyz";
	string digits = "0123456789";
	string special = "@#$%&!";
	string all = upper + lower + digits + special;
	string password = "";
	srand(time(0));
	password += upper[rand() % upper.length()];
	password += lower[rand() % lower.length()];
	password += digits[rand() % digits.length()];
	password += special[rand() % special.length()];

	for (int i = 4; i < 8; i++) {
		password += all[rand() % all.length()];
	}
	return password;
}

//this function  encrypts the password
string encryptPassword(string password) {
	long long hash = 0;
	int key = 31;

	for (int i = 0; i < password.length(); i++) {
		hash = (hash * key + password[i]) % 100000000;
	}
	string encrypted = to_string(hash);
	while (encrypted.length() < 8) {
		encrypted = "0" + encrypted;
	}

	return encrypted;
}

// This function Checks if phone number is valid or not
bool isCorrectPhone(string phone) {
	if (phone.size() != 11) return false;
	for (int i = 0; i < 11; i++) {
		if (phone[i] >= '0' && phone[i] <= '9') {
		}
		else {
			return false;
		}
	}
	return true;
}

// This function checks if email is valid or not
bool isCorrectEmail(string email) {
	if (email.size() < 10) return false;
	int dot = 0;
	int atrate = 0;
	for (int i = 0; i < email.size(); i++) {
		if (email[i] == '@') {
			atrate++;
		}
		else if (email[i] == '.') {
			dot++;
		}
	}
	if (atrate == 1 && dot > 0) return true;
	return false;
}

//This Function checks if name is valid or not
bool iscorrectName(string name) {
	if (name.size() <= 2) return false;
	int space = 0;
	for (int i = 0; i < name.size(); i++) {
		if (name[i] == ' ') {
			space++;
		}
		if (!((name[i] >= 'a' && name[i] <= 'z') || (name[i] >= 'A' && name[i] <= 'Z'))) {
			return false;
		}
	}
	if (space > 1) return false;
	return true;
}

// Loads data from file to BST
void loadFromFile(BST& ACC) {
	ifstream read("Accounts.txt");
	string AccNo, Password, Fname, Phone, Lname, Email;
	double  Balance;
	if (read.is_open()) {
		string ff;
		getline(read, ff);
		while (read >> AccNo >> Password >> Phone >> Balance >> Fname >> Lname >> Email) {
			Account* user = new Account(AccNo, Fname, Lname, Password, Balance);
			ACC.Insert(user);
		}
	}
}
// This function creates Account and saves into file
void WriteInFile(string AccNo, string  Password, string  Phone, double  Balance, string  Fname,
	string Lname, string  Email) {

	ofstream write;
	ifstream read("Accounts.txt");
	if (read.good()) {
		read.close();
		write.open("Accounts.txt", ios::app);
	}
	else {
		read.close();
		write.open("Accounts.txt", ios::out);
		write << "AccNo    " << "Password  " << "Phone        " << "Balance     " << "Fname  " << "Lname   " <<
			"Email" << endl;
	}
	if (write.is_open()) {
		write << AccNo << "  " << Password << "  " << Phone << "  " << Balance << "         " << Fname << " " << Lname << "   " << Email << endl;
		write.close();
	}
	else {
		cout << "File not openend " << endl;
	}
}

// Desposit Money into Account
void deposit(BST& ACC, Account* user) {
	long long amount;
	cout << "   Enter deposit amount: ";
	cin >> amount;
	int tr = 0;
	while (amount <= 0) {
		cout << "Invalid amount!" << endl;
		cout << "   Enter deposit amount: ";
		cin >> amount;
		tr++;
		if (tr == 2) return;
	}
	long long previousBalance = user->balance;
	user->balance += amount;
	cout << "   Deposit successful!" << endl;
	cout << "   New Balance: " << user->balance << endl;
	ofstream write;
	//write transaction in file
	ifstream read("DepositHistory.txt");
	if (read.good()) {
		read.close();
		write.open("DepositHistory.txt", ios::app);
	}
	else {
		write.open("DepositHistory.txt", ios::out);
	}
	read.close();
	time_t now = time(0);
	write << user->AccNo << " Deposit " << amount << " " << "newbalance " << user->balance << " " << ctime(&now);
	write.close();
}



// verify if account exist
void sendMoney(BST& ACC, Account* sender) {
	string receiverAccNo;
	long long amount;

	cout << "   Enter recipient's account number: ";
	cin >> receiverAccNo;

	// Search for receiver account (without password - just to verify account exists)
	Account* receiver = ACC.searchAccountByNumber(receiverAccNo);

	if (receiver == nullptr) {
		cout << "Account not found! Invalid account number." << endl;
		return;
	}

	// Display receiver's name for confirmation
	cout << "----------------------------------------------" << endl;
	cout << "   Recipient Details:" << endl;
	cout << "   Account Number: " << receiver->AccNo << endl;
	cout << "   Name: " << receiver->Fname << " " << receiver->Lname << endl;
	cout << "----------------------------------------------" << endl;


	cout << "   Enter amount to transfer: ";
	cin >> amount;

	if (amount <= 0) {
		cout << "Invalid amount!" << endl;
		return;
	}

	if (amount > sender->balance) {
		cout << "Insufficient balance!" << endl;
		cout << "   Available Balance: " << sender->balance << endl;
		return;
	}
	char confirm;
	cout << "Do you want to proceed with this transfer? (Y/N): ";
	cin >> confirm;

	if (confirm != 'Y' && confirm != 'y') {
		cout << "Transfer cancelled." << endl;
		return;
	}
	transferMoney(ACC, sender, receiver, amount);
}
// Perform Transactions Transfer money to another account
void transferMoney(BST& ACC, Account* sender, Account* receiver, long long amount) {
	// Perform transfer
	long long senderPreviousBalance = sender->balance;
	long long receiverPreviousBalance = receiver->balance;

	sender->balance -= amount;
	receiver->balance += amount;

	ofstream write;
	ifstream read("TransactionHistory.txt");
	if (read.good()) {
		read.close();
		write.open("TransactionHistory.txt", ios::app);
	}
	else {
		write.open("TransactionHistory.txt", ios::out);
	}
	read.close();
	senderStack.push(sender->AccNo);
	positionStack.push(write.tellp());
	time_t now = time(0);
	write << "Transaction " << "From " << sender->AccNo << " To " << receiver->AccNo << " " << amount << " " << ctime(&now);
	write.close();
	cout << "==============================================" << endl;
	cout << "   Transfer Successful!" << endl;
	cout << "   Transferred: " << amount << " to " << receiver->Fname << " " << receiver->Lname << endl;
	cout << "   New Balance: " << sender->balance << endl;
	cout << "==============================================" << endl;
	UpdateFile(ACC, receiver);
	UpdateFile(ACC, sender);

}

// Withdraw Money from Account
void withdraw(BST& ACC, Account* user) {
	long long amount;
	cout << "   Enter withdraw amount: ";
	cin >> amount;
	int tr = 0;
	while (amount <= 0 || amount > user->balance) {
		system("cls");
		cout << "Invalid amount!" << endl;
		withdraw(ACC, user);
	}
	long long previousBalance = user->balance;
	user->balance -= amount;
	cout << "   withdraw successful!" << endl;
	cout << "   New Balance: " << user->balance << endl;
	ofstream write;
	//write transaction in file
	ifstream read("DepositHistory.txt");
	if (read.good()) {
		read.close();
		write.open("DepositHistory.txt", ios::app);
	}
	else {
		write.open("DepositHistory.txt", ios::out);
	}
	read.close();
	time_t now = time(0);
	write << user->AccNo << " Withdraw " << amount << " " << "newbalance " << user->balance << " " << ctime(&now);
	write.close();
}

// this function reverse the process of transaction
void undoLastTransaction(BST& ACC, Account* user) {

	if (senderStack.empty() || positionStack.empty()) {
		cout << "No transactions to undo!" << endl;
		return;
	}
	stack<string> sentem;
	stack<long long> postem;
	long long pos;
	bool found = false;

	while (!senderStack.empty() && !positionStack.empty()) {
		string tem = senderStack.top();
		long long tempos = positionStack.top();
		senderStack.pop();
		positionStack.pop();
		if (user->AccNo == tem && found == false) {
			pos = tempos;
			found = true;
		}
		sentem.push(tem);
		postem.push(tempos);
	}
	while (!sentem.empty() && !postem.empty()) {
		senderStack.push(sentem.top());
		positionStack.push(postem.top());
		sentem.pop();
		postem.pop();
	}
	if (!found) {
		cout << "No transaction found for this user!" << endl;
		return;
	}
	string type, From, To, day, month, Time;
	int date, year;
	long long amount;
	ifstream read("TransactionHistory.txt");
	read.seekg(pos);
	if (read.is_open()) {
		read >> type >> type >> From >> type >> To >> amount >> day >> month >> date >> Time >> year;
	}
	read.close();
	Account* rece = ACC.searchAccountByNumber(To);
	transferMoney(ACC, rece, user, amount);
}

// Update file
void UpdateFile(BST& ACC, Account* user) {
	long long Balance;
	string AccNo, Password, Phone, Fname, Lname, Email;
	ifstream read("Accounts.txt");
	ofstream write("Update.txt", ios::out);
	string extra;
	if (read.is_open()) {
		getline(read, extra);
		write << extra << endl;
		while (read >> AccNo >> Password >> Phone >> Balance >> Fname >> Lname >> Email) {
			if (user->AccNo == AccNo) {
				write << user->AccNo << "  " << user->password << "  " << Phone << "  " << user->balance <<
					"         " << user->Fname << " " << user->Lname << "   " << Email << endl;
			}
			else {
				write << AccNo << "  " << Password << "  " << Phone << "  " <<
					Balance << "         " << Fname << " " << Lname << "   " << Email << endl;

			}
		}
		read.close();
		write.close();
		remove("Accounts.txt");
		rename("Update.txt", "Accounts.txt");
	}
}

//view history
void viewHistory(TransactionHistory& history, TransactionHistory& historydeposit) {
	int choice;
	cout << "           1. Transaction History " << endl;
	cout << "           2. Deposit/Withdraw History " << endl;
	cout << "Enter your Choice : ";
	cin >> choice;
	while (choice != 1 && choice != 2) {
		cout << "Invalid Choice" << endl;
		cout << "Enter Again : " << endl;
	}
	if (choice == 1) {
		history.display();
	}
	else {
		historydeposit.display();
	}


}
// LogedIN Account Menu
void accountMenu(BST& ACC, Account* user) {
	TransactionHistory historydeposit;
	TransactionHistory history;

	historydeposit.loadDepositWithdraw("DepositHistory.txt", user->AccNo);
	history.loadTransfers("TransactionHistory.txt", user->AccNo);

	int choice;
	// capitalize name
	string name = user->Fname;
	for (int i = 0; i < name.length(); i++) {
		if (name[i] >= 'a' && name[i] <= 'z') {
			name[i] -= 32;
		}
	}

	system("cls");
	cout << "==============================================" << endl;
	cout << "        WELCOME   " << name << "           " << endl;
	cout << "==============================================" << endl;
	cout << "       1. Check Balance" << endl;
	cout << "       2. Deposit Money" << endl;
	cout << "       3. Withdraw Money" << endl;
	cout << "       4. Send Money" << endl;
	cout << "       5. View Transaction History" << endl;
	cout << "       6. Undo Last Transaction" << endl;
	cout << "       7. Logout" << endl;
	cout << "----------------------------------------------" << endl;
	do {
		cout << "Enter choice: ";
		cin >> choice;
		cout << "----------------------------------------------" << endl;
		if (choice == 1) {
			cout << endl << "   Current Balance: " << user->balance << endl;
		}
		else if (choice == 2) {
			deposit(ACC, user);
			UpdateFile(ACC, user);
		}
		else if (choice == 3) {
			withdraw(ACC, user);
			UpdateFile(ACC, user);
		}
		else if (choice == 4) {
			sendMoney(ACC, user);
			UpdateFile(ACC, user);
		}
		else if (choice == 5) {
			viewHistory(history, historydeposit);
		}
		else if (choice == 6) {
			undoLastTransaction(ACC, user);
		}
		else if (choice == 7) {
			break;
		}
		else {
			cout << "Invalid choice!" << endl;
		}
	} while (choice != 7);
}


// Login function
void loginInterface(BST& ACC) {
	system("cls");
	string accNo, password;
	cout << "==============================================" << endl;
	cout << "                 LOGIN PANEL                  " << endl;
	cout << "==============================================" << endl << endl;
	cout << "       Enter Account Number : ";
	cin >> accNo;
	cout << "       Enter Password : ";
	cin >> password;
	password = encryptPassword(password);
	Account* user = ACC.searchAccount(accNo, password);
	if (user != nullptr) {
		accountMenu(ACC, user);
	}
	else {
		cout << endl << "Invalid Account Number or Password!" << endl;
		char choice;
		cout << "Enter y/Y to try again : ";
		cin >> choice;
		if (choice == 'y' || choice == 'Y') {
			loginInterface(ACC);
		}
	}
}

// Only the Interface of create Account
void createAccountInterface(BST& ACC) {
	string Fname, Lname, email, phone;
	string password, AccNo;
	char choice;
	double balance = 100.00;

	system("cls");

	cout << "==============================================" << endl;
	cout << "              CREATE NEW ACCOUNT               " << endl;
	cout << "==============================================" << endl << endl;

	cout << "       Enter First Name : ";
	cin >> Fname;
	cout << "       Enter Last Name : ";
	cin >> Lname;
	// check to enter valid name
	while (!iscorrectName(Fname) || !iscorrectName(Lname)) {
		cout << "----------------------------------------------" << endl;
		cout << "Invalid Name  " << endl;
		cout << "----------------------------------------------" << endl;
		cout << "       Enter First Name : ";
		cin >> Fname;
		cout << "       Enter Last Name : ";
		cin >> Lname;
	}
	cout << "       Enter Email Address : ";
	cin >> email;
	// check to enter valid email
	while (!isCorrectEmail(email)) {
		cout << endl;
		cout << "----------------------------------------------" << endl;
		cout << "Invalid Email Address  " << endl;
		cout << "----------------------------------------------" << endl;
		cout << "       Enter  Email Address : ";
		cin >> email;
	}

	cout << "       Enter Phone Number  : ";
	cin >> phone;
	// check to verify valid number
	while (!isCorrectPhone(phone)) {
		cout << endl;
		cout << "----------------------------------------------" << endl;
		cout << "Invalid Phone Number " << endl;
		cout << "----------------------------------------------" << endl;
		cout << "       Enter Phone Number  : ";
		cin >> phone;
	}

	cout << endl;
	cout << "----------------------------------------------" << endl;
	cout << "   PASSWORD SETUP  " << endl;
	cout << "----------------------------------------------" << endl;

	cout << "Do you want a strong password suggestion? (Y/N): ";
	cin >> choice;
	cin.ignore();
	if (choice == 'Y' || choice == 'y') {
		password = generateStrongPassword();
		cout << endl;
		cout << "Suggested Strong Password:" << endl;
		cout << ">> " << password << endl;
		cout << endl;

		cout << "Do you want to use this password? (Y/N): ";
		cin >> choice;
		cin.ignore();
		if (choice == 'Y' || choice == 'y') {
			cout << "Strong password selected." << endl;
		}
		else {
			cout << "   Enter your own password: ";
			cin >> password;
		}
	}
	else {
		cout << "   Enter your own password: ";
		cin >> password;
	}
	password = encryptPassword(password);
	cout << endl;
	cout << "==============================================" << endl;
	cout << "   ACCOUNT CREATED SUCCESSFULLY!" << endl;
	cout << "==============================================" << endl << endl;

	AccNo = generateAccNo(email + phone + password + Fname + Lname);
	//writing in file
	WriteInFile(AccNo, password, phone, balance, Fname, Lname, email);
	//make new account and inserting in BST
	Account* newUser = new Account(AccNo, Fname, Lname, password, balance);
	ACC.Insert(newUser);
	cout << "Account Summary:" << endl;
	cout << "   AccountNo  : " << AccNo << endl;
	cout << "   Name  : " << Fname << " " << Lname << endl;
	cout << "   Email : " << email << endl;
	cout << "   Phone : " << phone << endl;
	cout << "   Balance : " << balance << endl;

	cout << "Enter Y/y to continue... ";
	cin >> choice;
	if (choice != 'y' || choice != 'Y') {
		system("cls");
		cout << "==============================================" << endl;
		cout << "Account Created Succesfully ... " << endl;
	}

}
// main menu 
void UserChoice(BST& ACC) {
	system("cls");
	int choice;
	cout << endl;
	do {
		cout << "==============================================" << endl;
		cout << "    WELCOME TO BANKING TRANSACTION SYSTEM     " << endl;
		cout << "==============================================" << endl << endl;
		cout << "          1. Login" << endl;
		cout << "          2. Create Account" << endl;
		cout << "          3. Exit" << endl << endl;
		cout << "----------------------------------------------" << endl;
		cout << "Enter your choice: ";
		cin >> choice;
		cout << endl << "----------------------------------------------" << endl;
		if (choice == 1) {
			loginInterface(ACC);
			system("cls");
		}
		else if (choice == 2) {
			createAccountInterface(ACC);
		}
		else if (choice == 3) {
			cout << "Exiting system..." << endl;
			return;
		}
		else {
			system("cls");
			cout << endl << "----------------------------------------------" << endl;
			cout << "Invalid choice!" << endl;
		}
		cout << "==============================================" << endl;
	} while (choice != 3);
}


// this function scans th whole file and finds the last transaction and saves its position
void loadlastTransaction() {
	ifstream read("TransactionHistory.txt");
	string type, From, To, day, month, Time;
	int date, year;
	long long amount;
	long long pos;
	if (read.is_open()) {
		pos = read.tellg();
		while (read >> type >> type >> From >> type >> To >> amount >> day >> month >> date >> Time >> year) {
			senderStack.push(From);
			positionStack.push(pos);
			pos = read.tellg();
		}
	}
}
int main()
{
	BST ACC;
	loadFromFile(ACC);
	loadlastTransaction();
	UserChoice(ACC);
	cout << endl;
	cout << "==============================================" << endl;
	cout << "       Thanks for Using Our Services ... " << endl;
	return 0;
}
