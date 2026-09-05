# portia
A lightweight, header-based C++ math library .

## Features
- **Vector Types**: `pVector2`, `pVector3`, `pVector4`
- **Matrix**: `pMatrix4` (4x4 transformation matrices)
- **Quaternion**: `pQuaternion` (rotation representation)
- **constexpr** support for compile-time calculations (C++20)


## Files
```
portia/
├── src/
│   ├── portia.hpp      # Main header with declarations
│   ├── portia.inl      # Inline implementations
│   └── portia.cpp      # Function implementations
└── example.cpp        # Usage examples
```

## Requirements
- **C++20** or later
- Compiler: GCC 10+, Clang 12+, MSVC 2022+

## Quick Start
### Basic Usage

```cpp
#include "portia.hpp"
using namespace portia;

// Vectors
pVector3 position(1.0f, 2.0f, 3.0f);
pVector3 velocity(0.5f, 0.0f, -1.0f);
pVector3 result = position + velocity * 2.0f;

// Dot and cross products
float dot = DotProduct(position,velocity);
pVector3 normal = Normalized(CrossProduct(position,velocity));

// Matrices
pMatrix4 translation = Translate(pVector3(5.0f, 0.0f, 0.0f));
pMatrix4 rotation = Rotate(45.0f, pVector3(0.0f, 1.0f, 0.0f));
pMatrix4 transform = translation * rotation;

// Quaternions
pQuaternion q = from_AxisAngle(pVector3(0, 1, 0), 3.14159f / 4);
pVector3 rotated = Vec_Rotate(q,pVector3(1, 0, 0));
```

### Compilation

**GCC/MinGW:**

```bash
g++ -std=c++20 example.cpp portia.cpp -o example
```

**MSVC:**

```bash
cl /std:c++20 example.cpp portia.cpp
```

**CMake:**

```cmake
add_executable(example example.cpp portia.cpp)
target_compile_features(example PRIVATE cxx_std_20)
```

## Overview
### pVector2 / pVector3 / pVector4

```cpp
// Construction
pVector3 v1(1.0f, 2.0f, 3.0f);
pVector3 v2{x, y, z};

// Operations
v1 + v2              // Addition
v1 - v2              // Subtraction
v1 * 2.0f            // Scalar multiplication
v1 / 2.0f            // Scalar division

// Methods
DotProduct(v1,v2)           // Dot product
CrossProduct(v1,v2)         // Cross product (vec3 only)
v1.Length()          // Magnitude
Normalized(v1)       // Unit vector

```

### pMatrix4

```cpp
// Construction
pMatrix4 I = identity();                    // Identity matrix
pMatrix4 m{1, 0, 0, 0, ...};         // From values

// Transformations
Translate(pVector3)                   // Translation matrix
Rotate(angle, axis)                   // Rotation matrix
Scale(pVector3)                       // Scale matrix

// Operations
m1 * m2                               // Matrix multiplication
m * vector                            // Transform vector
a = Transpose(m)                         // Transpose
b = Inverse(m)                           // Inverse (if exists)
```

### pQuaternion

```cpp
// Construction
pQuaternion q(w, x, y, z);           // Direct construction
from_AxisAngle(axis, angle)          // From axis-angle


// Operations
q1 * q2                               // Quaternion multiplication
q= QConjugate(q1)                         // Conjugate
q = QNormalize()                         // Unit quaternion
v = Vec_Rotate(q,vector)                      // Rotate a vector
q = to_pMatrix4(q)                          // Convert to matrix
```




## Building the Library
### As a static library:

```bash
g++ -std=c++20 -c portia.cpp -o portia.o
ar rcs libportia.a portia.o
g++ -std=c++20 your_code.cpp -L. -lportia -o your_program
```


## Contributing
[pNewton](https://github.com/mayankbairagi0312/pNewton)


## Contact
[mayankbairagi0312](https://github.com/mayankbairagi0312)
