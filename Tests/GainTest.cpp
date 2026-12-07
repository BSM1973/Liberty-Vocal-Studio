#include "Gain.h"
#include <cmath>
int main() {
 using namespace liberty;
 if (std::abs(dbToGain(0.0f)-1.0f)>1e-6f) return 1;
 if (std::abs(dbToGain(-6.0206f)-0.5f)>1e-5f) return 2;
 if (std::abs(applyGain(0.5f,dbToGain(6.0206f))-1.0f)>1e-5f) return 3;
 if (applyGain(0.0f,2.0f)!=0.0f) return 4;
 return 0;
}
