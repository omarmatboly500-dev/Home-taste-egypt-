HomeTaste Egypt - C++ OOP Term Project
======================================

Requirements:
- C++11 or later (recommended: C++17)
- Compile all .cpp files together.

Compile with g++:
g++ -std=c++17 -Wall -Wextra -pedantic *.cpp -o HomeTasteEgypt

Run:
./HomeTasteEgypt

Notes:
- The project implements the 8 required classes and 4 enum class types.
- The controller owns all created objects and fixed-size pointer arrays.
- Chef owns its dynamic Order* array but does not own/delete Order objects.
- VIP behavior is implemented through virtual functions (no type checks during delivery).
- Discount input: enter -1 to use the selected campaign's default discount.
- Valid delivery areas: Dokki, New Cairo, Shubra, Sheikh Zayed, Heliopolis.

Before submission:
1. Compile and test on the compiler/environment required by your instructor.
2. Add your team members' names/IDs if your instructor requires them.
3. Review the code so you can explain every class and OOP concept.
