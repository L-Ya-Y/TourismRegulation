#pragma once
#include<torch/torch.h>
#include<iomanip>
#include<ctime>
#include<vector>
#include<string>
#include<fstream>
#include<sstream>
#include<iostream>

struct TravelRecord {
	std::string username;   //数据所属用户名
	std::string gender;//性别
	int travel_month;//旅游所在月份
	int travel_year;//旅游所在年份
	std::string spot_name;//旅游的景点的名称
	std::string weather;//旅游时的天气情况
	std::string city;//旅游所在的城市
	double estimated_cost;//旅游的预计花费
	double spot_score;//对景点的评分
	double surround_score;//对景点周边的评分
};

void showUserDataMenu();

void travelDataEntry(const std::string& currentUser);

std::string getValidString(const std::string& prompt);
double getValidDouble(const std::string& prompt, double min, double max);
int getValidInt(const std::string& prompt, int min, int max);
std::string getValidWeather();

std::vector<TravelRecord> loadAllData(const std::string& filename);
void saveAllData(const std::string& filename,const std::vector<TravelRecord>& data);

void viewDataRecords(const std::string& currentUser);
void deleteDataRecord(const std::string& currentUser);
void viewAllUsersData();
void viewAllUsers();