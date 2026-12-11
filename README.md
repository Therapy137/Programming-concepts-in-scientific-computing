# EPFL - PCSC Project 5
#### Nikola Ljubisavljevic & Théo Brandl

The goal of this program is to calculate multidimensional integrals with different methods, either Midpoint, Trapezoidal 
or Cavalieri-Simpson.

$$
\int_\Omega \vec{f}(x_1, ... x_n) dx_1 ... dx_n \qquad \vec{f}(x_1, ... x_n) \in \mathbb{R^m}
$$

Where $n$ can be different than $m$.
# 1. How to compile the program

The program can either be compiled with g++ or with CMake. With g++, the syntax is the following:
```shell
g++ code.cpp lib/File.cpp lib/Grid.cpp lib/Point.cpp lib/Functions.cpp lib/Integration.cpp -o main_code
```

To compile the tests with CMake, go in the main folder (where there is code.cpp, ...) and use:

```shell
cmake .
make
```

This will create the executable `main_code` that you can then run. To see the documentation with Doxygen, simply go in the same folder as for cmake and use:
```shell
doxygen Doxyfile
```
The inline documentation is in the folder `docs/html/index.html`.

# 2. Illustrative Execution of the Program
We want to integrate a function

$$
    f : \mathbb{R}^n \rightarrow \mathbb{R}^m \quad n = 1,2,3 \quad m \in \mathbb{N}
$$

The program integrates the function over a finite disjoint union of multiple domains.
Two types of domains have been implemented: rectangular and spherical.

## 2.1 Domains implementation :

First, the program prompts the user for the ambient space dimension $n=1,2,3$ and the number $K \geq 1$ of domains in the union $\bigcup_{i=1}^K D_i \subset \mathbb{R^n}$,
where each $D_i$ is either a rectangular or a spherical domain. Note that the spherical case is available only for $n=2$ or $n=3$. 
**The program does not handle non-disjoint unions, in the event of overlap, the intersection regions are integrated as many times as 
the number of domains they belong to, which yields an incorrect result **.
For all domains, the program prompts the user for the following parameters, which depend on the type of domain:

### Rectangular grid

- **1D**: The interval $[x_1, x_2]$ and the number of subdivisions $N_x$.
- **2D**: The intervals $[x_1, x_2]$, $[y_1, y_2]$ and the numbers of subdivisions $N_x$ , $N_y$.
- **3D**: The intervals $[x_1, x_2]$, $[y_1, y_2]$, $[z_1, z_2]$ and the numbers of subdivisions $N_x$ , $N_y$ , $N_z$.

### Spherical grid

- **2D**: The coordinates of the center $(C_x, C_y)$, the radius $R$ and the numbers of subdivisions $N_x$ , $N_y$.
- **3D**: The coordinates of the center $(C_x, C_y, C_z)$, the radius $R$ and the numbers of subdivisions $N_x$ , $N_y$ , $N_z$.

## 2.2 Functions implementation :

We now need information on the function we want to integrate. The user gets asked the dimension of $f$, i.e. $m$. 
For each dimension, the user gets asked to input a literal expression of $f$. If in 2D or 3D, the user can respectively 
also use $y$ and $z$ in the expression.

The input follows the classic C++ syntax, for example, in the case of $f : \mathbb{R^3} \rightarrow \mathbb{R^2}$ : 

$$
\vec{f}(x,y,z) =\begin{pmatrix}
f_1(x,y,z) \\
f_2(x,y,z)
\end{pmatrix} = 
\begin{pmatrix}
cos(xy)+2xy+\frac{4z}{e^{x}} \\
exp(-x^2-y^2-z^2)
\end{pmatrix} \qquad \text{the program's requirement :} \qquad \begin{pmatrix}
f_1 = cos(x\*y)+2\*x\*y+4\*z / exp(x) \\
f_2 = exp(-x\*x-y\*y-z\*z)
\end{pmatrix}
$$

The user is required to input a valid function expression. In 1D, he should only use "x" as a variable, in 2D "x" and "y"
and in 3D he can use "x", "y" and "z". The result will be a vector in $\mathbb{R^m}$, whose i-th component is the integral of $f_i$
over the union of all the considered domains. 

With all this information, `code.cpp` creates two files, `Generated_Function,h` and `Generated_Domains.h` which are header
files used to compile the code that will do the computation, `ex_code.cpp`. This uses a system call, which **requires the user
to have `g++` as a command on his machine.** For this to work, the user must also make sure to be in the right working 
directory, i.e. the directory above `/lib`. The program then performs the calculation using the three integration methods
and displays the result of each integration method. It also sums all the integrals on each domain, which is useful for 
composite domains.

# 3. List of features and tests
### Features
- Integrate any closed-form function in 1, 2 or 3 dimensions
- Integrate with the Midpoint, Trapezoidal or Simpson method
- Write files for definition of multiple domains
- Write files for definition of functions
- Vector operation; sum, difference, multiplication by scalar, display content
- Generate a grid from min and max values, with a certain number of subdivisions
- Generate a circular grid from center coordinates, a radius and a certain number of subdivisions
- Get a valid user input

### Tests
The tests can be found in `test_main.cpp`. It uses the `gtest` test suite. If it is not installed, the CMake file should
automatically install it. If you have compiled the files with cmake, you can just run:

```shell
./run_tests
```
It contains the following tests:

- 1D integrals within a certain tolerance
- 2D integrals within a certain tolerance
- 3D integrals within a certain tolerance
- Integrals on a disk
- Integrals on a ball
- Jacobian tests in 2D and 3D

# 4. TODOs and perspectives

### TODOs
- Support non-disjoint unions 
- Allow integration over domains defined parametrically.
- Check if the function is valid before execution
- Integrate in higher dimensions

### Perspectives
- Provide the ability to specify the integration domain via a graphical interface, by freehand drawing, prior to performing the integration over it.
- Support for line integrals (along curves) and surface/flux integrals (across surfaces), i.e. integration over domains of lower dimension than the ambient space.
- Graphical interface

# 5. Statement on the use of LLM

LLMs have been used to find ways of computing the different integral types, especially in 2D and 3D, 
as this is not in the scope of this course. It gave us the idea to use the jacobian to use different domains.
It also gave us the idea to create a 2nd file to be able to parse user input for the integrand.
It has not been used to make the structure, which has been made
before the start of the coding. LLMs have also been used to generate tests for the integrals, since there are a lot
of different configurations to test. The part of the CMake file to use gtest has been made with AI.

The LLMs used are deepseek and ChatGPT.