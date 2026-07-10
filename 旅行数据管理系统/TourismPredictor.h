#pragma once
#include<torch/torch.h>
#include<string>
#include<vector>
#include<fstream>
#include<sstream>
#include<iomanip>
#include<iostream>
#include<unordered_map>

struct TourismPredictorImpl : torch::nn::Module {
	torch::nn::Linear fc1{ nullptr }, fc2{ nullptr }, fc3{ nullptr };

	TourismPredictorImpl() {
		fc1 = register_module("fc1",torch::nn::Linear(5,64));
		fc2 = register_module("fc2", torch::nn::Linear(64, 32));
		fc3 = register_module("fc3",torch::nn::Linear(32,3));
	}

	torch::Tensor forward(torch::Tensor x) {
		x = torch::relu(fc1->forward(x));
		x = torch::relu(fc2->forward(x));
		x = fc3->forward(x);
		return x;
	}
};

TORCH_MODULE(TourismPredictor);

class DataProcessor {
public:
	std::tuple<torch::Tensor, torch::Tensor>loadAndProcessData(const std::string& filename);
	std::tuple<torch::Tensor, torch::Tensor>loadAndProcessUserData(const std::string& filename, const std::string& username);

	float getGenderValue(const std::string& gender);
	float getWeatherValue(const std::string& weather);
	float getSpotValue(const std::string& spotname);
	std::unordered_map<std::string, float> spotNameMap;
	float nextSpotId = 1.0f;

};

class ModelTrainer {
public:
	void trainAndSave(TourismPredictor& model,const std::string& csvPath,const std::string& savePath,int epochs=1000);
	void trainAndSaveForUser(TourismPredictor& model,const std::string& csvPath,const std::string& savePath,const std::string& username,int epochs=1000);

	bool loadModel(TourismPredictor& model,const std::string& savePath);

};