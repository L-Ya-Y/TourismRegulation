#pragma once
#include<iostream>
#include<string>
#include"utils.h"
#include"TourismPredictor.h"

void showDataPredictionMenu();

void trainModel();
void PredictTour(const std::string& currentUser);
void loadCurrentModel();
void PredictScores(const std::string& currentUser);
void trainUserModel(const std::string& currentUser);