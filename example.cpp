#include "src/portia.hpp"
#include <iostream>
 
int main() {     
    portia::pVector3 v1(1.0f, 2.0f, 3.0f);     
    portia::pVector3 v2(4.0f, 5.0f, 6.0f);      
    portia::pVector3 v3 = v1 + v2; // Vector addition  
		     
		auto identity = portia::Identity();     // identity matrix 
    auto translation = portia::Translate(v2);      // mat4 translation
    auto q = portia::from_AxisAngle(portia::pVector3(0, 1, 0), portia::PI/2);  //quaternion from axis angle      
		auto rotated = portia::Rotate(portia::Radians(60),v1);  //vector rotation      
    
		return 0; }
