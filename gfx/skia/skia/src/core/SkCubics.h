





#ifndef SkCubics_DEFINED
#define SkCubics_DEFINED

#include "include/core/SkSpan.h"

#include <cmath>





class SkCubics {
public:
    




    static int RootsReal(double A, double B, double C, double D,
                         double solution[3]);

    





    static int RootsValidT(double A, double B, double C, double D,
                           double solution[3]);


    







    static int BinarySearchRootsValidT(
            double A, double B, double C, double D, SkSpan<double, 3> solution);

    



    static double EvalAt(double A, double B, double C, double D, double t) {
        return std::fma(t, std::fma(t, std::fma(t, A, B), C), D);
    }

    static double EvalAt(SkSpan<const double, 4> coefficients, double t) {
        return EvalAt(coefficients[0], coefficients[1], coefficients[2], coefficients[3], t);
    }
};

#endif
