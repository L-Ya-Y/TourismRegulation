#include"utils.h"
#include<iostream>
#include<cstdlib>
#include<limits>
#include<sstream>
#include<iomanip>
#include<fstream>
#include<vector>
#include<ctime>

using namespace std;

void clearScreen() {
	system("cls");
}

void pauseScreen() {
	cout << "\n请按任意键继续...";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.get();
}

void printTitle(const string& title) {
	cout << "      " << title << endl;
	printSeparator();
}

int safeGetInt() {
	int num;
	while (!(cin>>num)) {
		cout << "输入无效，请输入一个整数：";
		cin.clear();//清除错误标志
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
	return num;
}

string safeGetString() {
	string str;
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	getline(cin, str);
	return str;
}

bool confirmAction(const string& prompt) {
	cout << prompt << " (y/n): ";
	char choice;
	cin >> choice;
	return (choice == 'y' || choice == 'Y');
}

string csesarEncrypt(const string& text, int shift) {
	string result = "";
	for (char c : text) {
		if (isalpha(c)) {
			char base = islower(c) ? 'a' : 'A';
			result += static_cast<char>(base + (c - base + shift) % 26);
		}
		else {
			result += c;
		}
	}
	return result;
}

string csesarDecrypt(const string& text, int shift) {
	return csesarEncrypt(text, 26 - shift);
}

void saveUserToFile(const User& user, const string& filename) {
	ofstream file(filename, ios::app);
	if (file.is_open()) {
		file << user.username << " " << user.password << endl;
		file.close();
	}
	else {
		cerr << "无法打开文件: " << filename << endl;
	}
}

vector<User>loadUsersFromFile() {
	vector<User> users;
	ifstream file("user.txt");
	if (file.is_open()) {
		string line;
		while (getline(file, line)) {
			istringstream iss(line);
			User user;
			if (iss >> user.username >> user.password) {
				users.push_back(user);
			}
		}
		file.close();
	}
	else {
		cerr << "无法打开文件: user.txt" << endl;
	}
	return users;
}

bool verifyUser(const string& username, const string& password) {
	vector<User> users = loadUsersFromFile();
	for (const User& user : users) {
		if (user.username == username && user.password == password) {
			return true;
		}
	}
	return false;
}

string getCurrentDateTime() {
	time_t now = time(0);
	struct tm tstruct;
	char buf[80];
	localtime_s(&tstruct, &now);
	strftime(buf, sizeof(buf), "%Y-%m-%d %X", &tstruct);
	return std::string(buf);
}

void printSeparator() {
	cout << "==========================================" << endl;
}