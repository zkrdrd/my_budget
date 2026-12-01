rm -rf build
mkdir build
cd build
cmake ..
cmake --build .
./test_vallet -VV --gtest_color=yes --gtest_output=xml:report.xml