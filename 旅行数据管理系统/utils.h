#pragma once
#ifndef UTILS_H
#define UTILS_H

#include<string>
#include<ctime>
#include"users.h"


void clearScreen();
void pauseScreen();
void printSeparator();
void printTitle(const std::string& title);

int safeGetInt();//安全获取整数
std::string safeGetString();//安全获取字符串

bool confirmAction(const std::string& prompt);//确认操作

std::string csesarEncrypt(const std::string& text, int shift);//凯撒加密
std::string csesarDecrypt(const std::string& text, int shift);//凯撒解密

void saveUserToFile(const User& user, const std::string& filename);//保存用户到文件
bool verifyUser(const std::string& username, const std::string& password);//验证用户

std::string getCurrentDateTime();//获取当前日期和时间

#endif