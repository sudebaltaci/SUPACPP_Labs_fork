//Sude Baltaci
//5 December 2026

//Step 1: plotting the MysteryData and the default function from FiniteFunctions.cxx
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

#include "FiniteFunctions.h"
#include "CustomFunctions.h"

int main() {
    std::string filename = "Outputs/data/MysteryData01421.txt";
    std::vector<double> data;
    std::ifstream infile(filename);

    //checked if the file was opened successfully following code from Lecture 1
    //data_file.open(inputfile); 
    //if (!data_file.is_open()){
    //    std::cout << "Error " << std::endl;
    //    return -1;
    //}
    //else {
    //   std::cout << "Success " << std::endl;
    //}
    //data_file.close();

    int Nsamples = 100000; //Step 4: Adding new lines for Sampling

    double value;

    while (infile >> value) {
        data.push_back(value);
    }

    infile.close();

    //FiniteFunction function(-10, 10, "Plot1"); //Plot1: normalisation wrong
    FiniteFunction function(-10, 10, "Plot1_Normalised");
    function.plotFunction(); //plotting default function
    function.plotData(data, 50, true); //plotting MysteryData

//Step 2: Fix the normalisation
//Step 3: plotting the new distributions
    Gaussian gaussian(-10, 10, "Gaussian", 0, 3);
    gaussian.plotFunction();
    gaussian.plotData(data, 50, true);

    CauchyLorentz cauchylorentz(-10, 10, "Cauchy-Lorentz", 0, 3);
    cauchylorentz.plotFunction();
    cauchylorentz.plotData(data, 50, true);

    CrystalBall crystalball(-10, 10, "Crystal Ball", 0, 3, 1.5, 3);
    crystalball.plotFunction();
    crystalball.plotData(data, 50, true);

    //Added in Step 4 for Sampling
    //std::vector<double> GaussianSample = gaussian.Sample(Nsamples, 0.5);
    std::vector<double> GaussianSample = gaussian.Sample(Nsamples, 1); //Trying a new width
    gaussian.plotData(GaussianSample, 50, false);

    //std::vector<double> CauchyLorentzSample = cauchylorentz.Sample(Nsamples, 0.5);
    std::vector<double> CauchyLorentzSample = cauchylorentz.Sample(Nsamples, 1); //Trying a new width
    cauchylorentz.plotData(CauchyLorentzSample, 50, false);

    //std::vector<double> CrystalBallSample = crystalball.Sample(Nsamples, 0.5);
    std::vector<double> CrystalBallSample = crystalball.Sample(Nsamples, 1); //Trying a new width
    crystalball.plotData(CrystalBallSample, 50, false);

    return 0;

}

//Tested a couple different variables for the distributions until they matched the height/shape of the Mystery Data
//End of Step 3: Values were most likely sampled from a Gaussian distribution

//End of Step 4: The metropolis algorithm seems to work well for simple tasks like this. 
//Although the tails of the Crystal Ball and the Cauchy-Lorentz distributions are not fitted very well, sampled data follow the overall distribution closely.
//Adjusted the width from 0.5 to 1, which improved the sampling performance. Now the sampled data fit better, especially improved on the tails.