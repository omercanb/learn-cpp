#include <iostream>
#include <stdio.h>

/* A dynamic array with
 * an initializer given a size
 * elemtent access
 * size function
 * private
 * elements
 * size
 */
class Vector {
public:
  Vector(int size) : data{new double[size]}, size{size} {}
  double &operator[](int i) { return data[i]; }
  int get_size() { return size; }

private:
  double *data;
  int size;
};

int main() {
  constexpr int size = 10;
  Vector v(size);
  for (int i = 0; i < v.get_size(); i++) {
    std::cout << v[i] << ' ';
  }
  std::cout << '\n';
}
