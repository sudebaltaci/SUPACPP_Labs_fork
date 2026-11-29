#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>

#include "CustomFunctions.h"

    //0. checked if the file was opened successfully following code from Lecture 1
    //data_file.open(inputfile); 
    //if (!data_file.is_open()){
    //    std::cout << "Error " << std::endl;
    //    return -1;
    //}
    //else {
    //   std::cout << "Success " << std::endl;
    //}
    //data_file.close();

int main(){
    std::string inputfile = "/workspaces/SUPACPP_Labs_fork/Exercises/Lab1and2/input2D_float.txt";
    std::string errorfile = "/workspaces/SUPACPP_Labs_fork/Exercises/Lab1and2/error2D_float.txt";
    std::ifstream data_file(inputfile);
    std::ifstream error_file(errorfile);
    
    //Read function
    std::vector<std::string> data = Read(data_file);

    data_file.close();

    int function;
    std::string again = "Yes";

    while (again == "Yes") {
        std::cout << "Please specify which function you would like to use:" << std::endl;
        std::cout << "Enter 1 for Print" << std::endl;
        std::cout << "Enter 2 for Magnitude" << std::endl;
        std::cout << "Enter 3 for Fit" << std::endl;
        std::cout << "Enter 4 for Power" << std::endl;
        std::cin >> function;

//question 11, adding switch statement, before I had if/else statements
    switch (function) {
        case 1: { //Print function
            int N;
            std::cout << "Please specify how many data points you would like to see:";
            std::cin >> N;
            Print(data, N);
        break;
        }

        case 2: { //Magnitude function
            std::vector<float> magnitudes = Magnitude(data);
            Print(magnitudes);
            Save(magnitudes, "Magnitudes.txt");
        break;
        }

        case 3: { //Fit function
            std::string equation = Fit(inputfile, errorfile);
            Print(equation);
            Save(equation, "FitFunction.txt");
        break;
        }

        case 4: { //Power function
            std::vector<float> power_values = PowerData(data);
            Print(power_values);
            Save(power_values, "Powers.txt");
        break;
        }
    }

        std::cout << "Would you like to perform another action? Enter Yes or No: ";
        std::cin >> again;
    }

    std::cout << "Exiting programme" << std::endl;

    return 0;
}