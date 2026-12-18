#pragma once

#include <chrono>
#include <cstdint>
#include <string>

// Word index into the register bank. Eight bits match its 256 words, so every index is mapped
struct Register {
  std::uint8_t index;
};

struct Mask {
  std::uint32_t bits;
};

class Acorn {
public:
  explicit Acorn(const std::string& PCI_address);
  ~Acorn();

  // Two owners would release the card twice
  Acorn(const Acorn&)            = delete;
  Acorn& operator=(const Acorn&) = delete;

  std::uint32_t read(Register source) const;
  void          write(Register destination, std::uint32_t value);

  // Waits until any bit in the mask is set. Returns false on timeout
  [[nodiscard]] bool wait(Register source, Mask mask, std::chrono::milliseconds timeout) const;

private:
  // A member so that a constructor that throws still closes what it opened
  struct File {
    int descriptor;
    ~File();
  };

  File                    container;
  File                    group;
  File                    device;
  volatile std::uint32_t* bank;
};
