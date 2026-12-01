rm -rf build
mkdir build
cd build
cmake ..
cmake --build .
./my_budget
#  -VV --gtest_color=yes --gtest_output=xml:report.xml