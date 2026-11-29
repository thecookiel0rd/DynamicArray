#include "../include/DynamicArray.h"
#include <iostream>
#include <new>
#include <stdexcept>
#include <string>
#include <typeinfo>
#include <utility>
#include <vector>

void consume_by_value(DynamicArray<int> arr) {
  std::cout << "  [consume_by_value] size = " << arr.size()
            << ", data ptr = " << static_cast<const void *>(arr.begin())
            << ", data = " << arr << std::endl;
}

int main() {

  // Задание 1: Базовый класс, методы set, get, operator[], вывод print
  std::cout << "=== Task 1: Base class, setter, getter, operator[], print ==="
            << std::endl;
  DynamicArray<int> arr1(3);
  arr1.set(0, 10);
  arr1.set(1, -50);
  arr1.set(2, 100);
  std::cout << "arr1: ";
  arr1.print();
  std::cout << "arr1.get(1) = " << arr1.get(1) << std::endl;
  std::cout << "arr1[1] = " << arr1[1] << std::endl;

  std::cout << "\n=== Testing Exceptions (specific types) ===" << std::endl;

  // 1. Исключение std::invalid_argument при выходе значения за диапазон [-100, 100]
  try {
    arr1.set(0, 150);
  } catch (const std::invalid_argument &e) {
    std::cout << "Caught std::invalid_argument (set > 100): " << e.what()
              << std::endl;
  }

  try {
    arr1.set(0, -150);
  } catch (const std::invalid_argument &e) {
    std::cout << "Caught std::invalid_argument (set < -100): " << e.what()
              << std::endl;
  }

  try {
    arr1.push_back(200);
  } catch (const std::invalid_argument &e) {
    std::cout << "Caught std::invalid_argument (push_back > 100): " << e.what()
              << std::endl;
  }

  // 2. Исключение std::out_of_range при выходе индекса за границы через метод get()
  try {
    arr1.get(10);
  } catch (const std::out_of_range &e) {
    std::cout << "Caught std::out_of_range (get(10)): " << e.what()
              << std::endl;
  }

  // 3. Исключение std::out_of_range при выходе индекса за границы через operator[]
  try {
    std::cout << arr1[10] << std::endl;
  } catch (const std::out_of_range &e) {
    std::cout << "Caught std::out_of_range (arr1[10]): " << e.what()
              << std::endl;
  }

  // 4. Исключение std::out_of_range при выходе индекса за границы через метод at()
  try {
    std::cout << arr1.at(10) << std::endl;
  } catch (const std::out_of_range &e) {
    std::cout << "Caught std::out_of_range (arr1.at(10)): " << e.what()
              << std::endl;
  }

  // 5. Исключение std::out_of_range при выходе индекса за границы через метод set()
  try {
    arr1.set(10, 50);
  } catch (const std::out_of_range &e) {
    std::cout << "Caught std::out_of_range (set(10, 50)): " << e.what()
              << std::endl;
  }

  // 6. Исключение std::bad_alloc при ошибке выделения памяти
  try {
    std::size_t huge_size = 1000000000000ULL;
    std::cout << "Attempting to allocate huge array of size: " << huge_size
              << "..." << std::endl;
    DynamicArray<int> huge_arr(huge_size);
  } catch (const std::bad_alloc &e) {
    std::cout << "Caught std::bad_alloc: " << e.what() << std::endl;
  }


  std::cout << "\n=== Task 1.2: Copy constructor ===" << std::endl;
  DynamicArray<int> arr2 = arr1;
  arr2[0] = 42;
  std::cout << "arr1 (original): ";
  arr1.print();
  std::cout << "arr2 (copy with modified [0]): ";
  arr2.print();

 
  std::cout << "\n=== Task 1.3: Push back ===" << std::endl;
  arr1.push_back(-99);
  arr1.push_back(77);
  std::cout << "arr1 after push_back: ";
  arr1.print();

// Сложение и вычитание массивов (add и sub)
  std::cout << "\n=== Task 1.4: Addition and subtraction ===" << std::endl;
  DynamicArray<int> a(3);
  a.set(0, 10);
  a.set(1, 20);
  a.set(2, 30);

  DynamicArray<int> b(3);
  b.set(0, 5);
  b.set(1, 5);
  b.set(2, 5);

  std::cout << "Array A: " << a << std::endl;
  std::cout << "Array B: " << b << std::endl;

  a.add(b);
  std::cout << "A after a.add(b): " << a << std::endl;

  a.sub(b);
  std::cout << "A after a.sub(b): " << a << std::endl;

  // Проверка сложения и вычитания с несовпадающими размерами
  std::cout << "\nTesting add / sub with mismatched sizes (missing elements = 0):" << std::endl;
  DynamicArray<int> shorter(2);
  shorter.set(0, 3);
  shorter.set(1, 4);

  std::cout << "Initial A: " << a << " (size: " << a.size() << ")" << std::endl;
  std::cout << "Shorter: " << shorter << " (size: " << shorter.size() << ")" << std::endl;

  a.add(shorter); // a[0]+=3, a[1]+=4, a[2]+=0
  std::cout << "A after adding shorter: " << a << std::endl;

  DynamicArray<int> longer(5);
  longer.set(0, 1);
  longer.set(1, 1);
  longer.set(2, 1);
  longer.set(3, 10);
  longer.set(4, 20);

  std::cout << "\nLonger: " << longer << " (size: " << longer.size() << ")" << std::endl;
  a.sub(longer);
  std::cout << "A after subtracting longer: " << a << std::endl;


  std::cout << "\n=== Task 3.2: Testing operator << and non-numeric type ===" << std::endl;
  DynamicArray<std::string> arr_str(2);
  arr_str.set(0, "MAI");
  arr_str.set(1, "Number");
  arr_str.push_back("One");

  std::cout << "String array via operator<<: " << arr_str << std::endl;


  std::cout << "\nTask 3.3: Distance between arrays ===" << std::endl;
  DynamicArray<double> vec1(3);
  vec1.set(0, 1.0);
  vec1.set(1, 2.0);
  vec1.set(2, 3.0);

  DynamicArray<double> vec2(3);
  vec2.set(0, 4.0);
  vec2.set(1, 6.0);
  vec2.set(2, 3.0);


  std::cout << "vec1: " << vec1 << std::endl;
  std::cout << "vec2: " << vec2 << std::endl;
  std::cout << "Distance between vec1 and vec2: " << vec1.distance(vec2) << std::endl;


  DynamicArray<double> vec3(2);
  vec3.set(0, 1.0);
  vec3.set(1, 1.0);
  try {
    std::cout << "Calculating distance with mismatched sizes..." << std::endl;
    vec1.distance(vec3);
  } catch (const std::invalid_argument &e) {
    std::cout << "Caught std::invalid_argument: " << e.what() << std::endl;
  }


  DynamicArray<std::string> arr_str2(2);
  arr_str2.set(0, "Test");
  arr_str2.set(1, "Data");
  try {
    std::cout << "Calculating distance for non-numeric arrays..." << std::endl;
    arr_str.distance(arr_str2);
  } catch (const std::bad_typeid &e) {
    std::cout << "Caught std::bad_typeid: non-numeric array type!" << std::endl;
  }


  // Задание 4.1: operator[] с проверкой выхода за границы и валидацией диапазона 
  std::cout << "\n=== Task 4.1: operator[] & bounds/value checks ===\n";
  DynamicArray<int> arr(3);
  arr[0] = 10;
  arr[1] = 20;
  arr[2] = 30;
  std::cout << "arr: " << arr << std::endl;

  try {
    std::cout << "Attempting to assign out-of-range value via arr[0] = 150...\n";
    arr[0] = 150;
  } catch (const std::invalid_argument &e) {
    std::cout << "Caught std::invalid_argument: " << e.what() << std::endl;
  }

  try {
    std::cout << "Attempting to assign out-of-range value via arr[0] = -120...\n";
    arr[0] = -120;
  } catch (const std::invalid_argument &e) {
    std::cout << "Caught std::invalid_argument: " << e.what() << std::endl;
  }

  try {
    std::cout << "Attempting out-of-bounds access via arr[10]...\n";
    std::cout << arr[10] << std::endl;
  } catch (const std::out_of_range &e) {
    std::cout << "Caught std::out_of_range: " << e.what() << std::endl;
  }

  //  Задание 4.2: operator== и operator!= 
  std::cout << "\n=== Task 4.2: Comparison operators (==, !=) ===\n";
  DynamicArray<int> arr_copy = arr;
  DynamicArray<int> arr_diff(3);
  arr_diff[0] = 10;
  arr_diff[1] = 20;
  arr_diff[2] = 99;

  DynamicArray<int> arr_diff_size(2);
  arr_diff_size[0] = 10;
  arr_diff_size[1] = 20;

  std::cout << "arr: " << arr << std::endl;
  std::cout << "arr_copy: " << arr_copy << std::endl;
  std::cout << "arr_diff: " << arr_diff << std::endl;
  std::cout << "arr_diff_size: " << arr_diff_size << std::endl;

  std::cout << std::boolalpha;
  std::cout << "arr == arr_copy: " << (arr == arr_copy) << " (expected: true)\n";
  std::cout << "arr != arr_copy: " << (arr != arr_copy) << " (expected: false)\n";
  std::cout << "arr == arr_diff: " << (arr == arr_diff) << " (expected: false)\n";
  std::cout << "arr != arr_diff: " << (arr != arr_diff) << " (expected: true)\n";
  std::cout << "arr == arr_diff_size: " << (arr == arr_diff_size) << " (expected: false)\n";

  // Задание 4.3: operator+= и operator-= для массивов и скаляров
  std::cout << "\n=== Task 4.3: Arithmetic compound operators (+=, -=) ===\n";
  DynamicArray<int> op_arr(3);
  op_arr[0] = 10;
  op_arr[1] = 20;
  op_arr[2] = 30;

  DynamicArray<int> delta(2);
  delta[0] = 5;
  delta[1] = 5;

  std::cout << "Initial op_arr: " << op_arr << std::endl;
  op_arr += delta;
  std::cout << "op_arr += delta (shorter array [5, 5]): " << op_arr << std::endl;

  op_arr -= delta;
  std::cout << "op_arr -= delta: " << op_arr << std::endl;

  op_arr += 10;
  std::cout << "op_arr += 10 (scalar): " << op_arr << std::endl;

  op_arr -= 5;
  std::cout << "op_arr -= 5 (scalar): " << op_arr << std::endl;

  try {
    std::cout << "Testing overflow check in scalar operator+= (op_arr += 90)...\n";
    op_arr += 90;
  } catch (const std::invalid_argument &e) {
    std::cout << "Caught std::invalid_argument: " << e.what() << std::endl;
  }

  // Задание 4.4: итераторы begin() и end() 
  std::cout << "\n=== Task 4.4: Iterators (begin, end) and range-based for ===\n";
  DynamicArray<int> loop_arr(4);
  loop_arr[0] = 1;
  loop_arr[1] = 2;
  loop_arr[2] = 3;
  loop_arr[3] = 4;

  std::cout << "Original elements via const ref: ";
  for (const auto &x : loop_arr) {
    std::cout << x << " ";
  }
  std::cout << std::endl;

  std::cout << "Modifying elements in range-for (x *= 10)...\n";
  for (auto &x : loop_arr) {
    x *= 10;
  }

  std::cout << "Modified array: " << loop_arr << std::endl;

  // Часть 5: Правило пяти (operator=, move-конструктор, move-оператор присваивания)
  std::cout << "\n=== Part 5.1: Copy assignment (operator=), self-assignment, chaining ===\n";
  DynamicArray<int> assign_src(3);
  assign_src[0] = 7;
  assign_src[1] = 14;
  assign_src[2] = 21;

  DynamicArray<int> assign_a(1);
  DynamicArray<int> assign_b(2);
  assign_a = assign_b = assign_src;
  assign_a = assign_a; // самоприсваивание
  std::cout << "assign_a: " << assign_a << ", assign_b: " << assign_b << std::endl;

  std::cout << "\n=== Part 5.2-5.4: Before and after std::move (by value & container) ===\n";
  DynamicArray<int> src(4);
  src[0] = 11;
  src[1] = 22;
  src[2] = 33;
  src[3] = 44;

  std::cout << "Original src: size = " << src.size()
            << ", data ptr = " << static_cast<const void *>(src.begin())
            << ", data = " << src << std::endl;

  std::cout << "1) Passing to function by value BEFORE move (copy):\n";
  consume_by_value(src);
  std::cout << "After copy call, src: size = " << src.size()
            << ", data ptr = " << static_cast<const void *>(src.begin())
            << ", data = " << src << std::endl;

  std::cout << "2) Passing to function by value WITH std::move (pointer transfer):\n";
  consume_by_value(std::move(src));
  std::cout << "After move call, src: size = " << src.size()
            << ", data ptr = " << static_cast<const void *>(src.begin())
            << ", data = " << src << std::endl;

  std::cout << "3) Pushing into std::vector (copy vs std::move):\n";
  DynamicArray<int> vec_item(3);
  vec_item[0] = 1;
  vec_item[1] = 2;
  vec_item[2] = 3;
  std::cout << "vec_item before push_back: ptr = "
            << static_cast<const void *>(vec_item.begin()) << std::endl;

  std::vector<DynamicArray<int>> container;
  container.reserve(2);
  container.push_back(vec_item); // копирование
  std::cout << "container[0] (copied): ptr = "
            << static_cast<const void *>(container[0].begin())
            << ", vec_item ptr = " << static_cast<const void *>(vec_item.begin())
            << std::endl;

  container.push_back(std::move(vec_item)); // перемещение
  std::cout << "container[1] (moved):  ptr = "
            << static_cast<const void *>(container[1].begin())
            << ", vec_item after move: size = " << vec_item.size()
            << ", ptr = " << static_cast<const void *>(vec_item.begin())
            << std::endl;

  std::cout << "4) Move assignment operator:\n";
  DynamicArray<int> move_target(2);
  move_target[0] = -1;
  move_target[1] = -2;
  DynamicArray<int> move_source(3);
  move_source[0] = 50;
  move_source[1] = 60;
  move_source[2] = 70;
  std::cout << "move_source before move=: ptr = "
            << static_cast<const void *>(move_source.begin()) << std::endl;
  move_target = std::move(move_source);
  std::cout << "move_target after move=:  ptr = "
            << static_cast<const void *>(move_target.begin())
            << ", data = " << move_target << std::endl;
  std::cout << "move_source after move=:  size = " << move_source.size()
            << ", ptr = " << static_cast<const void *>(move_source.begin())
            << std::endl;

  return 0;
}