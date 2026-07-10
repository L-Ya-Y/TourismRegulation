#pragma once
#include<string>
#include<fstream>
#include<vector>
#include<iostream>
#include<sstream>
using namespace std;

struct User {
	string username;
	string password;
};

class UserManagement {
private:
	string filePath = "user.txt";
public:
	UserManagement();
	
	bool registerUser(const string& username, const string& password);

	bool loginUser(const string& username, const string& password);

	bool isUserExists(const string& username);
};