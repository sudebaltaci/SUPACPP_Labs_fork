//declaring the functions
#pragma once

std::vector<std::string> Read(std::ifstream & data_file);

//question 7, overloading the Print function
void Print(std::vector<std::string> & data, int N);
void Print(std::vector<float> & data);
void Print(std::string & data);

std::vector<float> Magnitude(std::vector<std::string> & data);

std::string Fit(std::string inputfile, std::string errorfile); //question 6, modified at question 8

float Chi2(std::vector<std::string> & data, std::vector<std::string> & errors, float m, float c); //question 8

float Power(float x, int y); //question 9
std::vector<float> PowerData(std::vector<std::string> & data);

void Save(std::vector<float> & data, std::string filename); //question 10
void Save(std::string & data, std::string filename);