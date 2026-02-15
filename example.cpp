#include "src/nMath.hpp"
#include <iostream>
 
int main() {     
    nMath::nVector3 v1(1.0f, 2.0f, 3.0f);     
    nMath::nVector3 v2(4.0f, 5.0f, 6.0f);      
    nMath::nVector3 v3 = v1 + v2; // Vector addition  
		     
		auto identity = nMath::Identity();     // identity matrix 
    auto translation = nMath::Translate(v2);      // mat4 translation
    auto q = nMath::from_AxisAngle(nMath::nVector3(0, 1, 0), nMath::PI/2);  //quaternion from axis angle      
		auto rotated = nMath::Rotate(nMath::Radians(60),v1);  //vector rotation      
    
		return 0; }
