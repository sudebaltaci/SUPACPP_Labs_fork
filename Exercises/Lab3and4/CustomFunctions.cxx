//Step 3: adding new distributions
#include <cmath>
#include <numbers>
#include <stdexcept>
#include <iostream>

#include "CustomFunctions.h"

Gaussian::Gaussian(double range_min, double range_max, std::string outfile, double mu, double sigma)
    : FiniteFunction(range_min, range_max, outfile)
{
    m_Mu = mu;
    m_Sigma = sigma;
}
double Gaussian::callFunction(double x) {
    return exp(-0.5*pow((x-m_Mu)/m_Sigma, 2));
}    

CauchyLorentz::CauchyLorentz(double range_min, double range_max, std::string outfile, double x0, double gamma)
    : FiniteFunction(range_min, range_max, outfile)
{
    m_X0 = x0;
    m_Gamma = gamma;
}
double CauchyLorentz::callFunction(double x) {
    return (1.0/(std::numbers::pi*m_Gamma))/(1.0 + pow((x-m_X0)/m_Gamma, 2));
}

CrystalBall::CrystalBall(double range_min, double range_max, std::string outfile, double mu, double sigma, double alpha, double n)
    : FiniteFunction(range_min, range_max, outfile)
{
    m_Mu = mu;
    m_Sigma = sigma;
    m_Alpha = alpha;
    m_N = n;
   
    double absAlpha = std::abs(m_Alpha);

    m_A = pow(m_N/absAlpha, m_N)*exp(-0.5*absAlpha*absAlpha);
    m_B = m_N/absAlpha - absAlpha;
    
    double C = (m_N/(absAlpha*(m_N-1)))*exp(-0.5*absAlpha*absAlpha);
    double D = sqrt(std::numbers::pi/2.0) * (1.0 + erf(absAlpha/sqrt(2.0)));

    m_Norm = 1.0/(m_Sigma*(C+D));
}
double CrystalBall::callFunction(double x) {
    double t = (x-m_Mu)/m_Sigma;
    if (t > -m_Alpha) {
        return m_Norm*exp(-0.5*t*t);
    }
    else {
        return m_Norm*m_A*pow(m_B-t, -m_N);

    }
}