#include "driver.hpp"

#include <cerrno>
#include <filesystem>
#include <system_error>

#include <fcntl.h>
#include <linux/vfio.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>

namespace {

// The AXIL segment assigned in system.tcl, and the register bank at its base
constexpr off_t       BANK_OFFSET = 0x40000;
constexpr std::size_t BANK_SIZE   = 256 * sizeof(std::uint32_t);

// Every failed system call is thrown from here
int check(int result, const std::string& action) {
  if (result < 0) {
    throw std::system_error(errno, std::generic_category(), action);
  }
  return result;
}

int open_file(const std::string& path) {
  return check(open(path.c_str(), O_RDWR), path);
}

std::string group_path(const std::string& PCI_address) {
  const std::string link = "/sys/bus/pci/devices/" + PCI_address + "/iommu_group";
  return "/dev/vfio/" + std::filesystem::read_symlink(link).filename().string();
}

// VFIO hands out a device only once its group is in a container with an IOMMU
int open_device(int container, int group, const std::string& PCI_address) {
  check(ioctl(group, VFIO_GROUP_SET_CONTAINER, &container), "VFIO_GROUP_SET_CONTAINER");
  check(ioctl(container, VFIO_SET_IOMMU, VFIO_TYPE1_IOMMU), "VFIO_SET_IOMMU");
  return check(ioctl(group, VFIO_GROUP_GET_DEVICE_FD, PCI_address.c_str()), "VFIO_GROUP_GET_DEVICE_FD");
}

volatile std::uint32_t* map_bank(int device) {
  vfio_region_info BAR0{};
  BAR0.argsz = sizeof(BAR0);
  BAR0.index = VFIO_PCI_BAR0_REGION_INDEX;
  check(ioctl(device, VFIO_DEVICE_GET_REGION_INFO, &BAR0), "VFIO_DEVICE_GET_REGION_INFO");

  const off_t offset = static_cast<off_t>(BAR0.offset) + BANK_OFFSET;
  void*       bank   = mmap(nullptr, BANK_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, device, offset);
  check(bank == MAP_FAILED ? -1 : 0, "mmap BAR0");
  return static_cast<volatile std::uint32_t*>(bank);
}

}  // namespace

Acorn::File::~File() {
  close(descriptor);
}

Acorn::Acorn(const std::string& PCI_address)
  : container{open_file("/dev/vfio/vfio")},
    group{open_file(group_path(PCI_address))},
    device{open_device(container.descriptor, group.descriptor, PCI_address)},
    bank{map_bank(device.descriptor)} {
}

Acorn::~Acorn() {
  munmap(const_cast<std::uint32_t*>(bank), BANK_SIZE);
}

std::uint32_t Acorn::read(Register source) const {
  return bank[source.index];
}

void Acorn::write(Register destination, std::uint32_t value) {
  bank[destination.index] = value;
}

bool Acorn::wait(Register source, Mask mask, std::chrono::milliseconds timeout) const {
  const auto deadline = std::chrono::steady_clock::now() + timeout;
  while (true) {
    // Sampled before the read, so the last read always happens after the deadline
    const bool expired = std::chrono::steady_clock::now() >= deadline;
    if (read(source) & mask.bits) {
      return true;
    }
    if (expired) {
      return false;
    }
  }
}
