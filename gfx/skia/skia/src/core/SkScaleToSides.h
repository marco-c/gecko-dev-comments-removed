






#ifndef SkScaleToSides_DEFINED
#define SkScaleToSides_DEFINED

#include "include/core/SkScalar.h"
#include "include/core/SkTypes.h"

#include <algorithm>
#include <cmath>
#include <utility>

class SkScaleToSides {
public:
    
    
    
    
    static void AdjustRadii(
            double scale, SkScalar* a, SkScalar* b, SkScalar minCoord, SkScalar maxCoord) {
        SkASSERTF(scale <= 1.0 && scale > 0.0, "scale: %g", scale);
        const double limit =
                std::min((double)maxCoord - (double)minCoord, (double)(maxCoord - minCoord));

        if (scale < 1.0) {
            *a = (float)((double)*a * scale);
            *b = (float)((double)*b * scale);
        }

        
        
        
        if (maxCoord - *b < minCoord) {
            *b = nextafterf(maxCoord - minCoord, 0.0f);
        }
        if (minCoord + *a > maxCoord) {
            *a = nextafterf(maxCoord - minCoord, 0.0f);
        }

        if (*a + *b > limit) {
            float* minRadius = a;
            float* maxRadius = b;

            
            if (*minRadius > *maxRadius) {
                using std::swap;
                swap(minRadius, maxRadius);
            }

            
            
            
            
            float newMinRadius = *minRadius;

            float newMaxRadius = (float)(limit - newMinRadius);

            
            
            
            while (newMaxRadius + newMinRadius > limit && newMaxRadius > 0.0f) {
                newMaxRadius = nextafterf(newMaxRadius, 0.0f);
            }
            *maxRadius = newMaxRadius;
        }

        SkASSERTF(*a >= 0.0f && *b >= 0.0f, "a: %g, b: %g, limit: %g, scale: %g", *a, *b, limit,
                  scale);

        SkASSERTF(*a + *b <= limit,
                  "\nlimit: %.17f, sum: %.17f, a: %.10f, b: %.10f, scale: %.20f",
                  limit,
                  *a + *b,
                  *a,
                  *b,
                  scale);
    }
};
#endif 
