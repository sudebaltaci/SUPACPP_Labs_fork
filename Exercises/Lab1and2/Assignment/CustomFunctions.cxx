#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>

#include "CustomFunctions.h"

//question 1, printed the contents of the file line by line
//below code was part of question 1, now changed and implemented into the function for question 3
std::vector<std::string>
Read(std::ifstream & data_file){
    std::string line;
    std::vector<std::string> data;
    while (std::getline(data_file, line)) {
        //std::cout << line << std::endl;
        data.push_back(line);
        }
    return data;
    }

//question 2, putting x and y values into suitable containers and printing them
//below code was part of question 1, now changed and implemented into the function for question 3
void Print(std::vector<std::string> & data, int N) {    
    std::vector<float> x_data;
    std::vector<float> y_data;
    std::string line;

    for (int i = 1; i < data.size(); i++) { //first line is x,y so skipping it
        line = data[i];
        std::stringstream ss(line);
        float x, y;
        char comma;
        if (ss >> x >> comma >> y) {
            x_data.push_back(x);
            y_data.push_back(y);
        }
    }

    //warning the user that they exceeded the maximum number of data points
    if (N > x_data.size()) {
    std::cout << "N is larger than the total number of data points, printing only the first 5 lines." << std::endl;
    N = 5;
    }

    for (int i = 0; i < N; i++) {
        std::cout << x_data[i] << "," << y_data[i] << std::endl;
    }
}

//question 7, using overloads so Print function can have different objects as input
void Print(std::vector<float> & data) {
    for (int i = 0; i < data.size(); i++) {
        std::cout << data[i] << std::endl;
    }
}

void Print(std::string & data) {
    std::cout << "Best fitting straight line: " << data << std::endl;
}

//question 4, adding a function that calculates the magnitude
std::vector<float> Magnitude(std::vector<std::string> & data) {
    std::vector<float> x_data;
    std::vector<float> y_data;
    std::vector<float> magnitude_data;

    for (int i = 1; i < data.size(); i++) {
        std::stringstream ss(data[i]);
        float x, y;
        char comma;
        if (ss >> x >> comma >> y) {
            x_data.push_back(x);
            y_data.push_back(y);
        }
    }

    for (int i = 0; i < x_data.size(); i++) {
        float magnitude = std::sqrt(x_data[i]*x_data[i] + y_data[i]*y_data[i]);
        magnitude_data.push_back(magnitude);
    }

    //question 7, we use the Print function now so not needed anymore
    //std::cout << "Magnitude of (x, y):" << std::endl;
    //for (int i = 0; i < magnitude_data.size(); i++) {
    //    std::cout << magnitude_data[i] << std::endl;
    //}
    return magnitude_data;
}

//question 8
float Chi2(std::vector<std::string> & data, std::vector<std::string> & errors, float m, float c) {
    float chi_sq = 0;
    int n = 0;

    for (int i = 1; i < data.size() && i < errors.size(); i++) {
        std::stringstream data_ss(data[i]);
        std::stringstream error_ss(errors[i]);

        float x, y;
        float x_error, y_error;
        char comma;

        if (data_ss >> x >> comma >> y && comma == ',' && error_ss >> x_error >> comma >> y_error && comma == ',') {

            float y_fit = m*x + c;
            float residual = y - y_fit;

            if (y_error > 0) {
                chi_sq += (residual*residual)/(y_error*y_error);
                n++;
            }
        }
    }

    int ndof = n - 2; //there are 2 fitted parameters
    float chi_2_ndof = chi_sq/ndof;
    return chi_2_ndof;
}

//question 6, adding a function that fits a straight line to data using least squares method
std::string Fit(std::string inputfile, std::string errorfile) {
    std::ifstream data_file(inputfile);
    std::vector<std::string> data = Read(data_file);
    data_file.close();

    std::ifstream error_data_file(errorfile);
    std::vector<std::string> errors = Read(error_data_file);
    error_data_file.close();


    float sum_x = 0;
    float sum_y = 0;
    float sum_xy = 0;
    float sum_x2 = 0;
    int n = 0;

    for (int i = 1; i < data.size(); i++) {
        std::stringstream ss(data[i]);

        float x, y;
        char comma;

        if (ss >> x >> comma >> y && comma == ',') {
            sum_x += x;
            sum_y += y;
            sum_xy += x*y;
            sum_x2 += x*x;
            n++;
        }
    }

    float denominator = n*sum_x2 - sum_x*sum_x;
    float m = (n*sum_xy - sum_x*sum_y)/denominator;
    float c = (sum_y - m*sum_x)/n;
    float chi_2_ndof = Chi2(data, errors, m, c);

    std::ostringstream equation;
    equation << "y = " << m << "x" " + " << c << std::endl;
    equation << "Chi^2 / nDOF = " << chi_2_ndof;
    std::string result = equation.str();
    
    //question 7, we have the Print function now
    //std::cout << "Here is the fit: " << result << std::endl;

    //removing after question 10 since we now have a Save function
    //std::ofstream output_file("FitFunction.txt");
    //output_file << result << std::endl;

    return result;
}

//question 9, defining a power function using recursion
float Power(float x, int y) {
    if (y == 0) {
        return 1;
    }
    return x * Power(x, y - 1);
}

//question 9, defining a function that allows me to calculate x^y based on the input file
std::vector<float> PowerData(std::vector<std::string> & data) {
    std::vector<float> power_data;

    for (int i = 1; i < data.size(); i++) {
        std::stringstream ss(data[i]);

        float x, y;
        char comma;

        if (ss >> x >> comma >> y && comma == ',') {

            int rounded_y = static_cast<int>(std::round(y)); //I ended up looking up for static_cast online
            float result = Power(x, rounded_y);
            power_data.push_back(result);
        }
    }
    return power_data;
}

//question 10, saving vector results
void Save(std::vector<float> & data, std::string filename) {
    std::ofstream output_file(filename);
    for (int i = 0; i < data.size(); i++) {
        output_file << data[i] << std::endl;
        }
    output_file.close();
}

//question 10, saving string results
void Save(std::string & data, std::string filename) {
    std::ofstream output_file(filename);
    output_file << data << std::endl;
    output_file.close();
}