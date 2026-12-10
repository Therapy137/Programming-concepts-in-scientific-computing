# EPFL - PCSC Project 5
#### Nikola Ljubisavljevic & Théo Brandl

The goal of this program is to calculate multidimensional integrals with different methods, either Midpoint, Trapezoidal 
or Cavalieri-Simpson.

$$
\int_\Omega f(x_1, ... x_m) dx_1 ... dx_n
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
```
and then
```shell
make
```
This will create the executable `main_code` that you can then run.

To see the documentation with Doxygen, simply go in the same folder as for cmake and use:
```shell
doxygen Doxyfile
```
The inline documentation is in the folder `docs/html/index.html`.

# 2. Typical program execution
We want to integrate a function

$$
f : \mathbb{R}^m \rightarrow \mathbb{R}^m , m \in \{1,3 \}
$$

on a domain in $\mathbb{R}^n$. The current program only allows for integration on a circular or rectangular shape, but 
doesn't prevent from integrating on multiple domains.
This means that theoretically the user can integrate on any shape of domain, if he puts in enough effort to define every 
single subgrid.
The domain dimension in independent of the dimension of $f$.

At the start of the program, the user gets asked the dimension of the domain, which can be between 1 and 3. If the domain 
is in 2D or 3D, the domain type can either use a rectangular grid or a circle.
If it is in 1D, it is automatically a Grid, which is an interval in $\mathbb{R}$.

He then gets asked the number of domains, which must be greater than 1. For each domain the user gets asked the type he 
wants to use, and he then has to input different values:
The grid is the domain formed by the cartesian product of intervals in $\mathbb{R}$, i.e.

$$
[x_1, x_2] \times [y_1, y_2] \times [z_1, z_2]
$$


If the domain is a grid, we need:
- $x_1$
- $x_2$
- If in 2D, $y_1$
- If in 2D, $y_2$
- If in 3D, $z_1$
- If in 3D, $z_2$ 
- The number of subdivisions in x
- If in 2D, the number of subdivisions in y
- If in 3D, the number of subdivisions in z


If the domain is circular, we need:
- The coordinate of the center in x
- The coordinate of the center in y
- If in 3D, The coordinate of the center in z
- The radius of the circle/sphere
- The number of subdivisions in x
- The number of subdivisions in y
- If in 3D, the number of subdivisions in z

We now need information on the function we want to integrate. The user gets asked the dimension of $f$, i.e. $m$. 
For each dimension, the user gets asked to input a literal expression of $f$. If in 2D or 3D, the user can respectively 
also use $y$ and $z$ in the expression. **The program cannot distinguish a valid expression from a wrong one. The only 
error he sees is if there is a $y$ or $z$ and the dimension is respectively 1 or 2.**

The input follows the classic C++ syntax, for example:

$$
f(x) =
\begin{pmatrix}
x^2+2x+\frac{4}{e^{x}} \\
x+5
\end{pmatrix}
$$

````c++
f1 = x*x+2*x+4/exp(x)
f2 = x+5
````
In 3D, the user can input for example:

$$
f(x,y,z) = \frac{1}{\sqrt{x^2+y^2+z^2}}
$$

````c++
f1 = 1/sqrt(x*x+y*y+z*z)
````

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
- Integrals on circular domain
- Integrals on spherical domain
- Jacobian tests in 2D and 3D

# 4. TODOs and perspectives

### TODOs
- Fix the integration if there is a singularity but the integral still converges
- Change the way Grid works, i.e. store cells
- Use a more convenient way to input domains and functions

### Perspectives
- The program can only integrate on circular and rectangular domains, it would be nice if it could integrate on any type of
domain.
- Integrate in higher dimensions
- Integrate functions with no closed form
- Graphical interface

# 5. Statement on the use of LLM

LLMs have been used to find ways of computing the different integral types, especially in 2D and 3D, 
as this is not in the scope of this course. It gave us the idea to use the jacobian to use different domains.
It also gave us the idea to create a 2nd file to be able to parse user input for the integrand.
It has not been used to make the structure, which has been made
before the start of the coding. LLMs have also been used to generate tests for the integrals, since there are a lot
of different configurations to test. The part of the CMake file to use gtest has been made with AI.

The LLMs used are deepseek and ChatGPT.