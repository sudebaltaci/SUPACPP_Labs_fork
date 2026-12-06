//Step 3: adding new distributions
#pragma once
#include "FiniteFunctions.h"

class Gaussian : public FiniteFunction {
public:
    Gaussian(double range_min, double range_max, std::string outfile, double mu, double sigma);
    virtual double callFunction(double x) override;

private:
    double m_Mu;
    double m_Sigma;
};

class CauchyLorentz : public FiniteFunction {
public:
    CauchyLorentz(double range_min, double range_max, std::string outfile, double x0, double gamma);
    virtual double callFunction(double x) override;

private:
    double m_X0;
    double m_Gamma;
};

class CrystalBall : public FiniteFunction {
public:
    CrystalBall(double range_min, double range_max, std::string outfile, double mu, double sigma, double alpha, double n);
    double callFunction(double x) override;

private:
    double m_Mu;
    double m_Sigma;
    double m_Alpha;
    double m_N;
    double m_A;
    double m_B;
    double m_Norm;
};
