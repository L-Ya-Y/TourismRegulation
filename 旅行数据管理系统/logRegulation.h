#pragma once
#include<string>
#include<ctime>
#include<iostream>
#include"utils.h"

void logAction(const std::string& username, const std::string& action, const std::string& result);
void viewLogs();
void clearLogs();
int countLogs();

void showLogMenu();
