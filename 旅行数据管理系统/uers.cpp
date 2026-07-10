#include "users.h"
#include"utils.h"

using namespace std;
UserManagement::UserManagement() {
	ifstream file(filePath);
	if (!file) {
		ofstream newFile(filePath);
		newFile.close();
	}
	file.close();
}

bool UserManagement::isUserExists(const string& username) {
	ifstream file(filePath);
	string line;
	while (getline(file, line)) {
		istringstream iss(line);
		string storedUsername;
		iss >> storedUsername;
		if (storedUsername == username) {
			file.close();
			return true; // User exists
		}
	}
	file.close();
	return false; // User does not exist
}

bool UserManagement::registerUser(const string& username, const string& password) {
	if (isUserExists(username)) {
		return false; // User already exists
	}
	string encryptedPass = csesarEncrypt(password, 3);
	ofstream file(filePath, ios::app);
	file << username << " " << encryptedPass << endl;
	file.close();
	return true;
}

bool UserManagement::loginUser(const string& username, const string& password) {
	ifstream file(filePath);
	string line;
	while (getline(file, line)) {
		istringstream iss(line);
		string storedUsername, storedEncryptedPass;
		iss >> storedUsername >> storedEncryptedPass;
		string decryptedPass = csesarDecrypt(storedEncryptedPass, 3);
		if (storedUsername == username && decryptedPass == password) {
			file.close();
			return true; // Login successful
		}
	}
	file.close();
	return false; // Login failed
}

