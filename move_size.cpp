// WARNING. This program use a lot of RAM (1.6 GB), if you are not confident in
// the capabilities of your computer - decrease the size of MainVectorSize
// variable 

// This program demonstrate how move() works on example of duplicating
// and moving heavy vector

#include <chrono>
#include <iostream>
#include <vector>

int main() {
  // Starting timers
  const std::chrono::steady_clock::time_point StartTime =
      std::chrono::steady_clock::now();

  int MainVectorSize = 2e8;
  // Creating heavy vector of empty floats
  std::vector<float> MainVector(MainVectorSize, 0.);
  std::cout << "Created original vector:\nSize: " << MainVector.size()
            << ".\nData usage: "
            << (MainVector.capacity() * sizeof(MainVector[0])) / (1024. * 1024.)
            << " megabytes.\nTime spent: "
            << std::chrono::duration_cast<std::chrono::milliseconds>(
                   std::chrono::steady_clock::now() - StartTime)
                   .count()
            << " ms.\n\n";

  // Duplication start
  std::chrono::steady_clock::time_point DubStart =
      std::chrono::steady_clock::now();
  std::cout << "Duplication started at: "
            << std::chrono::duration_cast<std::chrono::milliseconds>(DubStart -
                                                                     StartTime)
                   .count()
            << " ms.\n\n";

  // Duplication
  std::vector<float> MimicVector(MainVector);
  const auto DubEnd = std::chrono::steady_clock::now();

  // Duplication Verdict
  std::cout
      << "Dublicated vector at "
      << std::chrono::duration_cast<std::chrono::milliseconds>(DubEnd -
                                                               StartTime)
             .count()
      << "ms.\nTime spent: "
      << std::chrono::duration_cast<std::chrono::milliseconds>(DubEnd -
                                                               DubStart)
             .count()
      << " ms.\nData usage of original and new vector: "
      << (MainVector.capacity() * sizeof(MainVector[0])) / (1024. * 1024.)
      << " + "
      << (MimicVector.capacity() * sizeof(MimicVector[0])) / (1024. * 1024.)
      << " = "
      << (MainVector.capacity() * sizeof(MainVector[0])) / (1024. * 1024.) +
             (MimicVector.capacity() * sizeof(MimicVector[0])) / (1024. * 1024.)
      << " megabytes.\n\n";

  // Move start
  std::chrono::steady_clock::time_point MoveStart =
      std::chrono::steady_clock::now();
  std::cout << "Moving started at: "
            << std::chrono::duration_cast<std::chrono::milliseconds>(MoveStart -
                                                                     StartTime)
                   .count()
            << " ms.\n\n";

  // Moving
  std::vector<float> MovedVector(move(MainVector));
  const auto MoveEnd = std::chrono::steady_clock::now();

  // Duplication Verdict
  std::cout
      << "Moved vector at "
      << std::chrono::duration_cast<std::chrono::milliseconds>(MoveEnd -
                                                               StartTime)
             .count()
      << "ms.\nTime spent: "
      << std::chrono::duration_cast<std::chrono::milliseconds>(MoveEnd -
                                                               MoveStart)
             .count()
      << " ms.\nData usage of original and new vector: "
      << (MainVector.capacity() * sizeof(MainVector[0])) / (1024. * 1024.)
      << " + "
      << (MovedVector.capacity() * sizeof(MovedVector[0])) / (1024. * 1024.)
      << " = "
      << (MainVector.capacity() * sizeof(MainVector[0])) / (1024. * 1024.) +
             (MovedVector.capacity() * sizeof(MovedVector[0])) / (1024. * 1024.)
      << " megabytes.\n\n";

  return 0;
}