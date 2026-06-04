#include "../include/DataStructures/Vector.hpp"
#include <iostream>

int main() {
  CustomSTL::Vector<int> vec;
  vec.push_back(1);
  vec.push_back(2);
  vec.push_back(3);

  std::cout << "Size: " << vec.getSize() << std::endl;
  std::cout << "Capacity: " << vec.getCapacity() << std::endl;

  for (size_t i = 0; i < vec.getSize(); ++i) {
    std::cout << vec[i] << " ";
  }
  std::cout << std::endl;

  try {
    std::cout << vec.at(2) << std::endl;
    std::cout << vec.at(5) << std::endl;
  } catch (std::out_of_range &e) {
    std::cerr << "Error: " << e.what() << std::endl;
  }

  return 0;
}