#include <cstdlib>
#include <exception>
#include <iostream>

#include "application_registers.hpp"
#include "driver.hpp"

int main() {
  try {
    Acorn card("0000:0a:00.0");

    // Two values, so a register stuck at either one fails
    for (const std::uint32_t written : {CONTROL_START.bits, 0u}) {
      card.write(CONTROL, written);
      const std::uint32_t value = card.read(CONTROL);
      if (value != written) {
        std::cerr << "CONTROL: wrote " << written << ", read " << value << '\n';
        return EXIT_FAILURE;
      }
      std::cout << "CONTROL: wrote " << written << " and read it back\n";
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return EXIT_FAILURE;
  }
}
