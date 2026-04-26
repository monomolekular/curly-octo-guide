#include <iostream>
#include <math.h>
#include <iomanip>

double f(double x){
    return std::pow(4,x)-5*x-2;
}

double fder(double x){
    return std::pow(4,x) * std::log(4)-5;
}

double phi1(double x){
    return (std::pow(4,x)-2)/5;
}

double phi2(double x){
    return std::log(5*x+2)/std::log(4);
}

int sign(double val){
    return std::copysign(1.0, val);
}

void halfDivision(double a, double b, double epsilon, double pr){
    double delta;
    double c;
    while(std::abs(b-a) > epsilon){
        c = (a+b)/2;
        if(sign(f(c)) == sign(f(a))) a = c;
        else b = c;
        delta = f(c);
        std::cout << std::setprecision(pr) << '|' << delta << '|' << '\n';
    }
    std::cout << "Possible answer halfDivision: " << c << " | " << "f(x) = "<< delta <<'\n'<<'\n';
}

void simpleIt1(double x_0, double epsilon, double pr){
    std::cout << "[-1;0]: \n";
    double x_last=phi1(x_0);
    double x_curr;
    double delta;
    do{
        x_curr = phi1(x_last);
        delta = x_curr-x_last;
        x_last = x_curr;
        std::cout << std::setprecision(pr) << '|' << delta << '|' << '\n';
    } while (std::abs(delta) > epsilon);
    std::cout << "Possible answer simpleIt: " << x_curr << " | " << "f(x) = "<< f(x_curr) <<'\n'<<'\n';
}

void simpleIt2(double x_0, double epsilon, double pr){
    std::cout << "[1;2]: \n";
    double x_last=phi2(x_0);
    double x_curr;
    double delta;
    do{
        x_curr = phi2(x_last);
        delta = x_curr-x_last;
        x_last = x_curr;
        std::cout << std::setprecision(pr) << '|' << delta << '|' << '\n';
    } while (std::abs(delta) > epsilon);
    std::cout << "Possible answer simpleIt: " << x_curr << " | " << "f(x) = "<< f(x_curr) <<'\n'<<'\n';
}

int main(){
    //f(x) = 4^x-5x-2
    //f'(x) = 4^x*ln4-5
    //f"(x) = 4^x*(ln4)^2
    double epsilon = 1e-6;
    double pr = 6;
    std::cout << "---Newthon method---\n\n";
    //Ньютон
    for(double x_start : {0.0, 2.0}){
        double x_last;
        double x_curr = x_start;
        double delta;
        do {
            x_last = x_curr;
            x_curr = x_last - f(x_last) / fder(x_last);
            delta = x_curr - x_last;
            std::cout << std::setprecision(pr) << '|' << delta << '|' << '\n';
        } while (std::abs(delta) > epsilon);

        std::cout << "Possible answer: " << x_curr << " | " << "f(x) = "<< f(x_curr) <<'\n'<<'\n';
    }
    std::cout << "---Secant method---\n\n";
    //Метод секущих
    for(double x_start : {0.0, 2.0}){
        double x_last2 = x_start; //x^(k-1)
        double x_last = x_last2 - f(x_last2) / fder(x_last2); //x^(k)
        double x_curr;
        double delta;
        do {
            x_curr = x_last - f(x_last)*(x_last-x_last2)/(f(x_last)-f(x_last2));
            delta = x_curr - x_last;
            x_last2 = x_last;
            x_last = x_curr;
            std::cout << std::setprecision(pr) << '|' << delta << '|' << '\n';
        } while (std::abs(delta) > epsilon);

        std::cout << "Possible answer secant: " << x_curr << " | " << "f(x) = "<< f(x_curr) <<'\n'<<'\n';
    }
    //простые итерации
    std::cout << "---Simple iteration method---\n\n";

    simpleIt1(0,epsilon, pr);
    simpleIt2(1,epsilon, pr);

    //половинное деление
    std::cout << "---Half division method---\n\n";
    halfDivision(-1,0,epsilon, pr);
    halfDivision(1,2,epsilon, pr);


    return 0;
}
